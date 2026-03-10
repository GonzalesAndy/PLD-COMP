#include "IRGenVisitor.h"
#include <string>

// Shorthand: extract std::string result from visiting an expression node.
#define VISIT_STR(expr_ctx) std::any_cast<std::string>(visit(expr_ctx))

// ─────────────────────────────────────────────────────────────────────────────

IRGenVisitor::IRGenVisitor(Backend* backend, const CheckVisitor& check)
    : cfg(new CFG("main", backend))
{
    for (const std::string& name : check.declaredOrder) {
        cfg->add_to_symbol_table(name, Type::INT);
    }
}

IRGenVisitor::~IRGenVisitor()
{
    // CFG and its BasicBlocks / IRInstrs own their memory.
    // For a simple single-function compiler the OS reclaims it on exit.
}

// ─────────────────────────────────────────────────────────────────────────────
//  Statements
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    // Just walk all children; assembly is emitted later via cfg->gen_asm().
    visitChildren(ctx);
    return 0;
}

antlrcpp::Any IRGenVisitor::visitDeclarator(ifccParser::DeclaratorContext *ctx)
{
    // The symbol table was pre-populated from CheckVisitor; only emit the
    // optional initialiser copy here.
    std::string name = ctx->ID()->getText();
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
    std::string src = VISIT_STR(ctx->expr());
    cfg->current_bb->add_IRInstr(Operation::ret, Type::INT, {src});
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Leaf expressions
// ─────────────────────────────────────────────────────────────────────────────

antlrcpp::Any IRGenVisitor::visitExprConst(ifccParser::ExprConstContext *ctx)
{
    /*
    std::string dest = cfg->create_new_tempvar(Type::INT);
    int value = std::stoi(ctx->CONST()->getText());

    cfg->current_bb->add_IRInstr(Operation::ldconst, Type::INT,
                                  {dest, "#" + ctx->CONST()->getText()});

    constValues[dest] = value;

    return antlrcpp::Any(dest); */

    //on retourne directement la cste sans créer de variable temporaire, pour propagation de constantes
    return antlrcpp::Any(makeConstant(std::stoi(ctx->CONST()->getText())));

}

antlrcpp::Any IRGenVisitor::visitExprChar(ifccParser::ExprCharContext *ctx)
{
    // Parse the character literal to its integer value.
    std::string text = ctx->CHAR()->getText();  // e.g. 'a' or '\n'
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
    // A variable is already in the symbol table — just return its name.
    return antlrcpp::Any(ctx->ID()->getText());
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

    //Ajout Propagation de constantes
    if(isConstant(src)) {
        int value = getConstantValue(src);
        int result = -value;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::neg, Type::INT, {dest, src});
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

    //Ajout Propagation de constantes
    if(isConstant(l) && isConstant(r)) {
        int leftVal = getConstantValue(l);
        int rightVal = getConstantValue(r);
        int result = (ctx->op->getText() == "+") ? (leftVal + rightVal) : (leftVal - rightVal);
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(
        ctx->op->getText() == "+" ? Operation::add : Operation::sub,
        Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    //Ajout Propagation de constantes
    if(isConstant(l) && isConstant(r)) {
        int leftVal = getConstantValue(l);
        int rightVal = getConstantValue(r);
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

    //Ajout Propagation de constantes
    if(isConstant(l) && isConstant(r)) {
        int leftVal = getConstantValue(l);
        int rightVal = getConstantValue(r);
        int result;
        if(ctx->op->getText() == "<") {
            result = (leftVal < rightVal) ? 1 : 0;
        } else {
            result = (leftVal > rightVal) ? 1 : 0;
        }
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(
        ctx->op->getText() == "<" ? Operation::cmp_lt : Operation::cmp_gt,
        Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprEquality(ifccParser::ExprEqualityContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    //Ajout Propagation de constantes
    if(isConstant(l) && isConstant(r)) {
        int leftVal = getConstantValue(l);
        int rightVal = getConstantValue(r);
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
        Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitand(ifccParser::ExprBitandContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    //Ajout Propagation de constantes
    if(isConstant(l) && isConstant(r)) {
        int leftVal = getConstantValue(l);
        int rightVal = getConstantValue(r);
        int result = leftVal & rightVal;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::band, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitxor(ifccParser::ExprBitxorContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    //Ajout Propagation de constantes
    if(isConstant(l) && isConstant(r)) {
        int leftVal = getConstantValue(l);
        int rightVal = getConstantValue(r);
        int result = leftVal ^ rightVal;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::bxor, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
}

antlrcpp::Any IRGenVisitor::visitExprBitor(ifccParser::ExprBitorContext *ctx)
{
    auto [l, r] = evalBinary(ctx->expr(0), ctx->expr(1));

    //Ajout Propagation de constantes
    if(isConstant(l) && isConstant(r)) {
        int leftVal = getConstantValue(l);
        int rightVal = getConstantValue(r);
        int result = leftVal | rightVal;
        return antlrcpp::Any(makeConstant(result));
    }

    std::string dest = cfg->create_new_tempvar(Type::INT);
    cfg->current_bb->add_IRInstr(Operation::bor, Type::INT, {dest, l, r});
    return antlrcpp::Any(dest);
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