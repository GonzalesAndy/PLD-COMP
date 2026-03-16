#include "CheckVisitor.h"
#include <iostream>

// helper : string "int"/"void" → Type
static Type parseType(const std::string& s)
{
    return s == "void" ? Type::VOID : Type::INT;
}

antlrcpp::Any CheckVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    // Initialiser la table des symboles avec le scope global (profondeur 0)
    symbolTable = SymbolTable();
    symbolTable.enterScope();

    // Ajouter les fonctions standard
    funcTable["getchar"] = {Type::INT, {}};
    funcTable["putchar"] = {Type::INT, {Type::INT}};

    // Passe 1 : enregistrer toutes les signatures (déclarations + définitions)
    for (auto decl : ctx->func_decl()) {
        std::string name = decl->ID()->getText();
        FuncSignature sig;
        sig.returnType = parseType(decl->return_type()->getText());
        if (decl->param_list()) {
            for (auto p : decl->param_list()->param()) {
                sig.paramTypes.push_back(Type::INT);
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
                sig.paramTypes.push_back(Type::INT);
            }
        }
        if (funcTable.count(name)) {
            // Verification de la coherence des appels de fonctions et leurs parametres 4.15
            const FuncSignature& previous = funcTable[name];
            //coherence type de retour
            if (previous.returnType != sig.returnType) {
                std::cerr << "error: conflicting return types for function '" << name << "'\n";
                error = true;
            }
            //coherence nombre de parametres
            if (previous.paramTypes.size() != sig.paramTypes.size()) {
                std::cerr << "error: conflicting number of parameters for function '" << name << "'\n";
                error = true;
            }
            //coherence types des parametres
            if (previous.paramTypes != sig.paramTypes) {
                std::cerr << "error: conflicting parameter types for function '" << name << "'\n";
                error = true;
            }
        }
        funcTable[name] = sig;
    }

    // Déclarations globales
    for (auto decl : ctx->decl()) {
        this->visit(decl);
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

    // Quitter le scope global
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
    // Already processed in visitProg pass 1
    return 0;
}

antlrcpp::Any CheckVisitor::visitFunc_def(ifccParser::Func_defContext *ctx)
{
    // Ne PAS réinitialiser symbolTable ici, on conserve le scope global
    currentReturnType = parseType(ctx->return_type()->getText());

    symbolTable.enterScope(); // Scope de la fonction (paramètres + corps)

    // Enregistrer les paramètres comme variables locales
    if (ctx->param_list()) {
        for (auto p : ctx->param_list()->param()) {
            std::string name = p->ID()->getText();
            if (symbolTable.isDeclaredInCurrentScope(name)) {
                std::cerr << "error: duplicate parameter '" << name << "'\n";
                error = true;
            }
            symbolTable.declare(name, Type::INT);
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
    for (auto decl : ctx->declarator()) {
        std::string varName = decl->ID()->getText();
        if (symbolTable.isDeclaredInCurrentScope(varName)) {
            std::cerr << "error: variable '" << varName << "' already declared\n";
            error = true;
            return 0;
        }
        if (decl->expr()) {
            this->visit(decl->expr());
        }
        symbolTable.declare(varName, Type::INT);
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
        return 0;
    }

    std::string lhs = lhsId->ID()->getText();
    if (!symbolTable.isDeclared(lhs)) {
        std::cerr << "error: variable '" << lhs << "' used but not declared\n";
        error = true;
        return 0;
    }

    this->visit(ctx->expr(1));
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprId(ifccParser::ExprIdContext *ctx)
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

antlrcpp::Any CheckVisitor::visitExprCall(ifccParser::ExprCallContext *ctx)
{
    std::string name = ctx->ID()->getText();

    if (!funcTable.count(name)) {
        std::cerr << "error: call to undefined function '" << name << "'\n";
        error = true;
        return 0;
    }
    

    const FuncSignature& sig = funcTable[name];
    int expected = (int)sig.paramTypes.size();
    int got      = (int)ctx->expr().size();
    if (expected != got) {
        std::cerr << "error: function '" << name << "' expects " << expected
                  << " argument(s), got " << got << "\n";
        error = true;
        return 0;
    }

    // Visiter chaque argument
    for (auto arg : ctx->expr()) {
        this->visit(arg);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    if (ctx->expr()) {
        if (currentReturnType == Type::VOID) {
            std::cerr << "error: return with value in void function\n";
            error = true;
        }
        this->visit(ctx->expr());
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
    loopDepth++;
    this->visit(ctx->block());
    loopDepth--;
    return 0;
}

antlrcpp::Any CheckVisitor::visitDo_while_stmt(ifccParser::Do_while_stmtContext *ctx)
{
    loopDepth++;
    this->visit(ctx->block());
    loopDepth--;
    this->visit(ctx->expr());
    return 0;
}

antlrcpp::Any CheckVisitor::visitFor_loop_stmt(ifccParser::For_loop_stmtContext *ctx)
{
    this->visit(ctx->expr(0)); // init
    this->visit(ctx->expr(1)); // cond
    this->visit(ctx->expr(2)); // step
    loopDepth++;
    this->visit(ctx->block());
    loopDepth--;
    return 0;
}

antlrcpp::Any CheckVisitor::visitBreak_stmt(ifccParser::Break_stmtContext *ctx)
{
    if (loopDepth == 0) {
        std::cerr << "error: 'break' statement outside of loop\n";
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
        return 0;
    }
    
    symbolTable.markUsed(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx)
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

antlrcpp::Any CheckVisitor::visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx)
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

antlrcpp::Any CheckVisitor::visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx)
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
