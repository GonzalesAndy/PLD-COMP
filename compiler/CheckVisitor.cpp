#include "CheckVisitor.h"
#include <iostream>

antlrcpp::Any CheckVisitor::visitProg(ifccParser::ProgContext *ctx)
{
    // 1. Enter global scope
    symbols.enterScope();

    // 2. Visit global declarations
    for (auto decl : ctx->decl()) {
        this->visit(decl);
    }

    // 3. Enter 'main' scope
    symbols.enterScope();

    // 4. Visit 'main' body
    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }
    this->visit(ctx->return_stmt());

    // 5. Leave 'main' scope
    auto mainSymbols = symbols.leaveScope();
    for (auto const& [name, sym] : mainSymbols) {
        if (!sym->used) {
            std::cerr << "warning: variable '" << name << "' declared but never used in main\n";
        }
    }

    // 6. Leave global scope
    auto globalSymbols = symbols.leaveScope();
    for (auto const& [name, sym] : globalSymbols) {
        if (!sym->used) {
            std::cerr << "warning: global variable '" << name << "' declared but never used\n";
        }
    }

    return 0;
}

antlrcpp::Any CheckVisitor::visitDecl(ifccParser::DeclContext *ctx)
{
    for (auto decl : ctx->declarator()) {
        std::string varName = decl->ID()->getText();

        // Reject redeclaration in the same scope
        if (symbols.isDeclaredInCurrentScope(varName)) {
            std::cerr << "error: variable '" << varName << "' already declared in this scope\n";
            error = true;
            return 0;
        }

        // Visit the initialiser expression BEFORE declaring the variable
        if (decl->expr()) {
            this->visit(decl->expr());
        }

        // Declare the variable with a unique blockPrefix (IR name)
        // We use name + index to guarantee uniqueness even with shadowing.
        int currentIndex = symbols.getNextIndex();
        std::string irName = varName + "_" + std::to_string(currentIndex);
        SymbolTable::Symbol* sym = symbols.declare(varName, Type::INT, irName);
        if (sym) {
            declaredOrder.push_back(sym);
        } else {
            // Should not happen if isDeclaredInCurrentScope was checked
            error = true;
        }
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    std::string lhs = ctx->ID()->getText();

    if (!symbols.isDeclared(lhs)) {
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
    if (!symbols.markUsed(varName)) {
        std::cerr << "error: variable '" << varName << "' used but not declared\n";
        error = true;
        return 0;
    }
    return 0;
}

antlrcpp::Any CheckVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    this->visit(ctx->expr());
    return 0;
}
