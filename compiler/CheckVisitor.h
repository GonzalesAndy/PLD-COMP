#pragma once

#include <map>
#include <set>
#include <string>

#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"

class CheckVisitor : public ifccBaseVisitor {
    public:
        virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
        virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
        virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
        virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;

        bool hasError() const { return error; }
        std::map<std::string, int> symbolTable;

    protected:
        std::set<std::string> usedVars;
        int nextOffset = 0;
        bool error = false;
};
