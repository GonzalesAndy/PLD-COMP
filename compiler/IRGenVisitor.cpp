#include "IRGenVisitor.h"
#include <string>

#define VISIT_STR(expr_ctx) std::any_cast<std::string>(visit(expr_ctx))

// ─────────────────────────────────────────────────────────────────────────────

IRGenVisitor::IRGenVisitor(Backend* backend, const CheckVisitor& check)
    : backend(backend), check(check), cfg(nullptr)
{}

IRGenVisitor::~IRGenVisitor() {}

// ─────────────────────────────────────────────────────────────────────────────
//  Programme
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    // Chaque func_def crée son propre CFG via visitFunc_def.
    visitChildren(ctx);
    return 0;
}

// Helper pour parser les types depuis le contexte
static Type parseTypeFromContext(ifccParser::TypeContext* typeCtx)
{
    std::string base = typeCtx->getText();
    bool isPtr = (typeCtx->children.size() > 1);

    if (base.find("int") != std::string::npos) {
        return isPtr ? Type::INT_PTR : Type::INT;
    }
    if (base.find("char") != std::string::npos) {
        return isPtr ? Type::CHAR_PTR : Type::CHAR;
    }
    if (base.find("double") != std::string::npos) {
        return Type::DOUBLE; // Pas encore de DOUBLE_PTR
    }
    return Type::INT;
}

static Type parseReturnTypeFromContext(ifccParser::Return_typeContext* retCtx)
{
    if (retCtx->getText() == "void") {
        return Type::VOID;
    }
    return parseTypeFromContext(retCtx->type());
}

antlrcpp::Any IRGenVisitor::visitFunc_def(ifccParser::Func_defContext *ctx)
{
    std::string funcName = ctx->ID()->getText();
    Type returnType = parseReturnTypeFromContext(ctx->return_type());

    // Construire la liste ordonnée des paramètres {nom, type}
    std::vector<std::pair<std::string, Type>> params;
    if (ctx->param_list()) {
        for (auto p : ctx->param_list()->param()) {
            params.push_back({p->ID()->getText(), parseTypeFromContext(p->type())});
        }
    }

    // Créer un CFG frais pour cette fonction, en lui passant les noms des variables globales
    cfg = new CFG(funcName, returnType, params, backend, globalOrderedNames);
    cfg->globalTypes = globalTypesMap;
    cfgs.push_back(cfg);

    // Visiter le corps (stmts + return optionnel)
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    if (ctx->return_stmt()) {
        this->visit(ctx->return_stmt());
    }

    cfg->leaveScope(); // Balance constructor's enterScope

    return 0;
}

antlrcpp::Any IRGenVisitor::visitFunc_decl(ifccParser::Func_declContext *ctx)
{
    // Forward declarations: nothing to generate
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Statements
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitBlock(ifccParser::BlockContext *ctx)
{
    cfg->enterScope();
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    cfg->leaveScope();
    return 0;
}

antlrcpp::Any IRGenVisitor::visitDecl(ifccParser::DeclContext *ctx)
{
    // Parser le type de base de la déclaration
    currentDeclType = parseTypeFromContext(ctx->type());

    // Visiter chaque declarator avec ce type
    for (auto decl : ctx->declarator()) {
        this->visit(decl);
    }

    return 0;
}

static int evaluateConstExpr(ifccParser::ExprContext* ctx) {
    if (auto c = dynamic_cast<ifccParser::ExprConstContext*>(ctx)) {
        return std::stoi(c->CONST()->getText());
    } else if (auto p = dynamic_cast<ifccParser::ExprParenContext*>(ctx)) {
        return evaluateConstExpr(p->expr());
    } else if (auto addsub = dynamic_cast<ifccParser::ExprAddSubContext*>(ctx)) {
        int l = evaluateConstExpr(addsub->expr(0));
        int r = evaluateConstExpr(addsub->expr(1));
        if (addsub->op->getText() == "+") return l + r;
        else return l - r;
    } else if (auto muldiv = dynamic_cast<ifccParser::ExprMulDivModContext*>(ctx)) {
        int l = evaluateConstExpr(muldiv->expr(0));
        int r = evaluateConstExpr(muldiv->expr(1));
        if (muldiv->op->getText() == "*") return l * r;
        else if (muldiv->op->getText() == "/") return l / r;
        else return l % r;
    } else if (auto umin = dynamic_cast<ifccParser::ExprUnaryMinusContext*>(ctx)) {
        return -evaluateConstExpr(umin->expr());
    } else if (auto unot = dynamic_cast<ifccParser::ExprNotContext*>(ctx)) {
        return !evaluateConstExpr(unot->expr());
    } else if (auto ch = dynamic_cast<ifccParser::ExprCharContext*>(ctx)) {
        std::string txt = ch->CHAR()->getText();
        if (txt.size() == 3) return txt[1];
        if (txt == "'\\n'") return '\n';
        if (txt == "'\\t'") return '\t';
        if (txt == "'\\r'") return '\r';
        if (txt == "'\\\\'") return '\\';
        if (txt == "'\\''") return '\'';
        return 0;
    }
    throw std::runtime_error("Expression is not a compile-time constant");
}

antlrcpp::Any IRGenVisitor::visitDeclarator(ifccParser::DeclaratorContext *ctx)
{
    std::string name = ctx->ID()->getText();

    // Déterminer le type final (baseType ou baseType*)
    Type varType = currentDeclType;
    if (ctx->children.size() > 0 && ctx->children[0]->getText() == "*") {
        varType = pointerTo(currentDeclType);
    }

    if (cfg) {
        // Variable locale
        std::string irName = cfg->add_to_symbol_table(name, varType);
        if (ctx->expr()) {
            std::string src = VISIT_STR(ctx->expr());
            Type exprType = check.getExprType(ctx->expr()); // Type de l'expression tel que vérifié par CheckVisitor

            std::string converted = insertConversion(src, exprType, varType);
            cfg->current_bb->add_IRInstr(Operation::copy, varType, {irName, converted});
        }
    } else {
        // Variable globale
        globalOrderedNames.push_back(name);
        globalTypesMap[name] = varType;
        int val = 0;
        if (ctx->expr()) {
            val = evaluateConstExpr(ctx->expr());
        }
        globalInitialValues[name] = val;
    }
    return 0;
}

antlrcpp::Any IRGenVisitor::visitExprAssign(ifccParser::ExprAssignContext *ctx)
{
    auto* lhsExpr = ctx->expr(0);
    auto* lhsId = dynamic_cast<ifccParser::ExprIdContext*>(lhsExpr);

    std::string name = lhsId->ID()->getText();
    std::string irName = cfg->get_var_ir_name(name);
    Type varType = cfg->get_var_type(irName); 
    std::string src  = VISIT_STR(ctx->expr(1));
    Type exprType = check.getExprType(ctx->expr(1)); 

    std::string converted = insertConversion(src, exprType, varType);
    cfg->current_bb->add_IRInstr(Operation::copy, varType, {irName, converted});
    return irName;
}

antlrcpp::Any IRGenVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    if (ctx->expr()) {
        std::string src = VISIT_STR(ctx->expr());
        Type exprType = check.getExprType(ctx->expr());
        Type returnType = cfg->get_return_type(); 
        
        std::string converted = insertConversion(src, exprType, returnType);
        cfg->current_bb->add_IRInstr(Operation::ret, returnType, {converted});
    
    }
    // Terminate the current BB: exit_true=nullptr triggers epilogue emission
    cfg->current_bb->exit_true  = nullptr;
    cfg->current_bb->exit_false = nullptr;

    // Create a new (unreachable) BB so subsequent code in the same block
    // doesn't corrupt the return BB.
    BasicBlock* dead = new BasicBlock(cfg, cfg->new_BB_name());
    cfg->add_bb(dead);
    cfg->current_bb = dead;

    return 0;
}

antlrcpp::Any IRGenVisitor::visitCondition_stmt(ifccParser::Condition_stmtContext *ctx)
{
    std::string cond = VISIT_STR(ctx->expr());
    
    // Si cond est une constante littérale, la charger dans une variable temporaire
    if (!cond.empty() && cond[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, cond});
        cond = tmp;
    } 
    
    bool hasElse = ctx->stmt().size() == 2;

    BasicBlock* then_bb    = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* afterif_bb = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* else_bb    = hasElse ? new BasicBlock(cfg, cfg->new_BB_name()) : nullptr;

    cfg->current_bb->test_var_name = cond;
    cfg->current_bb->exit_true     = then_bb;
    cfg->current_bb->exit_false    = hasElse ? else_bb : afterif_bb;

    cfg->add_bb(then_bb);
    if (else_bb) cfg->add_bb(else_bb);
    cfg->add_bb(afterif_bb);

    cfg->current_bb = then_bb;
    visit(ctx->stmt(0));
    
    cfg->current_bb->exit_true  = afterif_bb;
    cfg->current_bb->exit_false = nullptr;

    if (else_bb) {
        cfg->current_bb = else_bb;
        visit(ctx->stmt(1));
        cfg->current_bb->exit_true  = afterif_bb;
        cfg->current_bb->exit_false = nullptr;
    }

    cfg->current_bb = afterif_bb;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitWhile_stmt(ifccParser::While_stmtContext *ctx)
{
    BasicBlock* cond_bb       = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* body_bb       = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* afterwhile_bb = new BasicBlock(cfg, cfg->new_BB_name());

    // Unconditional jump to condition check.
    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->add_bb(cond_bb);
    cfg->add_bb(body_bb);
    cfg->add_bb(afterwhile_bb);

    // Condition block.
    cfg->current_bb = cond_bb;
    std::string cond = VISIT_STR(ctx->expr());
    
    // Si cond est une constante littérale, la charger dans une variable temporaire
    if (!cond.empty() && cond[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, cond});
        cond = tmp;
    }
    
    cfg->current_bb->test_var_name = cond;
    cfg->current_bb->exit_true     = body_bb;
    cfg->current_bb->exit_false    = afterwhile_bb;

    // Body block.
    cfg->current_bb = body_bb;
    continueTargetStack.push(cond_bb);
    breakTargetStack.push(afterwhile_bb);
    visit(ctx->stmt());
    breakTargetStack.pop();
    continueTargetStack.pop();

    // Jump back to condition check.
    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    // Continue with code after while loop.
    cfg->current_bb = afterwhile_bb;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitDo_while_stmt(ifccParser::Do_while_stmtContext *ctx)
{
    BasicBlock* body_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* cond_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* after_bb = new BasicBlock(cfg, cfg->new_BB_name());

    // Unconditional jump to body.
    cfg->current_bb->exit_true  = body_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->add_bb(body_bb);
    cfg->add_bb(cond_bb);
    cfg->add_bb(after_bb);

    // Body block.
    cfg->current_bb = body_bb;
    continueTargetStack.push(cond_bb);
    breakTargetStack.push(after_bb);
    visit(ctx->stmt());
    breakTargetStack.pop();
    continueTargetStack.pop();

    // Jump to condition check.
    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    // Condition block.
    cfg->current_bb = cond_bb;
    std::string cond = VISIT_STR(ctx->expr());
    if (!cond.empty() && cond[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, cond});
        cond = tmp;
    }
    cfg->current_bb->test_var_name = cond;
    cfg->current_bb->exit_true     = body_bb;
    cfg->current_bb->exit_false    = after_bb;

    // Continue with code after loop.
    cfg->current_bb = after_bb;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitFor_loop_stmt(ifccParser::For_loop_stmtContext *ctx)
{
    // 1. Init
    visit(ctx->expr(0));

    BasicBlock* cond_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* body_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* step_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* after_bb = new BasicBlock(cfg, cfg->new_BB_name());

    // Unconditional jump to condition check.
    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->add_bb(cond_bb);
    cfg->add_bb(body_bb);
    cfg->add_bb(step_bb);
    cfg->add_bb(after_bb);

    // 2. Condition block
    cfg->current_bb = cond_bb;
    std::string cond = VISIT_STR(ctx->expr(1));
    if (!cond.empty() && cond[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, cond});
        cond = tmp;
    }
    cfg->current_bb->test_var_name = cond;
    cfg->current_bb->exit_true     = body_bb;
    cfg->current_bb->exit_false    = after_bb;

    // 3. Body block
    cfg->current_bb = body_bb;
    continueTargetStack.push(step_bb);
    breakTargetStack.push(after_bb);
    visit(ctx->stmt());
    breakTargetStack.pop();
    continueTargetStack.pop();

    // Jump to step.
    cfg->current_bb->exit_true  = step_bb;
    cfg->current_bb->exit_false = nullptr;

    // 4. Step block
    cfg->current_bb = step_bb;
    visit(ctx->expr(2));
    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    // Continue with code after loop.
    cfg->current_bb = after_bb;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitSwitch_stmt(ifccParser::Switch_stmtContext *ctx)
{
    std::string switchVar = VISIT_STR(ctx->expr());
    if (!switchVar.empty() && switchVar[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, switchVar});
        switchVar = tmp;
    }

    BasicBlock* afterSwitch = new BasicBlock(cfg, cfg->new_BB_name());
    cfg->add_bb(afterSwitch);

    const auto& items = ctx->switch_item();
    std::vector<BasicBlock*> itemBlocks;
    itemBlocks.reserve(items.size());
    for (size_t i = 0; i < items.size(); ++i) {
        BasicBlock* bb = new BasicBlock(cfg, cfg->new_BB_name());
        cfg->add_bb(bb);
        itemBlocks.push_back(bb);
    }

    std::vector<size_t> caseIndices;
    int defaultIndex = -1;
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i]->case_label()->expr() == nullptr) {
            defaultIndex = static_cast<int>(i);
        } else {
            caseIndices.push_back(i);
        }
    }

    BasicBlock* defaultTarget = (defaultIndex >= 0) ? itemBlocks[defaultIndex] : afterSwitch;

    if (caseIndices.empty()) {
        cfg->current_bb->exit_true = defaultTarget;
        cfg->current_bb->exit_false = nullptr;
    } else {
        std::vector<BasicBlock*> compareBlocks;
        compareBlocks.reserve(caseIndices.size());
        for (size_t i = 0; i < caseIndices.size(); ++i) {
            BasicBlock* cmp = new BasicBlock(cfg, cfg->new_BB_name());
            cfg->add_bb(cmp);
            compareBlocks.push_back(cmp);
        }

        cfg->current_bb->exit_true = compareBlocks[0];
        cfg->current_bb->exit_false = nullptr;

        for (size_t i = 0; i < caseIndices.size(); ++i) {
            size_t itemIdx = caseIndices[i];
            auto* caseExpr = items[itemIdx]->case_label()->expr();
            int caseValue = evaluateConstExpr(caseExpr);

            cfg->current_bb = compareBlocks[i];

            std::string caseConst = cfg->create_new_tempvar(Type::INT);
            cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {caseConst, "#" + std::to_string(caseValue)});

            std::string cmpResult = cfg->create_new_tempvar(Type::INT);
            cfg->current_bb->add_IRInstr(Operation::cmp_eq, Type::INT, {cmpResult, switchVar, caseConst});

            cfg->current_bb->test_var_name = cmpResult;
            cfg->current_bb->exit_true = itemBlocks[itemIdx];
            cfg->current_bb->exit_false = (i + 1 < caseIndices.size()) ? compareBlocks[i + 1] : defaultTarget;
        }
    }

    breakTargetStack.push(afterSwitch);

    for (size_t i = 0; i < items.size(); ++i) {
        cfg->current_bb = itemBlocks[i];
        for (auto* stmt : items[i]->stmt()) {
            visit(stmt);
        }

        if (cfg->current_bb->exit_true == nullptr && cfg->current_bb->exit_false == nullptr) {
            BasicBlock* fallthrough = (i + 1 < items.size()) ? itemBlocks[i + 1] : afterSwitch;
            cfg->current_bb->exit_true = fallthrough;
            cfg->current_bb->exit_false = nullptr;
        }
    }

    breakTargetStack.pop();

    cfg->current_bb = afterSwitch;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitBreak_stmt(ifccParser::Break_stmtContext *ctx)
{
    BasicBlock* break_target = breakTargetStack.top();

    cfg->current_bb->exit_true  = break_target;
    cfg->current_bb->exit_false = nullptr;

    // Dead block after break 
    BasicBlock* dead = new BasicBlock(cfg, cfg->new_BB_name());
    cfg->add_bb(dead);
    cfg->current_bb = dead;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitContinue_stmt(ifccParser::Continue_stmtContext *ctx)
{
    BasicBlock* continue_target = continueTargetStack.top();

    cfg->current_bb->exit_true  = continue_target;
    cfg->current_bb->exit_false = nullptr;

    // Dead block code after continue 
    BasicBlock* dead = new BasicBlock(cfg, cfg->new_BB_name());
    cfg->add_bb(dead);
    cfg->current_bb = dead;
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Leaf expressions
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitExprConst(ifccParser::ExprConstContext *ctx)
{
    Type exprType = check.getExprType(ctx);
    std::string dest = cfg->create_new_tempvar(exprType);
    
    std::string text = ctx->CONST()->getText();
    
    if (exprType == Type::DOUBLE) {
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::DOUBLE,
                                     {dest, "#" + text});
    } else {
        int value = std::stoi(text);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT,
                                     {dest, "#" + std::to_string(value)});
        constValues[dest] = value;
    }
    
    return antlrcpp::Any(dest);

}

antlrcpp::Any IRGenVisitor::visitExprChar(ifccParser::ExprCharContext *ctx)
{
    std::string text = ctx->CHAR()->getText();
    int value = 0;
    if (text.size() >= 3) {
        if (text[1] == '\\' && text.size() >= 4) {
            switch (text[2]) {
                case 'n':  value = '\n'; break;
                case 't':  value = '\t'; break;
                case 'r':  value = '\r'; break;
                case '0':  value = '\0'; break;
                case '\\': value = '\\'; break;
                case '\'': value = '\''; break;
                default:   value = text[2]; break;
            }
        } else {
            value = (unsigned char)text[1];
        }
    }
    std::string dest = cfg->create_new_tempvar(Type::CHAR);
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::CHAR,
                                  {dest, "#" + std::to_string(value)});

    constValues[dest] = value;
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprId(ifccParser::ExprIdContext *ctx)
{
    std::string sourceName = ctx->ID()->getText();
    return antlrcpp::Any(cfg->get_var_ir_name(sourceName));
}

antlrcpp::Any IRGenVisitor::visitExprParen(ifccParser::ExprParenContext *ctx)
{
    return visit(ctx->expr());
}

// ─────────────────────────────────────────────────────────────────────────────
//  Appel de fonction
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitExprCall(ifccParser::ExprCallContext *ctx)
{
    std::string funcName = ctx->ID()->getText();

    // Évaluer les arguments
    std::vector<std::string> instrParams;
    instrParams.push_back(funcName);

    // Récupérer le type de retour depuis la table du CheckVisitor
    Type retType = check.funcTable.at(funcName).returnType;

    // Variable destination ("" si void)
    std::string dest = "";
    if (retType != Type::VOID) {
        dest = cfg->create_new_tempvar(retType);
    }
    instrParams.push_back(dest);

    for (auto arg : ctx->expr()) {
        instrParams.push_back(VISIT_STR(arg));
    }

    cfg->current_bb->add_IRInstr(Operation::call, retType, instrParams);

    return antlrcpp::Any(dest);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Unary
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx)
{
    std::string src  = VISIT_STR(ctx->expr());
    Type exprType = check.getExprType(ctx);  


    // Propagation de constantes (seulement pour INT)
    if(exprType == Type::INT && isConstant(src)) {
        int value = getConstantValue(src);
        int result = -value;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(exprType);
    cfg->current_bb->add_IRInstr(Operation::neg, exprType, {dest, src});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprNot(ifccParser::ExprNotContext *ctx)
{
    std::string src  = VISIT_STR(ctx->expr());

    //Ajout Propagation de constantes
    if(isConstant(src)) {
        int value = getConstantValue(src);
        int result = !value;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::not_, Type::INT, {dest, src});
    return antlrcpp::Any(dest);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Binary
// ─────────────────────────────────────────────────────────────────────────────

std::pair<std::string,std::string> IRGenVisitor::evalBinary(
    ifccParser::ExprContext* left, ifccParser::ExprContext* right)
{
    return {VISIT_STR(left), VISIT_STR(right)};
}

antlrcpp::Any IRGenVisitor::visitExprAddSub(ifccParser::ExprAddSubContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    // Récupérer les types depuis CheckVisitor
    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    // Insérer conversions si nécessaire
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

    // Propagation de constantes (si toujours INT)
    if (resultType == Type::INT && isConstant(leftConverted) && isConstant(rightConverted)) {
        int leftVal = getConstantValue(leftConverted);
        int rightVal = getConstantValue(rightConverted);
        int result = (ctx->op->getText() == "+") ? (leftVal + rightVal) : (leftVal - rightVal);
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(resultType);
    cfg->current_bb->add_IRInstr(
        ctx->op->getText() == "+" ? Operation::add : Operation::sub,
        resultType, {dest, leftConverted, rightConverted});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    // Récupérer les types depuis CheckVisitor
    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    // Insérer conversions si nécessaire
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

    //Ajout Propagation de constantes
    if(resultType == Type::INT && isConstant(leftConverted) && isConstant(rightConverted)) {
        int leftVal = getConstantValue(leftConverted);
        int rightVal = getConstantValue(rightConverted);
        int result;
        if(ctx->op->getText() == "*") {
            result = leftVal * rightVal;
        } else if(ctx->op->getText() == "/") {
            if(rightVal == 0) {
                throw std::runtime_error("Division par zéro détectée lors de la propagation de constantes.");
            }
            result = leftVal / rightVal;
        } else { 
            if(rightVal == 0) {
                throw std::runtime_error("Modulo par zéro détecté lors de la propagation de constantes.");
            }
            result = leftVal % rightVal;
        }
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(resultType);
    std::string op   = ctx->op->getText();
    Operation irop = (op == "*") ? Operation::mul
                   : (op == "/") ? Operation::div
                                 : Operation::mod;
    cfg->current_bb->add_IRInstr(irop, resultType, {dest, leftConverted, rightConverted});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprRelational(ifccParser::ExprRelationalContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));
    std::string opText = ctx->op->getText();

    // Récupérer les types depuis CheckVisitor
    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);

    Type compareType = type_conversion(leftType, rightType); // Type à utiliser pour la comparaison
    
    // Insérer conversions si nécessaire
    std::string leftConverted  = insertConversion(l, leftType, compareType);
    std::string rightConverted = insertConversion(r, rightType, compareType);

    //Ajout Propagation de constantes
    if(resultType == Type::INT && isConstant(leftConverted) && isConstant(rightConverted)) {
        int leftVal = getConstantValue(leftConverted);
        int rightVal = getConstantValue(rightConverted);
        int result;
        if(opText == "<") {
            result = (leftVal < rightVal) ? 1 : 0;
        } else if(opText == ">") {
            result = (leftVal > rightVal) ? 1 : 0;
        } else if(opText == "<=") {
            result = (leftVal <= rightVal) ? 1 : 0;
        } else {
            result = (leftVal >= rightVal) ? 1 : 0;
        }
        return antlrcpp::Any(makeConstant(result));
    }

    Operation op;
    if (opText == "<")       op = Operation::cmp_lt;
    else if (opText == ">")  op = Operation::cmp_gt;
    else if (opText == "<=") op = Operation::cmp_le;
    else                     op = Operation::cmp_ge;

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(op, compareType, {dest, leftConverted, rightConverted});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprEquality(ifccParser::ExprEqualityContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    // Récupérer les types depuis CheckVisitor
    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);

    Type compareType = type_conversion(leftType, rightType); // Type à utiliser pour la comparaison
    
    // Insérer conversions si nécessaire
    std::string leftConverted  = insertConversion(l, leftType, compareType);
    std::string rightConverted = insertConversion(r, rightType, compareType);

    //Ajout Propagation de constantes
    if(resultType == Type::INT && isConstant(leftConverted) && isConstant(rightConverted)) {
        int leftVal = getConstantValue(leftConverted);
        int rightVal = getConstantValue(rightConverted);
        int result;
        if(ctx->op->getText() == "==") {
            result = (leftVal == rightVal) ? 1 : 0;
        } else {
            result = (leftVal != rightVal) ? 1 : 0;
        }
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(
        ctx->op->getText() == "==" ? Operation::cmp_eq : Operation::cmp_ne,
        compareType, {dest, leftConverted, rightConverted});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitand(ifccParser::ExprBitandContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    // Récupérer les types depuis CheckVisitor
    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    // Insérer conversions si nécessaire
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

    //Ajout Propagation de constantes
    if(resultType == Type::INT && isConstant(leftConverted) && isConstant(rightConverted)) {
        int leftVal = getConstantValue(leftConverted);
        int rightVal = getConstantValue(rightConverted);
        int result = leftVal & rightVal;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(resultType);
    cfg->current_bb->add_IRInstr(Operation::band, resultType, {dest, leftConverted, rightConverted});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitxor(ifccParser::ExprBitxorContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    // Récupérer les types depuis CheckVisitor
    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    // Insérer conversions si nécessaire
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

    //Ajout Propagation de constantes
    if(resultType == Type::INT && isConstant(leftConverted) && isConstant(rightConverted)) {
        int leftVal = getConstantValue(leftConverted);
        int rightVal = getConstantValue(rightConverted);
        int result = leftVal ^ rightVal;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(resultType);
    cfg->current_bb->add_IRInstr(Operation::bxor, resultType, {dest, leftConverted, rightConverted});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitor(ifccParser::ExprBitorContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

     // Récupérer les types depuis CheckVisitor
    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    // Insérer conversions si nécessaire
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

    //Ajout Propagation de constantes
    if(resultType == Type::INT && isConstant(leftConverted) && isConstant(rightConverted)) {
        int leftVal = getConstantValue(leftConverted);
        int rightVal = getConstantValue(rightConverted);
        int result = leftVal | rightVal;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(resultType);
    cfg->current_bb->add_IRInstr(Operation::bor, resultType, {dest, leftConverted, rightConverted});
    return antlrcpp::Any(dest);
}

void IRGenVisitor::gen_asm_globals(std::ostream& o)
{
    for (const auto& name : globalOrderedNames) {
        Type gtype = globalTypesMap.count(name) ? globalTypesMap.at(name) : Type::INT;
        backend->emit_global_decl(name, gtype, globalInitialValues[name], o);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Compound Assignment Operators (+=, -=, *=, /=, %=, &=, |=, ^=)
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    std::string rhs = VISIT_STR(ctx->expr());
    std::string temp = cfg->create_new_tempvar(Type::INT);
    
    // Decompose: x op= y  →  temp = x op y; x = temp;
    std::string op_text = ctx->op->getText();
    Operation op;
    
    if (op_text == "+=") op = Operation::add;
    else if (op_text == "-=") op = Operation::sub;
    else if (op_text == "*=") op = Operation::mul;
    else if (op_text == "/=") op = Operation::div;
    else if (op_text == "%=") op = Operation::mod;
    else if (op_text == "&=") op = Operation::band;
    else if (op_text == "|=") op = Operation::bor;
    else if (op_text == "^=") op = Operation::bxor;
    else {
        // Should never reach here if grammar is correct
        op = Operation::add;
    }
    
    cfg->current_bb->add_IRInstr(op, Type::INT, {temp, varName, rhs});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, temp});
    
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Increment/Decrement Statements (++x; x++; --x; x--;)
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    std::string op_text = ctx->children[0]->getText();  // "++" or "--"
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string result = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(
        op_text == "++" ? Operation::add : Operation::sub,
        Type::INT, {result, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, result});
    
    return 0;
}

antlrcpp::Any IRGenVisitor::visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    std::string op_text = ctx->children[1]->getText();  // "++" or "--"
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string result = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(
        op_text == "++" ? Operation::add : Operation::sub,
        Type::INT, {result, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, result});
    
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Increment/Decrement Expressions (++x, x++, --x, x--)
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string result = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(Operation::add, Type::INT, {result, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, result});
    
    // Return the new value
    return antlrcpp::Any(result);
}

antlrcpp::Any IRGenVisitor::visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string result = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(Operation::sub, Type::INT, {result, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, result});
    
    // Return the new value
    return antlrcpp::Any(result);
}

antlrcpp::Any IRGenVisitor::visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    
    // Save the old value first
    std::string oldValue = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {oldValue, varName});
    
    // Increment the variable
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string newValue = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(Operation::add, Type::INT, {newValue, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, newValue});
    
    // Return the old value
    return antlrcpp::Any(oldValue);
}

antlrcpp::Any IRGenVisitor::visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    
    // Save the old value first
    std::string oldValue = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {oldValue, varName});
    
    // Decrement the variable
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string newValue = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(Operation::sub, Type::INT, {newValue, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, newValue});
    
    // Return the old value
    return antlrcpp::Any(oldValue);
}

//----------------------------------------------------------------------------------
//  Propagation de constantes 
//----------------------------------------------------------------------------------

bool IRGenVisitor::isConstant(const std::string& varName) const {
    if(!varName.empty() && varName[0] == '#') {
        return true; // C'est une constante littérale
    }
    return constValues.find(varName) != constValues.end();
}

int IRGenVisitor::getConstantValue(const std::string& varName) const {
    if(isConstant(varName)) {
        if(varName[0] == '#') {
            return std::stoi(varName.substr(1)); 
        }
        return constValues.at(varName); // Récupérer la valeur constante de la variable
    }
    throw std::runtime_error("Variable " + varName + " n'est pas une constante.");
}

std::string IRGenVisitor::makeConstant(int value) const {
    return "#" + std::to_string(value); 
}

antlrcpp::Any IRGenVisitor::visitExprLogicalAnd(ifccParser::ExprLogicalAndContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    if (!l.empty() && l[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, l});
        l = tmp;
    }
    if (!r.empty() && r[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, r});
        r = tmp;
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::land, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprLogicalOr(ifccParser::ExprLogicalOrContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    if (!l.empty() && l[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, l});
        l = tmp;
    }
    if (!r.empty() && r[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, r});
        r = tmp;
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::lor, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Pointer operations
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitExprAddressOf(ifccParser::ExprAddressOfContext *ctx)
{
    // &x : prendre l'adresse d'une variable
    std::string varName = ctx->ID()->getText();
    std::string varIR = cfg->get_var_ir_name(varName);

    // Obtenir le type de la variable
    Type varType = cfg->get_var_type(varIR);

    // Le type du résultat est le pointeur vers ce type
    Type resultType = pointerTo(varType);

    // Créer une temporaire pour stocker l'adresse
    std::string dest = cfg->create_new_tempvar(resultType);

    // Émettre l'instruction addr_of
    cfg->current_bb->add_IRInstr(Operation::addr_of, resultType, {dest, varIR});

    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprDereference(ifccParser::ExprDereferenceContext *ctx)
{
    // *expr : déréférencer un pointeur
    std::string ptrVar = VISIT_STR(ctx->expr());

    // Obtenir le type du pointeur
    Type ptrType = cfg->get_var_type(ptrVar);

    // Le type du résultat est le type pointé
    Type resultType = pointedType(ptrType);

    // Créer une temporaire pour stocker la valeur déréférencée
    std::string dest = cfg->create_new_tempvar(resultType);

    // Émettre l'instruction deref_read
    cfg->current_bb->add_IRInstr(Operation::deref_read, resultType, {dest, ptrVar});

    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitDeref_assign_stmt(ifccParser::Deref_assign_stmtContext *ctx)
{
    // *ptr = value;
    
    // First, visit the pointer expression to get the IR variable holding the address
    std::string ptrVar = VISIT_STR(ctx->expr(0)); 
    
    // Then visit the value expression to get the IR variable holding the value to write
    std::string value = VISIT_STR(ctx->expr(1));   
    
    // Const propagation for value
    if (!value.empty() && value[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT); // Type INT par défaut pour constante
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, value});
        value = tmp;
    }

    // Get ptr type
    Type ptrType = cfg->get_var_type(ptrVar);

    // Émettre l'instruction deref_write
    cfg->current_bb->add_IRInstr(Operation::deref_write, ptrType, {ptrVar, value});

    return 0;
}
//----------------------------------------------------------------------------------
//  Conversion de types 
//----------------------------------------------------------------------------------

std::string IRGenVisitor::insertConversion(const std::string& var, Type from, Type to) {
    if (from == to) {
        return var; // Pas de conversion nécessaire
    }

    std::string dest = cfg->create_new_tempvar(to);
    Operation convOp;

    if (from == Type::INT && to == Type::DOUBLE) {
        convOp = Operation::int_to_double;
    } else if (from == Type::DOUBLE && to == Type::INT) {
        convOp = Operation::double_to_int;
    } else if (from == Type::CHAR && to == Type::DOUBLE) {
        convOp = Operation::char_to_double;
    } else if (from == Type::CHAR && to == Type::INT) {
        convOp = Operation::char_to_int;
    } else if (from == Type::DOUBLE && to == Type::CHAR) {
        convOp = Operation::double_to_int; // Converti le double en flottant 32 bits, couvrant aussi le cas du char
    } else if (from == Type::INT && to == Type::CHAR) {
        convOp = Operation::copy; // La copie d'un int dans un emplacement char agit comme une troncature silencieuse
    } else if (isPointer(from) || isPointer(to)) {
        convOp = Operation::copy; // Assignment to pointer from int (like 0) or between pointers
    } else {
        throw std::runtime_error("Conversion de type non supportée de " + std::to_string((int)from) + " à " + std::to_string((int)to));
    }

    cfg->current_bb->add_IRInstr(convOp, to, {dest, var});
    return dest;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Array operations
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitArray_decl(ifccParser::Array_declContext *ctx)
{
    Type baseType = parseTypeFromContext(ctx->type());
    std::string arrayName = ctx->ID()->getText();
    
    // Parse array size
    std::string sizeStr = ctx->CONST()->getText();
    int arraySize = std::stoi(sizeStr);
    
    if (cfg) {
        // Local array - allocate on stack with correct size
        std::string irName = cfg->add_array_to_symbol_table(arrayName, baseType, arraySize);
        
        // Handle initializers if present
        if (ctx->expr().size() > 0) {
            for (size_t i = 0; i < ctx->expr().size(); i++) {
                std::string elemValue = VISIT_STR(ctx->expr(i));
                Type exprType = check.getExprType(ctx->expr(i));
                
                // Convert if necessary
                std::string converted = insertConversion(elemValue, exprType, baseType);
                
                // Create constant index
                std::string indexVar = cfg->create_new_tempvar(Type::INT);
                cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {indexVar, "#" + std::to_string(i)});
                
                // Emit array write for initialization
                cfg->current_bb->add_IRInstr(Operation::array_write, baseType, 
                    {irName, indexVar, converted});
            }
        }
    } else {
        // Global array - allocate storage statically
        globalOrderedNames.push_back(arrayName);
        globalTypesMap[arrayName] = baseType;
        
        // Initialize array elements
        if (ctx->expr().size() > 0) {
            for (size_t i = 0; i < ctx->expr().size(); i++) {
                try {
                    globalInitialValues[arrayName] = evaluateConstExpr(ctx->expr(0));
                } catch (...) {
                    globalInitialValues[arrayName] = 0;
                }
                break;  // Just store first element for now
            }
        }
    }
    
    return 0;
}

antlrcpp::Any IRGenVisitor::visitArray_assign_stmt(ifccParser::Array_assign_stmtContext *ctx)
{
    // arr[idx] = value;
    std::string arrayName = ctx->ID()->getText();
    std::string arrayIrName = cfg->get_var_ir_name(arrayName);
    Type arrayElemType = cfg->get_var_type(arrayIrName);
    
    // Evaluate index expression
    std::string indexVar = VISIT_STR(ctx->expr(0));
    Type indexType = check.getExprType(ctx->expr(0));
    
    // Convert index to int if needed
    if (indexType != Type::INT) {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {tmp, indexVar});
        indexVar = tmp;
    }
    
    // Evaluate value expression
    std::string value = VISIT_STR(ctx->expr(1));
    Type exprType = check.getExprType(ctx->expr(1));
    
    // Convert value to array element type if needed
    std::string converted = insertConversion(value, exprType, arrayElemType);
    
    // Emit array write operation
    // array_write: address = base + (index * sizeof(element))
    cfg->current_bb->add_IRInstr(Operation::array_write, arrayElemType, 
        {arrayIrName, indexVar, converted});
    
    return 0;
}

antlrcpp::Any IRGenVisitor::visitExprArrayAccess(ifccParser::ExprArrayAccessContext *ctx)
{
    // arr[idx]
    std::string arrayName = ctx->ID()->getText();
    std::string arrayIrName = cfg->get_var_ir_name(arrayName);
    Type arrayElemType = cfg->get_var_type(arrayIrName);
    
    // Evaluate index expression
    std::string indexVar = VISIT_STR(ctx->expr());
    Type indexType = check.getExprType(ctx->expr());
    
    // Convert index to int if needed
    if (indexType != Type::INT) {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {tmp, indexVar});
        indexVar = tmp;
    }
    
    // Create temporary to hold result
    std::string dest = cfg->create_new_tempvar(arrayElemType);
    
    // Emit array read operation
    cfg->current_bb->add_IRInstr(Operation::array_read, arrayElemType, 
        {dest, arrayIrName, indexVar});
    
    return antlrcpp::Any(dest);
}
