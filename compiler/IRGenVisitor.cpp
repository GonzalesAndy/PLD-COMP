#include "IRGenVisitor.h"
#include <string>

// Shorthand: extract std::string result from visiting an expression node.
#define VISIT_STR(expr_ctx) std::any_cast<std::string>(visit(expr_ctx))

// ─────────────────────────────────────────────────────────────────────────────

IRGenVisitor::IRGenVisitor(Backend* backend, const CheckVisitor& check)
    : cfg(new CFG("main", backend))
{
    // Pre-populate the CFG symbol table with unique IR names
    for (auto const& sym : check.declarations()) {
        cfg->add_to_symbol_table(sym->blockPrefix, sym->type);
    }
}

IRGenVisitor::~IRGenVisitor()
{
}

// ─────────────────────────────────────────────────────────────────────────────
//  Statements
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    symbols.enterScope(); // Global scope

    for (auto decl : ctx->decl()) {
        this->visit(decl);
    }

    symbols.enterScope(); // Main scope

    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    this->visit(ctx->return_stmt());

    symbols.leaveScope(); // Main
    symbols.leaveScope(); // Global

    return 0;
}

antlrcpp::Any IRGenVisitor::visitDeclarator(ifccParser::DeclaratorContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    // During IR gen, we MUST use the same unique IR names as in CheckVisitor
    int currentIndex = symbols.getNextIndex();
    std::string irName = varName + "_" + std::to_string(currentIndex);
    
    symbols.declare(varName, Type::INT, irName);

    if (ctx->expr()) {
        std::string src = VISIT_STR(ctx->expr());
        cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {irName, src});
    }
    return 0;
}

antlrcpp::Any IRGenVisitor::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    std::string name = ctx->ID()->getText();
    std::string irName = symbols.lookup(name).blockPrefix;
    std::string src  = VISIT_STR(ctx->expr());
    cfg->current_bb->add_IRInstr(Operation::copy, Type::INT, {irName, src});
    return 0;
}

antlrcpp::Any IRGenVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    std::string src = VISIT_STR(ctx->expr());
    cfg->current_bb->add_IRInstr(Operation::ret, Type::INT, {src});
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
    std::string varName = ctx->ID()->getText();
    std::string irName = symbols.lookup(varName).blockPrefix;
    return antlrcpp::Any(irName);
}

antlrcpp::Any IRGenVisitor::visitExprParen(ifccParser::ExprParenContext *ctx)
{
    return visit(ctx->expr());
}

// ─────────────────────────────────────────────────────────────────────────────
//  Unary expressions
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
//  Binary helper
// ─────────────────────────────────────────────────────────────────────────────

std::pair<std::string,std::string> IRGenVisitor::evalBinary(
    ifccParser::ExprContext* left,
    ifccParser::ExprContext* right)
{
    std::string l = VISIT_STR(left);
    std::string r = VISIT_STR(right);
    return {l, r};
}

// ─────────────────────────────────────────────────────────────────────────────
//  Binary expressions
// ─────────────────────────────────────────────────────────────────────────────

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
