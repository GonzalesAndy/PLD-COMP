#include "CheckVisitor.h"
#include <iostream>

antlrcpp::Any CheckVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    this->visit(ctx->return_stmt());

    // Variables déclarées mais jamais utilisées
    for (auto &[name, offset] : symbolTable) {
        if (usedVars.find(name) == usedVars.end()) {
            std::cerr << "warning: variable '" << name << "' declared but never used\n";
        }
    }

    // Affichage debug de la table des symboles
    std::cerr << "=== Symbol Table ===\n";
    for (auto &[name, offset] : symbolTable) {
        std::cerr << "  " << name << " -> " << offset << "(%rbp)\n";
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

        nextOffset -= 4;
        symbolTable[varName] = nextOffset;

        if (decl->expr()) {
            this->visit(decl->expr());
        }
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
