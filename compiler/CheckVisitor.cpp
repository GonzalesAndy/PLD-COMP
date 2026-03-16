#include "CheckVisitor.h"
#include <iostream>

// helper : string "int"/"void" → Type
static Type parseType(const std::string& s)
{
    if (s == "void") return Type::VOID;
    if (s == "int") return Type::INT;
    if (s == "char") return Type::CHAR;
    if (s == "double") return Type::DOUBLE;
    return Type::INT; // par défaut
}

antlrcpp::Any CheckVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    // Passe 1 : enregistrer toutes les signatures (déclarations + définitions)
    for (auto decl : ctx->func_decl()) {
        std::string name = decl->ID()->getText();
        FuncSignature sig;
        sig.returnType = parseType(decl->return_type()->getText());
        if (decl->param_list()) {
            for (auto p : decl->param_list()->param()) {
                sig.paramTypes.push_back(parseType(p->type()->getText()));
            }
        }
        if (!funcTable.count(name)) {
            funcTable[name] = sig;
        }
    }

    for (auto func : ctx->func_def()) {
        std::string name = func->ID()->getText();
        FuncSignature sig;
        sig.returnType = parseType(func->return_type()->getText());
        if (func->param_list()) {
            for (auto p : func->param_list()->param()) {
                sig.paramTypes.push_back(parseType(p->type()->getText()));
            }
        }
        if (funcTable.count(name)) {
            // Already declared: check consistency (could add checks here)
        }
        funcTable[name] = sig;
    }

    // Vérifier qu'un main int existe
    if (!funcTable.count("main") || funcTable["main"].returnType != Type::INT) {
        std::cerr << "error: missing 'int main()' function\n";
        error = true;
    }

    // Passe 2 : visiter chaque corps de fonction
    for (auto func : ctx->func_def()) {
        this->visit(func);
    }

    return 0;
}

antlrcpp::Any CheckVisitor::visitFunc_decl(ifccParser::Func_declContext *ctx)
{
    // Already processed in visitProg pass 1
    return 0;
}

antlrcpp::Any CheckVisitor::visitFunc_def(ifccParser::Func_defContext *ctx)
{
    // Réinitialiser la symbol table locale pour cette fonction
    symbolTable = SymbolTable();
    currentReturnType = parseType(ctx->return_type()->getText());

    symbolTable.enterScope();

    // Enregistrer les paramètres comme variables locales
    if (ctx->param_list()) {
        for (auto p : ctx->param_list()->param()) {
            std::string name = p->ID()->getText();
            Type paramType = parseType(p->type()->getText());
            if (symbolTable.isDeclaredInCurrentScope(name)) {
                std::cerr << "error: duplicate parameter '" << name << "'\n";
                error = true;
            }
            symbolTable.declare(name, paramType);
            symbolTable.markUsed(name); // un paramètre est implicitement "utilisé"
        }
    }

    // Visiter le corps
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    if (ctx->return_stmt()) {
        this->visit(ctx->return_stmt());
    }

    // Avertir sur les variables déclarées mais non lues
    auto topLevelVars = symbolTable.leaveScope();
    for (auto& [name, sym] : topLevelVars) {
        if (!sym.used) {
            std::cerr << "warning: variable '" << name << "' declared but never used\n";
        }
    }

    return 0;
}

antlrcpp::Any CheckVisitor::visitBlock(ifccParser::BlockContext *ctx)
{
    symbolTable.enterScope();
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    auto symbols = symbolTable.leaveScope();
    for (auto& [name, sym] : symbols) {
        if (!sym.used) {
            std::cerr << "warning: variable '" << name << "' declared but never used\n";
        }
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitDecl(ifccParser::DeclContext *ctx)
{
    Type declType = parseType(ctx->type()->getText());

    for (auto decl : ctx->declarator()) {
        std::string varName = decl->ID()->getText();
        if (symbolTable.isDeclaredInCurrentScope(varName)) {
            std::cerr << "error: variable '" << varName << "' already declared\n";
            error = true;
            return 0;
        }
        if (decl->expr()) {
            Type exprType = std::any_cast<Type>(this->visit(decl->expr()));
            if (!canConvertImplicitly(exprType, declType)) {
                std::cerr << "error: cannot initialize variable '" << varName << "' of type '" << typeToString(declType)
                          << "' with expression of type '" << typeToString(exprType) << "'\n";
                error = true;
            }
        }
        symbolTable.declare(varName, declType);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    std::string lhs = ctx->ID()->getText();
    if (!symbolTable.isDeclared(lhs)) {
        std::cerr << "error: variable '" << lhs << "' used but not declared\n";
        error = true;
        return 0;
    }

    Type varType = symbolTable.lookup(lhs).type;
    Type exprType = std::any_cast<Type>(this->visit(ctx->expr()));

    if(!canConvertImplicitly(exprType, varType)) {
        std::cerr << "error: cannot assign expression of type '" << typeToString(exprType)
                  << "' to variable '" << lhs << "' of type '" << typeToString(varType) << "'\n";
        error = true;
    }
    return 0;
}


antlrcpp::Any CheckVisitor::visitExprCall(ifccParser::ExprCallContext *ctx)
{
    std::string name = ctx->ID()->getText();

    if (!funcTable.count(name)) {
        std::cerr << "error: call to undefined function '" << name << "'\n";
        error = true;
        exprTypes[ctx] = Type::VOID;
        return Type::VOID;
    }

    const FuncSignature& sig = funcTable[name];
    int expected = (int)sig.paramTypes.size();
    int got      = (int)ctx->expr().size();
    if (expected != got) {
        std::cerr << "error: function '" << name << "' expects " << expected
                  << " argument(s), got " << got << "\n";
        error = true;
        exprTypes[ctx] = sig.returnType;
        return sig.returnType;
    }

    // Visiter et valider chaque argument
    for (size_t i = 0; i < ctx->expr().size(); i++) {
        Type argType = std::any_cast<Type>(visit(ctx->expr(i)));
        Type paramType = sig.paramTypes[i];
        
        // Vérifier la conversion implicite
        if (!canConvertImplicitly(argType, paramType)) {
            std::cerr << "error: cannot convert argument " << (i+1) 
                      << " from " << typeToString(argType) 
                      << " to " << typeToString(paramType) << "\n";
            error = true;
        }
    }
    
    exprTypes[ctx] = sig.returnType;
    return sig.returnType;
}

antlrcpp::Any CheckVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    if (ctx->expr()) {
        if (currentReturnType == Type::VOID) {
            std::cerr << "error: return with value in void function\n";
            error = true;
        } else {
            Type exprType = std::any_cast<Type>(this->visit(ctx->expr()));
            if (!canConvertImplicitly(exprType, currentReturnType)) {
                std::cerr << "error: cannot return expression of type '" << typeToString(exprType)
                          << "' from function with return type '" << typeToString(currentReturnType) << "'\n";
                error = true;
            }
        }
    } else {
        if (currentReturnType != Type::VOID) {
            std::cerr << "error: return without value in non-void function\n";
            error = true;
        }
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitCondition_stmt(ifccParser::Condition_stmtContext *ctx)
{
    this->visit(ctx->expr());

    for (auto block : ctx->block()) {
        this->visit(block);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitWhile_stmt(ifccParser::While_stmtContext *ctx)
{
    this->visit(ctx->expr());
    this->visit(ctx->block());
    return 0;
}

antlrcpp::Any CheckVisitor::visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    // Variable is both read and written in compound assignment
    symbolTable.markUsed(varName);
    this->visit(ctx->expr());
    
    return 0;
}

antlrcpp::Any CheckVisitor::visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    symbolTable.markUsed(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    symbolTable.markUsed(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    symbolTable.markUsed(varName);
    Type varType = symbolTable.lookup(varName).type;
    exprTypes[ctx] = varType;
    return varType;
}

antlrcpp::Any CheckVisitor::visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    symbolTable.markUsed(varName);
    Type varType = symbolTable.lookup(varName).type;
    exprTypes[ctx] = varType;
    return varType;
}

antlrcpp::Any CheckVisitor::visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    symbolTable.markUsed(varName);
    Type varType = symbolTable.lookup(varName).type;
    exprTypes[ctx] = varType;
    return varType;
}

antlrcpp::Any CheckVisitor::visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    symbolTable.markUsed(varName);
    Type varType = symbolTable.lookup(varName).type;
    exprTypes[ctx] = varType;
    return varType;
}

// ═══════════════════════════════════════════════════════════════════════════
// Expressions simples
// ═══════════════════════════════════════════════════════════════════════════

antlrcpp::Any CheckVisitor::visitExprConst(ifccParser::ExprConstContext *ctx)
{
    std::string text = ctx->CONST()->getText();
    
    // Détecter si c'est un double (contient '.' ou notation scientifique)
    if (text.find('.') != std::string::npos || 
        text.find('e') != std::string::npos || 
        text.find('E') != std::string::npos) {
        exprTypes[ctx] = Type::DOUBLE;
        return Type::DOUBLE;
    } else {
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
}

antlrcpp::Any CheckVisitor::visitExprChar(ifccParser::ExprCharContext *ctx)
{
    exprTypes[ctx] = Type::CHAR;
    return Type::CHAR;
}

antlrcpp::Any CheckVisitor::visitExprParen(ifccParser::ExprParenContext *ctx)
{
    Type innerType = std::any_cast<Type>(visit(ctx->expr()));
    exprTypes[ctx] = innerType;
    return innerType;
}

antlrcpp::Any CheckVisitor::visitExprId(ifccParser::ExprIdContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        exprTypes[ctx] = Type::VOID;  // Type par défaut en cas d'erreur
        return Type::VOID;
    }
    symbolTable.markUsed(varName);
    
    Type varType = symbolTable.lookup(varName).type;
    exprTypes[ctx] = varType;
    return varType;
}

// ═══════════════════════════════════════════════════════════════════════════
// Opérateurs unaires
// ═══════════════════════════════════════════════════════════════════════════

antlrcpp::Any CheckVisitor::visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx)
{
    Type exprType = std::any_cast<Type>(visit(ctx->expr()));
    // Unary minus conserve le type : -5 → int, -3.14 → double
    exprTypes[ctx] = exprType;
    return exprType;
}

antlrcpp::Any CheckVisitor::visitExprNot(ifccParser::ExprNotContext *ctx)
{
    visit(ctx->expr());  // Valider l'expression (n'importe quel type peut être testé)
    exprTypes[ctx] = Type::INT;  // ! retourne toujours 0 ou 1 (int)
    return Type::INT;
}

// ═══════════════════════════════════════════════════════════════════════════
// Opérateurs arithmétiques
// ═══════════════════════════════════════════════════════════════════════════

antlrcpp::Any CheckVisitor::visitExprAddSub(ifccParser::ExprAddSubContext *ctx)
{
    Type leftType  = std::any_cast<Type>(visit(ctx->expr(0)));
    Type rightType = std::any_cast<Type>(visit(ctx->expr(1)));
    
    Type resultType = type_conversion(leftType, rightType);
    exprTypes[ctx] = resultType;
    return resultType;
}

antlrcpp::Any CheckVisitor::visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx)
{
    Type leftType  = std::any_cast<Type>(visit(ctx->expr(0)));
    Type rightType = std::any_cast<Type>(visit(ctx->expr(1)));
    
    // ⚠️ VALIDATION : modulo interdit sur doubles
    if (ctx->op->getText() == "%") {
        if (leftType == Type::DOUBLE || rightType == Type::DOUBLE) {
            std::cerr << "error: modulo operator (%) not allowed on floating-point types\n";
            error = true;
            exprTypes[ctx] = Type::INT;
            return Type::INT;
        }
    }
    
    Type resultType = type_conversion(leftType, rightType);
    exprTypes[ctx] = resultType;
    return resultType;
}

// ═══════════════════════════════════════════════════════════════════════════
// Opérateurs de comparaison (retournent toujours INT)
// ═══════════════════════════════════════════════════════════════════════════

antlrcpp::Any CheckVisitor::visitExprRelational(ifccParser::ExprRelationalContext *ctx)
{
    visit(ctx->expr(0));
    visit(ctx->expr(1));
    // Les comparaisons retournent toujours int (0 ou 1)
    exprTypes[ctx] = Type::INT;
    return Type::INT;
}

antlrcpp::Any CheckVisitor::visitExprEquality(ifccParser::ExprEqualityContext *ctx)
{
    visit(ctx->expr(0));
    visit(ctx->expr(1));
    exprTypes[ctx] = Type::INT;
    return Type::INT;
}

// ═══════════════════════════════════════════════════════════════════════════
// Opérateurs bitwise (interdits sur doubles)
// ═══════════════════════════════════════════════════════════════════════════

antlrcpp::Any CheckVisitor::visitExprBitand(ifccParser::ExprBitandContext *ctx)
{
    Type leftType  = std::any_cast<Type>(visit(ctx->expr(0)));
    Type rightType = std::any_cast<Type>(visit(ctx->expr(1)));
    
    // ⚠️ VALIDATION : bitwise interdit sur doubles
    if (leftType == Type::DOUBLE || rightType == Type::DOUBLE) {
        std::cerr << "error: bitwise AND operator (&) not allowed on floating-point types\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    Type resultType = type_conversion(leftType, rightType);
    exprTypes[ctx] = resultType;
    return resultType;
}

antlrcpp::Any CheckVisitor::visitExprBitxor(ifccParser::ExprBitxorContext *ctx)
{
    Type leftType  = std::any_cast<Type>(visit(ctx->expr(0)));
    Type rightType = std::any_cast<Type>(visit(ctx->expr(1)));
    
    if (leftType == Type::DOUBLE || rightType == Type::DOUBLE) {
        std::cerr << "error: bitwise XOR operator (^) not allowed on floating-point types\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    Type resultType = type_conversion(leftType, rightType);
    exprTypes[ctx] = resultType;
    return resultType;
}

antlrcpp::Any CheckVisitor::visitExprBitor(ifccParser::ExprBitorContext *ctx)
{
    Type leftType  = std::any_cast<Type>(visit(ctx->expr(0)));
    Type rightType = std::any_cast<Type>(visit(ctx->expr(1)));
    
    if (leftType == Type::DOUBLE || rightType == Type::DOUBLE) {
        std::cerr << "error: bitwise OR operator (|) not allowed on floating-point types\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    Type resultType = type_conversion(leftType, rightType);
    exprTypes[ctx] = resultType;
    return resultType;
}

// ═══════════════════════════════════════════════════════════════════════════
// Opérateurs logiques (retournent toujours INT)
// ═══════════════════════════════════════════════════════════════════════════

antlrcpp::Any CheckVisitor::visitExprLogicalAnd(ifccParser::ExprLogicalAndContext *ctx)
{
    visit(ctx->expr(0));
    visit(ctx->expr(1));
    exprTypes[ctx] = Type::INT;  // && retourne 0 ou 1
    return Type::INT;
}

antlrcpp::Any CheckVisitor::visitExprLogicalOr(ifccParser::ExprLogicalOrContext *ctx)
{
    visit(ctx->expr(0));
    visit(ctx->expr(1));
    exprTypes[ctx] = Type::INT;  // || retourne 0 ou 1
    return Type::INT;
}


