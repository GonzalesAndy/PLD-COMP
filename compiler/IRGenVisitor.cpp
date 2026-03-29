/**
 * @file IRGenVisitor.cpp
 * @brief Implementation of IR code generation visitor
 * @details Implements the visitor methods to generate three-address IR instructions,
 *          manage control flow, and prepare intermediate representation for
 *          backend assembly code generation.
 * @author PLD-COMP Project
 */

#include "IRGenVisitor.h"
#include <string>

/**
 * @def VISIT_STR(expr_ctx)
 * @brief Macro to cast visit result to string (IR name)
 */
#define VISIT_STR(expr_ctx) std::any_cast<std::string>(visit(expr_ctx))

IRGenVisitor::IRGenVisitor(Backend* backend, const CheckVisitor& check)
    : backend(backend), check(check), cfg(nullptr)
{}

IRGenVisitor::~IRGenVisitor() {}

antlrcpp::Any IRGenVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    
    visitChildren(ctx);
    return 0;
}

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
        return Type::DOUBLE; 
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

static Type parseParamTypeFromContext(ifccParser::ParamContext* paramCtx)
{
    Type t = parseTypeFromContext(paramCtx->type());
    if (paramCtx->getText().find("[]") == std::string::npos) {
        return t;
    }
    Type ptr = pointerTo(t);
    return (ptr == Type::VOID) ? t : ptr;
}

antlrcpp::Any IRGenVisitor::visitFunc_def(ifccParser::Func_defContext *ctx)
{
    std::string funcName = ctx->ID()->getText();
    Type returnType = parseReturnTypeFromContext(ctx->return_type());

    std::vector<std::pair<std::string, Type>> params;
    if (ctx->param_list()) {
        for (auto p : ctx->param_list()->param()) {
            params.push_back({p->ID()->getText(), parseParamTypeFromContext(p)});
        }
    }

    cfg = new CFG(funcName, returnType, params, backend, globalOrderedNames);
    cfg->globalTypes = globalTypesMap;
    cfgs.push_back(cfg);

    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    if (ctx->return_stmt()) {
        this->visit(ctx->return_stmt());
    }

    cfg->leaveScope(); 

    return 0;
}

antlrcpp::Any IRGenVisitor::visitFunc_decl(ifccParser::Func_declContext *ctx)
{
    
    return 0;
}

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
    
    currentDeclType = parseTypeFromContext(ctx->type());

    for (auto decl : ctx->declarator()) {
        this->visit(decl);
    }

    return 0;
}

antlrcpp::Any IRGenVisitor::visitDecl_for(ifccParser::Decl_forContext *ctx)
{
    currentDeclType = parseTypeFromContext(ctx->type());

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

    Type varType = currentDeclType;
    if (ctx->children.size() > 0 && ctx->children[0]->getText() == "*") {
        varType = pointerTo(currentDeclType);
    }

    if (cfg) {
        
        std::string irName = cfg->add_to_symbol_table(name, varType);
        if (ctx->expr()) {
            std::string src = VISIT_STR(ctx->expr());
            Type exprType = check.getExprType(ctx->expr()); 

            std::string converted = insertConversion(src, exprType, varType);
            cfg->current_bb->add_IRInstr(Operation::copy, varType, {irName, converted});
        }
    } else {
        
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
    
    cfg->current_bb->exit_true  = nullptr;
    cfg->current_bb->exit_false = nullptr;

    BasicBlock* dead = new BasicBlock(cfg, cfg->new_BB_name());
    cfg->add_bb(dead);
    cfg->current_bb = dead;

    return 0;
}

antlrcpp::Any IRGenVisitor::visitCondition_stmt(ifccParser::Condition_stmtContext *ctx)
{
    std::string cond = VISIT_STR(ctx->expr());
    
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

    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->add_bb(cond_bb);
    cfg->add_bb(body_bb);
    cfg->add_bb(afterwhile_bb);

    cfg->current_bb = cond_bb;
    std::string cond = VISIT_STR(ctx->expr());
    
    if (!cond.empty() && cond[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, cond});
        cond = tmp;
    }
    
    cfg->current_bb->test_var_name = cond;
    cfg->current_bb->exit_true     = body_bb;
    cfg->current_bb->exit_false    = afterwhile_bb;

    cfg->current_bb = body_bb;
    continueTargetStack.push(cond_bb);
    breakTargetStack.push(afterwhile_bb);
    visit(ctx->stmt());
    breakTargetStack.pop();
    continueTargetStack.pop();

    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->current_bb = afterwhile_bb;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitDo_while_stmt(ifccParser::Do_while_stmtContext *ctx)
{
    BasicBlock* body_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* cond_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* after_bb = new BasicBlock(cfg, cfg->new_BB_name());

    cfg->current_bb->exit_true  = body_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->add_bb(body_bb);
    cfg->add_bb(cond_bb);
    cfg->add_bb(after_bb);

    cfg->current_bb = body_bb;
    continueTargetStack.push(cond_bb);
    breakTargetStack.push(after_bb);
    visit(ctx->stmt());
    breakTargetStack.pop();
    continueTargetStack.pop();

    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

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

    cfg->current_bb = after_bb;
    return 0;
}

antlrcpp::Any IRGenVisitor::visitFor_loop_stmt(ifccParser::For_loop_stmtContext *ctx)
{
    if (ctx->for_init()) {
        visit(ctx->for_init());
    }

    BasicBlock* cond_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* body_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* step_bb  = new BasicBlock(cfg, cfg->new_BB_name());
    BasicBlock* after_bb = new BasicBlock(cfg, cfg->new_BB_name());

    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->add_bb(cond_bb);
    cfg->add_bb(body_bb);
    cfg->add_bb(step_bb);
    cfg->add_bb(after_bb);

    cfg->current_bb = cond_bb;
    std::string cond = VISIT_STR(ctx->expr(0));
    if (!cond.empty() && cond[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, cond});
        cond = tmp;
    }
    cfg->current_bb->test_var_name = cond;
    cfg->current_bb->exit_true     = body_bb;
    cfg->current_bb->exit_false    = after_bb;

    cfg->current_bb = body_bb;
    continueTargetStack.push(step_bb);
    breakTargetStack.push(after_bb);
    visit(ctx->stmt());
    breakTargetStack.pop();
    continueTargetStack.pop();

    cfg->current_bb->exit_true  = step_bb;
    cfg->current_bb->exit_false = nullptr;

    cfg->current_bb = step_bb;
    visit(ctx->expr(1));
    cfg->current_bb->exit_true  = cond_bb;
    cfg->current_bb->exit_false = nullptr;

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

    BasicBlock* dead = new BasicBlock(cfg, cfg->new_BB_name());
    cfg->add_bb(dead);
    cfg->current_bb = dead;
    return 0;
}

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

antlrcpp::Any IRGenVisitor::visitExprCall(ifccParser::ExprCallContext *ctx)
{
    std::string funcName = ctx->ID()->getText();

    std::vector<std::string> instrParams;
    instrParams.push_back(funcName);

    Type retType = check.funcTable.at(funcName).returnType;

    std::string dest = "";
    if (retType != Type::VOID) {
        dest = cfg->create_new_tempvar(retType);
    }
    instrParams.push_back(dest);

    const auto& sig = check.funcTable.at(funcName);
    for (size_t i = 0; i < ctx->expr().size(); ++i) {
        auto* arg = ctx->expr(i);
        std::string argValue = VISIT_STR(arg);

        if (i < sig.paramTypes.size() && isPointer(sig.paramTypes[i])) {
            if (auto* idArg = dynamic_cast<ifccParser::ExprIdContext*>(arg)) {
                std::string sourceName = idArg->ID()->getText();
                if (cfg->is_source_array(sourceName)) {
                    std::string arrayIr = cfg->get_var_ir_name(sourceName);
                    std::string ptrTmp = cfg->create_new_tempvar(sig.paramTypes[i]);
                    cfg->current_bb->add_IRInstr(Operation::addr_of, sig.paramTypes[i], {ptrTmp, arrayIr});
                    argValue = ptrTmp;
                }
            }
        }

        instrParams.push_back(argValue);
    }

    cfg->current_bb->add_IRInstr(Operation::call, retType, instrParams);

    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprSizeof(ifccParser::ExprSizeofContext *ctx)
{
    std::string name = ctx->ID()->getText();
    Type t = cfg->get_var_type(cfg->get_var_ir_name(name));

    int size = 0;
    if (ctx->expr() != nullptr) {
        Type elemType = isPointer(t) ? pointedType(t) : t;
        size = sizeOf(elemType);
    } else if (cfg->is_source_array(name)) {
        int len = cfg->source_array_size(name);
        size = len * sizeOf(t);
    } else {
        size = sizeOf(t);
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {dest, "#" + std::to_string(size)});
    constValues[dest] = size;
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx)
{
    std::string src  = VISIT_STR(ctx->expr());
    Type exprType = check.getExprType(ctx);  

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

    if(isConstant(src)) {
        int value = getConstantValue(src);
        int result = !value;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::not_, Type::INT, {dest, src});
    return antlrcpp::Any(dest);
}

std::pair<std::string,std::string> IRGenVisitor::evalBinary(
    ifccParser::ExprContext* left, ifccParser::ExprContext* right)
{
    return {VISIT_STR(left), VISIT_STR(right)};
}

antlrcpp::Any IRGenVisitor::visitExprAddSub(ifccParser::ExprAddSubContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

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

    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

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

    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);

    Type compareType = type_conversion(leftType, rightType); 
    
    std::string leftConverted  = insertConversion(l, leftType, compareType);
    std::string rightConverted = insertConversion(r, rightType, compareType);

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

    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);

    Type compareType = type_conversion(leftType, rightType); 
    
    std::string leftConverted  = insertConversion(l, leftType, compareType);
    std::string rightConverted = insertConversion(r, rightType, compareType);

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

    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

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

    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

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

    Type leftType  = check.getExprType(ctx->expr(0));
    Type rightType = check.getExprType(ctx->expr(1));
    Type resultType = check.getExprType(ctx);
    
    std::string leftConverted  = insertConversion(l, leftType, resultType);
    std::string rightConverted = insertConversion(r, rightType, resultType);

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

antlrcpp::Any IRGenVisitor::visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    std::string rhs = VISIT_STR(ctx->expr());
    std::string temp = cfg->create_new_tempvar(Type::INT);
    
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
        
        op = Operation::add;
    }
    
    cfg->current_bb->add_IRInstr(op, Type::INT, {temp, varName, rhs});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, temp});
    
    return 0;
}

antlrcpp::Any IRGenVisitor::visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    std::string op_text = ctx->children[0]->getText();  
    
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
    std::string op_text = ctx->children[1]->getText();  
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string result = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(
        op_text == "++" ? Operation::add : Operation::sub,
        Type::INT, {result, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, result});
    
    return 0;
}

antlrcpp::Any IRGenVisitor::visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string result = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(Operation::add, Type::INT, {result, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, result});
    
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
    
    return antlrcpp::Any(result);
}

antlrcpp::Any IRGenVisitor::visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    
    std::string oldValue = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {oldValue, varName});
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string newValue = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(Operation::add, Type::INT, {newValue, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, newValue});
    
    return antlrcpp::Any(oldValue);
}

antlrcpp::Any IRGenVisitor::visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx)
{
    std::string varName = cfg->get_var_ir_name(ctx->ID()->getText());
    
    std::string oldValue = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {oldValue, varName});
    
    std::string one = cfg->create_new_tempvar(Type::INT);
    std::string newValue = cfg->create_new_tempvar(Type::INT);
    
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {one, "#1"});
    cfg->current_bb->add_IRInstr(Operation::sub, Type::INT, {newValue, varName, one});
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {varName, newValue});
    
    return antlrcpp::Any(oldValue);
}

bool IRGenVisitor::isConstant(const std::string& varName) const {
    if(!varName.empty() && varName[0] == '#') {
        return true; 
    }
    return constValues.find(varName) != constValues.end();
}

int IRGenVisitor::getConstantValue(const std::string& varName) const {
    if(isConstant(varName)) {
        if(varName[0] == '#') {
            return std::stoi(varName.substr(1)); 
        }
        return constValues.at(varName); 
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

antlrcpp::Any IRGenVisitor::visitExprAddressOf(ifccParser::ExprAddressOfContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    std::string varIR = cfg->get_var_ir_name(varName);

    Type containerType = cfg->get_var_type(varIR);

    if (ctx->expr() == nullptr) {
        Type resultType = pointerTo(containerType);
        std::string dest = cfg->create_new_tempvar(resultType);
        cfg->current_bb->add_IRInstr(Operation::addr_of, resultType, {dest, varIR});
        return antlrcpp::Any(dest);
    }

    Type elemType = isPointer(containerType) ? pointedType(containerType) : containerType;
    Type resultType = pointerTo(elemType);

    std::string basePtr;
    if (isPointer(containerType)) {
        basePtr = varIR;
    } else {
        basePtr = cfg->create_new_tempvar(resultType);
        cfg->current_bb->add_IRInstr(Operation::addr_of, resultType, {basePtr, varIR});
    }

    std::string indexVar = VISIT_STR(ctx->expr());
    Type indexType = check.getExprType(ctx->expr());
    if (!indexVar.empty() && indexVar[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, indexVar});
        indexVar = tmp;
    } else if (indexType != Type::INT) {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {tmp, indexVar});
        indexVar = tmp;
    }

    std::string dest = cfg->create_new_tempvar(resultType);
    cfg->current_bb->add_IRInstr(Operation::array_addr, resultType, {dest, basePtr, indexVar});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprDereference(ifccParser::ExprDereferenceContext *ctx)
{
    
    std::string ptrVar = VISIT_STR(ctx->expr());

    Type ptrType = cfg->get_var_type(ptrVar);

    Type resultType = pointedType(ptrType);

    std::string dest = cfg->create_new_tempvar(resultType);

    cfg->current_bb->add_IRInstr(Operation::deref_read, resultType, {dest, ptrVar});

    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitDeref_assign_stmt(ifccParser::Deref_assign_stmtContext *ctx)
{
    
    std::string ptrVar = VISIT_STR(ctx->expr(0)); 
    
    std::string value = VISIT_STR(ctx->expr(1));   
    
    if (!value.empty() && value[0] == '#') {
        std::string tmp = cfg->create_new_tempvar(Type::INT); 
        cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {tmp, value});
        value = tmp;
    }

    Type ptrType = cfg->get_var_type(ptrVar);
    Type valueType = pointedType(ptrType);

    cfg->current_bb->add_IRInstr(Operation::deref_write, valueType, {ptrVar, value});

    return 0;
}

std::string IRGenVisitor::insertConversion(const std::string& var, Type from, Type to) {
    if (from == to) {
        return var; 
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
        convOp = Operation::double_to_int; 
    } else if (from == Type::INT && to == Type::CHAR) {
        convOp = Operation::copy; 
    } else if (from == Type::INT && isPointer(to)) {
        // si littéral 0 (NULL) vers un pointeur
        convOp = Operation::copy;
    } else if (isPointer(from) && isPointer(to)) {
        convOp = Operation::copy;
    } else {
        throw std::runtime_error("Conversion de type non supportée de " + std::to_string((int)from) + " à " + std::to_string((int)to));
    }

    cfg->current_bb->add_IRInstr(convOp, to, {dest, var});
    return dest;
}

antlrcpp::Any IRGenVisitor::visitArray_decl(ifccParser::Array_declContext *ctx)
{
    Type baseType = parseTypeFromContext(ctx->type());
    std::string arrayName = ctx->ID()->getText();

    int arraySize = -1;
    if (ctx->CONST()) {
        std::string sizeStr = ctx->CONST()->getText();
        arraySize = std::stoi(sizeStr);
    } else {
        arraySize = static_cast<int>(ctx->expr().size());
    }

    if (cfg) {
        
        std::string irName = cfg->add_array_to_symbol_table(arrayName, baseType, arraySize);
        
        if (ctx->expr().size() > 0) {
            for (size_t i = 0; i < ctx->expr().size(); i++) {
                std::string elemValue = VISIT_STR(ctx->expr(i));
                Type exprType = check.getExprType(ctx->expr(i));
                
                std::string converted = insertConversion(elemValue, exprType, baseType);
                
                std::string indexVar = cfg->create_new_tempvar(Type::INT);
                cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT, {indexVar, "#" + std::to_string(i)});
                
                cfg->current_bb->add_IRInstr(Operation::array_write, baseType, 
                    {irName, indexVar, converted});
            }
        }
    } else {
        
        globalOrderedNames.push_back(arrayName);
        globalTypesMap[arrayName] = baseType;
        
        if (ctx->expr().size() > 0) {
            for (size_t i = 0; i < ctx->expr().size(); i++) {
                try {
                    globalInitialValues[arrayName] = evaluateConstExpr(ctx->expr(0));
                } catch (...) {
                    globalInitialValues[arrayName] = 0;
                }
                break;  
            }
        }
    }
    
    return 0;
}

antlrcpp::Any IRGenVisitor::visitArray_assign_stmt(ifccParser::Array_assign_stmtContext *ctx)
{
    
    std::string arrayName = ctx->ID()->getText();
    std::string arrayIrName = cfg->get_var_ir_name(arrayName);
    Type containerType = cfg->get_var_type(arrayIrName);
    Type arrayElemType = isPointer(containerType) ? pointedType(containerType) : containerType;

    std::string indexVar = VISIT_STR(ctx->expr(0));
    Type indexType = check.getExprType(ctx->expr(0));
    
    if (indexType != Type::INT) {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {tmp, indexVar});
        indexVar = tmp;
    }
    
    std::string value = VISIT_STR(ctx->expr(1));
    Type exprType = check.getExprType(ctx->expr(1));
    
    std::string converted = insertConversion(value, exprType, arrayElemType);
    
    cfg->current_bb->add_IRInstr(Operation::array_write, arrayElemType, 
        {arrayIrName, indexVar, converted});
    
    return 0;
}

antlrcpp::Any IRGenVisitor::visitExprArrayAccess(ifccParser::ExprArrayAccessContext *ctx)
{
    
    std::string arrayName = ctx->ID()->getText();
    std::string arrayIrName = cfg->get_var_ir_name(arrayName);
    Type containerType = cfg->get_var_type(arrayIrName);
    Type arrayElemType = isPointer(containerType) ? pointedType(containerType) : containerType;

    std::string indexVar = VISIT_STR(ctx->expr());
    Type indexType = check.getExprType(ctx->expr());
    
    if (indexType != Type::INT) {
        std::string tmp = cfg->create_new_tempvar(Type::INT);
        cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {tmp, indexVar});
        indexVar = tmp;
    }
    
    std::string dest = cfg->create_new_tempvar(arrayElemType);
    
    cfg->current_bb->add_IRInstr(Operation::array_read, arrayElemType, 
        {dest, arrayIrName, indexVar});
    
    return antlrcpp::Any(dest);
}
