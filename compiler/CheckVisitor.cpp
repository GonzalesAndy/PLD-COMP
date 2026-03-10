#include "CheckVisitor.h"
#include <iostream>

antlrcpp::Any CheckVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    this->visit(ctx->return_stmt());

    // Warn about variables declared but never read.
    for (auto &[name, declared] : symbolTable) {
        if (usedVars.find(name) == usedVars.end()) {
            std::cerr << "warning: variable '" << name << "' declared but never used\n";
        }
    }

    return 0;
}

antlrcpp::Any CheckVisitor::visitDecl(ifccParser::DeclContext *ctx)
{
    for (auto decl : ctx->declarator()) {
        std::string varName = decl->ID()->getText();

        if (symbolTable.count(varName)) {
            std::cerr << "error: variable '" << varName << "' already declared\n";
            error = true;
            return 0;
        }

        // Visit the initialiser expression BEFORE inserting the variable so that
        // a self-referencing declaration like  int x = x;  is caught as an error.
        if (decl->expr()) {
            this->visit(decl->expr());
        }

        symbolTable[varName] = true;
        declaredOrder.push_back(varName);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    std::string lhs = ctx->ID()->getText();

    if (!symbolTable.count(lhs)) {
        std::cerr << "error: variable '" << lhs << "' used but not declared\n";
        error = true;
        return 0;
    }

    this->visit(ctx->expr());

    return 0;
}

antlrcpp::Any CheckVisitor::visitExprId(ifccParser::ExprIdContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    usedVars.insert(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    this->visit(ctx->expr());
    return 0;
}

antlrcpp::Any CheckVisitor::visitCondition_stmt(ifccParser::Condition_stmtContext *ctx)
{
    this->visit(ctx->expr());

    for (auto block : ctx->block()) {
        visitChildren(block);
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitWhile_stmt(ifccParser::While_stmtContext *ctx)
{
    this->visit(ctx->expr());
    visitChildren(ctx->block());
    return 0;
}

antlrcpp::Any CheckVisitor::visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    // Variable is both read and written in compound assignment
    usedVars.insert(varName);
    this->visit(ctx->expr());
    
    return 0;
}

antlrcpp::Any CheckVisitor::visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    usedVars.insert(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    usedVars.insert(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    usedVars.insert(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    usedVars.insert(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    usedVars.insert(varName);
    return 0;
}

antlrcpp::Any CheckVisitor::visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx)
{
    std::string varName = ctx->ID()->getText();
    
    if (!symbolTable.count(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    
    usedVars.insert(varName);
    return 0;
}
