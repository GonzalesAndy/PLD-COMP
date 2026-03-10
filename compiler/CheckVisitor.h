#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"

class CheckVisitor : public ifccBaseVisitor {
    public:
        virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
        virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
        virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
        virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;
        virtual antlrcpp::Any visitCondition_stmt(ifccParser::Condition_stmtContext *ctx) override;
        virtual antlrcpp::Any visitWhile_stmt(ifccParser::While_stmtContext *ctx) override;
        
        virtual antlrcpp::Any visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx) override;
        virtual antlrcpp::Any visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx) override;
        virtual antlrcpp::Any visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx) override;
        virtual antlrcpp::Any visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx) override;
        virtual antlrcpp::Any visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx) override;
        virtual antlrcpp::Any visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx) override;


        bool hasError() const { return error; }
        std::vector<std::string> declaredOrder;

    private:
        std::map<std::string, bool> symbolTable;
        std::set<std::string> usedVars;
        bool error = false;
};
