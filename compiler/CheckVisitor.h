#pragma once

#include <string>
#include <vector>

#include "type.h"
#include "generated/ifccBaseVisitor.h"
#include "SymbolTable.h"

class CheckVisitor : public ifccBaseVisitor {
public:
        // Signature d'une fonction connue du compilateur
        struct FuncSignature {
            Type              returnType;
            std::vector<Type> paramTypes;
        };

        virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
        virtual antlrcpp::Any visitFunc_def(ifccParser::Func_defContext *ctx) override;
        virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
        virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
        virtual antlrcpp::Any visitExprCall(ifccParser::ExprCallContext *ctx) override;
        virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;
        virtual antlrcpp::Any visitCondition_stmt(ifccParser::Condition_stmtContext *ctx) override;
        
        virtual antlrcpp::Any visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx) override;
        virtual antlrcpp::Any visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx) override;
        virtual antlrcpp::Any visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx) override;
        virtual antlrcpp::Any visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx) override;
        virtual antlrcpp::Any visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx) override;
        virtual antlrcpp::Any visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx) override;

        bool hasError() const { return error; }

        // Table globale des fonctions déclarées {nom → signature}
        std::map<std::string, FuncSignature> funcTable;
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
