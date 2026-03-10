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

antlrcpp::Any IRGenVisitor::visitFunc_def(ifccParser::Func_defContext *ctx)
{
    std::string funcName = ctx->ID()->getText();
    Type returnType = (ctx->return_type()->getText() == "void") ? Type::VOID : Type::INT;

    // Construire la liste ordonnée des paramètres {nom, type}
    std::vector<std::pair<std::string, Type>> params;
    if (ctx->param_list()) {
        for (auto p : ctx->param_list()->param()) {
            params.push_back({p->ID()->getText(), Type::INT});
        }
    }

    // Créer un CFG frais pour cette fonction
    cfg = new CFG(funcName, returnType, params, backend);
    cfgs.push_back(cfg);

    // Visiter le corps (stmts + return optionnel)
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    if (ctx->return_stmt()) {
        this->visit(ctx->return_stmt());
    }

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Statements
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitDeclarator(ifccParser::DeclaratorContext *ctx)
{
    std::string name = ctx->ID()->getText();
    cfg->add_to_symbol_table(name, Type::INT);
    if (ctx->expr()) {
        std::string src = VISIT_STR(ctx->expr());
        cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {name, src});
    }
    return 0;
}

antlrcpp::Any IRGenVisitor::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    std::string name = ctx->ID()->getText();
    std::string src  = VISIT_STR(ctx->expr());
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {name, src});
    return 0;
}

antlrcpp::Any IRGenVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    if (ctx->expr()) {
        std::string src = VISIT_STR(ctx->expr());
        cfg->current_bb->add_IRInstr(Operation::ret, Type::INT, {src});
    }
    // void : pas d'instruction ret IR, le epilogue suffira
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Leaf expressions
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitExprConst(ifccParser::ExprConstContext *ctx)
{
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT,
                                  {dest, "#" + ctx->CONST()->getText()});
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
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprId(ifccParser::ExprIdContext *ctx)
{
    return antlrcpp::Any(ctx->ID()->getText());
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
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::neg, Type::INT, {dest, src});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprNot(ifccParser::ExprNotContext *ctx)
{
    std::string src  = VISIT_STR(ctx->expr());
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
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(
        ctx->op->getText() == "+" ? Operation::add : Operation::sub,
        Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));
    std::string dest = cfg->create_new_tempvar(Type::INT);
    std::string op   = ctx->op->getText();
    Operation irop = (op == "*") ? Operation::mul
                   : (op == "/") ? Operation::div
                                 : Operation::mod;
    cfg->current_bb->add_IRInstr(irop, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprRelational(ifccParser::ExprRelationalContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(
        ctx->op->getText() == "<" ? Operation::cmp_lt : Operation::cmp_gt,
        Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprEquality(ifccParser::ExprEqualityContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(
        ctx->op->getText() == "==" ? Operation::cmp_eq : Operation::cmp_ne,
        Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitand(ifccParser::ExprBitandContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::band, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitxor(ifccParser::ExprBitxorContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::bxor, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitor(ifccParser::ExprBitorContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));
    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::bor, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}
