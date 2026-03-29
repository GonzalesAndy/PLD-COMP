/**
 * @file CheckVisitor.cpp
 * @brief Implementation of semantic analysis for the ifcc compiler
 * @details Implements the visitor methods for type checking, variable validation,
 *          and function call verification during the first compilation pass.
 * @author PLD-COMP Project
 */

#include "CheckVisitor.h"
#include <iostream>
#include <set>

/**
 * @brief Helper function to parse a type from a type context
 * @param typeCtx Parser context for a type specifier
 * @return Parsed Type enumeration value
 * @details Determines whether type is a pointer by checking for '*' in text
 */
static Type parseType(ifccParser::TypeContext* typeCtx)
{
    std::string base = typeCtx->getText();

    if (base == "void" || base == "void*") {
        return Type::VOID;
    }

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

static Type parseReturnType(ifccParser::Return_typeContext* retCtx)
{
    if (!retCtx->type()) {
        
        return Type::VOID;
    }
    return parseType(retCtx->type());
}

<<<<<<< HEAD
static bool isZeroLiteral(ifccParser::ExprContext* ctx) {
    if (auto c = dynamic_cast<ifccParser::ExprConstContext*>(ctx)) {
        return c->CONST()->getText() == "0";
    }
    return false;
=======
static Type parseParamType(ifccParser::ParamContext* paramCtx)
{
    Type t = parseType(paramCtx->type());
    if (paramCtx->getText().find("[]") == std::string::npos) {
        return t;
    }
    Type ptr = pointerTo(t);
    return (ptr == Type::VOID) ? t : ptr;
>>>>>>> fddba72 (feat: Add array address handling and size expression support in CFG and IRGenVisitor)
}

static bool isConstantExprForCase(ifccParser::ExprContext* ctx)
{
    if (dynamic_cast<ifccParser::ExprConstContext*>(ctx) != nullptr) {
        return true;
    }
    if (dynamic_cast<ifccParser::ExprCharContext*>(ctx) != nullptr) {
        return true;
    }
    if (auto* paren = dynamic_cast<ifccParser::ExprParenContext*>(ctx)) {
        return isConstantExprForCase(paren->expr());
    }
    if (auto* unaryMinus = dynamic_cast<ifccParser::ExprUnaryMinusContext*>(ctx)) {
        return isConstantExprForCase(unaryMinus->expr());
    }
    if (auto* unaryNot = dynamic_cast<ifccParser::ExprNotContext*>(ctx)) {
        return isConstantExprForCase(unaryNot->expr());
    }
    if (auto* addsub = dynamic_cast<ifccParser::ExprAddSubContext*>(ctx)) {
        return isConstantExprForCase(addsub->expr(0)) && isConstantExprForCase(addsub->expr(1));
    }
    if (auto* muldiv = dynamic_cast<ifccParser::ExprMulDivModContext*>(ctx)) {
        return isConstantExprForCase(muldiv->expr(0)) && isConstantExprForCase(muldiv->expr(1));
    }
    return false;
}

static int evalConstantExprForCase(ifccParser::ExprContext* ctx)
{
    if (auto* c = dynamic_cast<ifccParser::ExprConstContext*>(ctx)) {
        std::string txt = c->CONST()->getText();
        if (txt.find('.') != std::string::npos || txt.find('e') != std::string::npos || txt.find('E') != std::string::npos) {
            return static_cast<int>(std::stod(txt));
        }
        return std::stoi(txt);
    }
    if (auto* ch = dynamic_cast<ifccParser::ExprCharContext*>(ctx)) {
        std::string txt = ch->CHAR()->getText();
        if (txt.size() == 3) return txt[1];
        if (txt == "'\\n'") return '\n';
        if (txt == "'\\t'") return '\t';
        if (txt == "'\\r'") return '\r';
        if (txt == "'\\\\'") return '\\';
        if (txt == "'\\\''") return '\'';
        return 0;
    }
    if (auto* paren = dynamic_cast<ifccParser::ExprParenContext*>(ctx)) {
        return evalConstantExprForCase(paren->expr());
    }
    if (auto* unaryMinus = dynamic_cast<ifccParser::ExprUnaryMinusContext*>(ctx)) {
        return -evalConstantExprForCase(unaryMinus->expr());
    }
    if (auto* unaryNot = dynamic_cast<ifccParser::ExprNotContext*>(ctx)) {
        return !evalConstantExprForCase(unaryNot->expr());
    }
    if (auto* addsub = dynamic_cast<ifccParser::ExprAddSubContext*>(ctx)) {
        int l = evalConstantExprForCase(addsub->expr(0));
        int r = evalConstantExprForCase(addsub->expr(1));
        return addsub->op->getText() == "+" ? l + r : l - r;
    }
    if (auto* muldiv = dynamic_cast<ifccParser::ExprMulDivModContext*>(ctx)) {
        int l = evalConstantExprForCase(muldiv->expr(0));
        int r = evalConstantExprForCase(muldiv->expr(1));
        if (muldiv->op->getText() == "*") return l * r;
        if (muldiv->op->getText() == "/") return l / r;
        return l % r;
    }
    throw std::runtime_error("non constant case label");
}

antlrcpp::Any CheckVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    
    symbolTable = SymbolTable();
    symbolTable.enterScope();

    funcTable["getchar"] = {Type::INT, {}};
    funcTable["putchar"] = {Type::INT, {Type::INT}};

    for (auto decl : ctx->func_decl()) {
        std::string name = decl->ID()->getText();
        FuncSignature sig;
        sig.returnType = parseReturnType(decl->return_type());
        if (decl->param_list()) {
            for (auto p : decl->param_list()->param()) {
                sig.paramTypes.push_back(parseParamType(p));
            }
        }
        if (!funcTable.count(name)) {
            funcTable[name] = sig;
        }
    }

    for (auto func : ctx->func_def()) {
        std::string name = func->ID()->getText();
        FuncSignature sig;
        sig.returnType = parseReturnType(func->return_type());
        if (func->param_list()) {
            for (auto p : func->param_list()->param()) {
                sig.paramTypes.push_back(parseParamType(p));
            }
        }
        if (funcTable.count(name)) {
            
            const FuncSignature& previous = funcTable[name];
            
            if (previous.returnType != sig.returnType) {
                std::cerr << "error: conflicting return types for function '" << name << "'\n";
                error = true;
            }
            
            if (previous.paramTypes.size() != sig.paramTypes.size()) {
                std::cerr << "error: conflicting number of parameters for function '" << name << "'\n";
                error = true;
            }
            
            if (previous.paramTypes != sig.paramTypes) {
                std::cerr << "error: conflicting parameter types for function '" << name << "'\n";
                error = true;
            }
        }
        funcTable[name] = sig;
    }

    for (auto decl : ctx->decl()) {
        this->visit(decl);
    }

    if (!funcTable.count("main") || funcTable["main"].returnType != Type::INT) {
        std::cerr << "error: missing 'int main()' function\n";
        error = true;
    }

    for (auto func : ctx->func_def()) {
        this->visit(func);
    }

    auto globalVars = symbolTable.leaveScope();
    for (auto& [name, sym] : globalVars) {
        if (!sym.used) {
            std::cerr << "warning: global variable '" << name << "' declared but never used\n";
        }
    }
    for (auto& [name, sig] : funcTable) {
        bool defined = false;
        for (auto func : ctx->func_def()) {
            if (func->ID()->getText() == name) { defined = true; break; }
        }
        if (!defined && name != "putchar" && name != "getchar") {
            std::cerr << "error: function '" << name << "' declared but never defined\n";
            error = true;
        }
    }

    return 0;
}

antlrcpp::Any CheckVisitor::visitFunc_decl(ifccParser::Func_declContext *ctx)
{
    
    return 0;
}

antlrcpp::Any CheckVisitor::visitFunc_def(ifccParser::Func_defContext *ctx)
{
    
    currentReturnType = parseReturnType(ctx->return_type());

    symbolTable.enterScope(); 

    if (ctx->param_list()) {
        for (auto p : ctx->param_list()->param()) {
            std::string name = p->ID()->getText();
            Type paramType = parseParamType(p);
            if (symbolTable.isDeclaredInCurrentScope(name)) {
                std::cerr << "error: duplicate parameter '" << name << "'";
                error = true;
            }
            symbolTable.declare(name, paramType);
            symbolTable.markUsed(name);
        }
    }

    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    if (ctx->return_stmt()) {
        this->visit(ctx->return_stmt());
    }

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
    Type baseType = parseType(ctx->type());

    for (auto decl : ctx->declarator()) {
        std::string varName = decl->ID()->getText();
        if (symbolTable.isDeclaredInCurrentScope(varName)) {
            std::cerr << "error: variable '" << varName << "' already declared";
            error = true;
            return 0;
        }

        Type varType = baseType;
        if (decl->children.size() > 0 && decl->children[0]->getText() == "*") {
            
            varType = pointerTo(baseType);
        }

        if (decl->expr()) {
            Type exprType = std::any_cast<Type>(this->visit(decl->expr()));
            if (!canConvertImplicitly(exprType, varType, isZeroLiteral(decl->expr()))) {
                std::cerr << "error: cannot initialize variable '" << varName << "' of type '" << typeToString(varType)
                          << "' with expression of type '" << typeToString(exprType) << "'";
                error = true;
            }
        }

        symbolTable.declare(varName, varType);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitDecl_for(ifccParser::Decl_forContext *ctx)
{
    Type baseType = parseType(ctx->type());

    for (auto decl : ctx->declarator()) {
        std::string varName = decl->ID()->getText();
        if (symbolTable.isDeclaredInCurrentScope(varName)) {
            std::cerr << "error: variable '" << varName << "' already declared";
            error = true;
            return 0;
        }

        Type varType = baseType;
        if (decl->children.size() > 0 && decl->children[0]->getText() == "*") {
            varType = pointerTo(baseType);
        }

        if (decl->expr()) {
            Type exprType = std::any_cast<Type>(this->visit(decl->expr()));
            if (!canConvertImplicitly(exprType, varType)) {
                std::cerr << "error: cannot initialize variable '" << varName << "' of type '" << typeToString(varType)
                          << "' with expression of type '" << typeToString(exprType) << "'";
                error = true;
            }
        }

        symbolTable.declare(varName, varType);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprAssign(ifccParser::ExprAssignContext *ctx)
{
    auto* lhsExpr = ctx->expr(0);
    auto* lhsId = dynamic_cast<ifccParser::ExprIdContext*>(lhsExpr);
    if (lhsId == nullptr) {
        std::cerr << "error: left-hand side of assignment must be a variable\n";
        error = true;
        return Type::INT;
    }

    std::string lhs = lhsId->ID()->getText();
    if (!symbolTable.isDeclared(lhs)) {
        std::cerr << "error: variable '" << lhs << "' used but not declared\n";
        error = true;
        return Type::INT;
    }

    Type varType = symbolTable.lookup(lhs).type;
    Type exprType = std::any_cast<Type>(this->visit(ctx->expr(1)));

    if (!canConvertImplicitly(exprType, varType, isZeroLiteral(ctx->expr(1)))) {
        std::cerr << "error: cannot assign expression of type '" << typeToString(exprType)
                  << "' to variable '" << lhs << "' of type '" << typeToString(varType) << "'";
        error = true;
    }
    exprTypes[ctx] = varType; return varType;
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

    for (size_t i = 0; i < ctx->expr().size(); i++) {
        Type argType = std::any_cast<Type>(visit(ctx->expr(i)));
        Type paramType = sig.paramTypes[i];
        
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

    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitWhile_stmt(ifccParser::While_stmtContext *ctx)
{
    this->visit(ctx->expr());
    loopDepth++;
    this->visit(ctx->stmt());
    loopDepth--;
    return 0;
}

antlrcpp::Any CheckVisitor::visitDo_while_stmt(ifccParser::Do_while_stmtContext *ctx)
{
    loopDepth++;
    this->visit(ctx->stmt());
    loopDepth--;
    this->visit(ctx->expr());
    return 0;
}

antlrcpp::Any CheckVisitor::visitFor_loop_stmt(ifccParser::For_loop_stmtContext *ctx)
{
    if (ctx->for_init()) {
        this->visit(ctx->for_init());
    }
    this->visit(ctx->expr(0));
    this->visit(ctx->expr(1));
    loopDepth++;
    this->visit(ctx->stmt());
    loopDepth--;
    return 0;
}

antlrcpp::Any CheckVisitor::visitSwitch_stmt(ifccParser::Switch_stmtContext *ctx)
{
    Type switchExprType = std::any_cast<Type>(visit(ctx->expr()));
    if (!isIntegerType(switchExprType)) {
        std::cerr << "error: switch expression must have an integer type\n";
        error = true;
    }

    switchDepth++;

    bool sawDefault = false;
    std::set<int> seenCaseValues;

    for (auto* item : ctx->switch_item()) {
        auto* label = item->case_label();
        if (label->expr() == nullptr) {
            if (sawDefault) {
                std::cerr << "error: multiple default labels in switch\n";
                error = true;
            }
            sawDefault = true;
        } else {
            Type caseType = std::any_cast<Type>(visit(label->expr()));
            if (!isIntegerType(caseType)) {
                std::cerr << "error: case label must have an integer type\n";
                error = true;
            }
            if (!isConstantExprForCase(label->expr())) {
                std::cerr << "error: case label must be a constant expression\n";
                error = true;
            } else {
                int caseVal = evalConstantExprForCase(label->expr());
                if (seenCaseValues.find(caseVal) != seenCaseValues.end()) {
                    std::cerr << "error: duplicate case label value " << caseVal << "\n";
                    error = true;
                }
                seenCaseValues.insert(caseVal);
            }
        }

        for (auto* stmt : item->stmt()) {
            visit(stmt);
        }
    }

    switchDepth--;
    return 0;
}

antlrcpp::Any CheckVisitor::visitBreak_stmt(ifccParser::Break_stmtContext *ctx)
{
    if (loopDepth == 0 && switchDepth == 0) {
        std::cerr << "error: 'break' statement outside of loop or switch\n";
        error = true;
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitContinue_stmt(ifccParser::Continue_stmtContext *ctx)
{
    if (loopDepth == 0) {
        std::cerr << "error: 'continue' statement outside of loop\n";
        error = true;
    }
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

antlrcpp::Any CheckVisitor::visitExprAddressOf(ifccParser::ExprAddressOfContext *ctx)
{
    std::string varName = ctx->ID()->getText();

    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: cannot take address of undeclared variable '" << varName << "'\n";
        error = true;
        return 0;
    }

    symbolTable.markUsed(varName);
    const SymbolTable::Symbol& sym = symbolTable.lookup(varName);

    Type targetType = sym.type;
    if (ctx->expr() != nullptr) {
        bool isArray = sym.arraySize >= 0;
        bool isPtr = isPointer(sym.type);
        if (!isArray && !isPtr) {
            std::cerr << "error: cannot index non-array, non-pointer variable '" << varName << "'\n";
            error = true;
            exprTypes[ctx] = Type::INT_PTR;
            return Type::INT_PTR;
        }

        Type indexType = std::any_cast<Type>(visit(ctx->expr()));
        if (!isIntegerType(indexType)) {
            std::cerr << "error: array index must be an integer type\n";
            error = true;
        }

        targetType = isArray ? sym.type : pointedType(sym.type);
    }

    Type resType = pointerTo(targetType);
    if (resType == Type::VOID) {
        std::cerr << "error: cannot take address of expression of type '" << typeToString(targetType) << "'\n";
        error = true;
        resType = Type::INT_PTR;
    }
    exprTypes[ctx] = resType;
    return resType;
}

antlrcpp::Any CheckVisitor::visitExprSizeof(ifccParser::ExprSizeofContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    if (!symbolTable.isDeclared(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }

    const SymbolTable::Symbol& sym = symbolTable.lookup(varName);
    if (ctx->expr() != nullptr) {
        Type indexType = std::any_cast<Type>(visit(ctx->expr()));
        if (!isIntegerType(indexType)) {
            std::cerr << "error: array index must be an integer type\n";
            error = true;
        }

        bool isArray = sym.arraySize >= 0;
        bool isPtr = isPointer(sym.type);
        if (!isArray && !isPtr) {
            std::cerr << "error: '" << varName << "' is not an array or pointer\n";
            error = true;
        }
    }

    symbolTable.markUsed(varName);
    exprTypes[ctx] = Type::INT;
    return Type::INT;
}

antlrcpp::Any CheckVisitor::visitExprDereference(ifccParser::ExprDereferenceContext *ctx)
{
    
    Type exprType = std::any_cast<Type>(this->visit(ctx->expr()));

    Type resType = isPointer(exprType) ? pointedType(exprType) : Type::INT;
    exprTypes[ctx] = resType;
    return resType;
}

antlrcpp::Any CheckVisitor::visitDeref_assign_stmt(ifccParser::Deref_assign_stmtContext *ctx)
{
    
    this->visit(ctx->expr(0));  
    this->visit(ctx->expr(1));  

    return 0;
}

antlrcpp::Any CheckVisitor::visitExprConst(ifccParser::ExprConstContext *ctx)
{
    std::string text = ctx->CONST()->getText();
    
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
        exprTypes[ctx] = Type::VOID;  
        return Type::VOID;
    }
    symbolTable.markUsed(varName);
    
    Type varType = symbolTable.lookup(varName).type;
    exprTypes[ctx] = varType;
    return varType;
}

antlrcpp::Any CheckVisitor::visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx)
{
    Type exprType = std::any_cast<Type>(visit(ctx->expr()));
    
    exprTypes[ctx] = exprType;
    return exprType;
}

antlrcpp::Any CheckVisitor::visitExprNot(ifccParser::ExprNotContext *ctx)
{
    visit(ctx->expr());  
    exprTypes[ctx] = Type::INT;  
    return Type::INT;
}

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

antlrcpp::Any CheckVisitor::visitExprRelational(ifccParser::ExprRelationalContext *ctx)
{
    visit(ctx->expr(0));
    visit(ctx->expr(1));
    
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

antlrcpp::Any CheckVisitor::visitExprBitand(ifccParser::ExprBitandContext *ctx)
{
    Type leftType  = std::any_cast<Type>(visit(ctx->expr(0)));
    Type rightType = std::any_cast<Type>(visit(ctx->expr(1)));
    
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

antlrcpp::Any CheckVisitor::visitExprLogicalAnd(ifccParser::ExprLogicalAndContext *ctx)
{
    visit(ctx->expr(0));
    visit(ctx->expr(1));
    exprTypes[ctx] = Type::INT;  
    return Type::INT;
}

antlrcpp::Any CheckVisitor::visitExprLogicalOr(ifccParser::ExprLogicalOrContext *ctx)
{
    visit(ctx->expr(0));
    visit(ctx->expr(1));
    exprTypes[ctx] = Type::INT;  
    return Type::INT;
}

antlrcpp::Any CheckVisitor::visitArray_decl(ifccParser::Array_declContext *ctx)
{
    Type baseType = parseType(ctx->type());
    std::string arrayName = ctx->ID()->getText();

    int arraySize = -1;
    if (ctx->CONST()) {
        std::string sizeStr = ctx->CONST()->getText();
        arraySize = std::stoi(sizeStr);
    } else if (ctx->expr().size() > 0) {
        arraySize = static_cast<int>(ctx->expr().size());
    }

    if (arraySize <= 0) {
        std::cerr << "error: array size must be positive, got " << arraySize << "\n";
        error = true;
        return 0;
    }
    
    if (symbolTable.isDeclaredInCurrentScope(arrayName)) {
        std::cerr << "error: array '" << arrayName << "' already declared\n";
        error = true;
        return 0;
    }
    
    symbolTable.declare(arrayName, baseType);
    auto& sym = const_cast<SymbolTable::Symbol&>(symbolTable.lookup(arrayName));
    sym.arraySize = arraySize;
    
    if (ctx->expr().size() > 0) {
        
        for (size_t i = 0; i < ctx->expr().size(); i++) {
            Type exprType = std::any_cast<Type>(visit(ctx->expr(i)));
            if (!canConvertImplicitly(exprType, baseType)) {
                std::cerr << "error: array initializer element " << i 
                          << " has incompatible type\n";
                error = true;
            }
        }
        
        if ((int)ctx->expr().size() > arraySize) {
            std::cerr << "error: array initializer has more elements (" 
                      << ctx->expr().size() << ") than array size (" 
                      << arraySize << ")\n";
            error = true;
        }
    }
    
    return 0;
}

antlrcpp::Any CheckVisitor::visitArray_assign_stmt(ifccParser::Array_assign_stmtContext *ctx)
{
    std::string arrayName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(arrayName)) {
        std::cerr << "error: array '" << arrayName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    const SymbolTable::Symbol& arraySym = symbolTable.lookup(arrayName);
    
    bool isArray = arraySym.arraySize >= 0;
    bool isPtr = isPointer(arraySym.type);
    if (!isArray && !isPtr) {
        std::cerr << "error: '" << arrayName << "' is not an array or pointer\n";
        error = true;
        return 0;
    }

    Type elemType = isArray ? arraySym.type : pointedType(arraySym.type);

    Type indexType = std::any_cast<Type>(visit(ctx->expr(0)));
    if (!isIntegerType(indexType)) {
        std::cerr << "error: array index must be an integer type\n";
        error = true;
    }
    
    Type valueType = std::any_cast<Type>(visit(ctx->expr(1)));
    if (!canConvertImplicitly(valueType, elemType)) {
        std::cerr << "error: cannot assign value of type '" << typeToString(valueType)
                  << "' to array element of type '" << typeToString(elemType) << "'\n";
        error = true;
    }
    
    symbolTable.markUsed(arrayName);
    
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprArrayAccess(ifccParser::ExprArrayAccessContext *ctx)
{
    std::string arrayName = ctx->ID()->getText();
    
    if (!symbolTable.isDeclared(arrayName)) {
        std::cerr << "error: array '" << arrayName << "' used but not declared\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }
    
    const SymbolTable::Symbol& arraySym = symbolTable.lookup(arrayName);
    
    bool isArray = arraySym.arraySize >= 0;
    bool isPtr = isPointer(arraySym.type);
    if (!isArray && !isPtr) {
        std::cerr << "error: '" << arrayName << "' is not an array or pointer\n";
        error = true;
        exprTypes[ctx] = Type::INT;
        return Type::INT;
    }

    Type elemType = isArray ? arraySym.type : pointedType(arraySym.type);

    Type indexType = std::any_cast<Type>(visit(ctx->expr()));
    if (!isIntegerType(indexType)) {
        std::cerr << "error: array index must be an integer type\n";
        error = true;
    }
    
    symbolTable.markUsed(arrayName);
    
    exprTypes[ctx] = elemType;
    return elemType;
}
