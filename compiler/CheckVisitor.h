#pragma once

#include <string>
#include <vector>

#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"
#include "SymbolTable.h"

class CheckVisitor : public ifccBaseVisitor {
public:
    // ── Existing visitors ─────────────────────────────────────────────────
    virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
    virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
    virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
    virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
    virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;

    // ── Future visitors (implement when grammar is extended) ──────────────
    // virtual antlrcpp::Any visitBlock(ifccParser::BlockContext *ctx) override;
    // virtual antlrcpp::Any visitIf_stmt(ifccParser::If_stmtContext *ctx) override;
    // virtual antlrcpp::Any visitWhile_stmt(ifccParser::While_stmtContext *ctx) override;
    // virtual antlrcpp::Any visitFunc_def(ifccParser::Func_defContext *ctx) override;

    bool hasError() const { return error; }

    /**
     * All declarations in the order they were encountered.
     * Each entry contains the source name, its depth, and its declaration
     * index — enough for IRGenVisitor to assign a unique IR name to each
     * variable, including same-named variables in different scopes.
     */
    const std::vector<SymbolTable::Symbol*>& declarations() const { return declaredOrder; }

    /// Direct access to the symbol table (e.g. for IRGenVisitor queries).
    const SymbolTable& symbolTable() const { return symbols; }

private:
    SymbolTable symbols;
    bool        error = false;

    // Pointers into symbols, kept in declaration order.
    // Valid for the lifetime of this CheckVisitor.
    std::vector<SymbolTable::Symbol*> declaredOrder;
};
