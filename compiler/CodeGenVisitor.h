#pragma once


#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"
#include <map>
#include <string>




class  CodeGenVisitor : public ifccBaseVisitor {
	public:
        CodeGenVisitor(std::map<std::string, int> &symbolTable) : symbolTable(symbolTable) {
            for (auto &[name, offset] : symbolTable) {
                if (offset < nextOffset) nextOffset = offset;
            }
        }

        virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
        virtual antlrcpp::Any visitDecl_stmt(ifccParser::Decl_stmtContext *ctx) override;
        virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitExprVar(ifccParser::ExprVarContext *ctx) override;
        virtual antlrcpp::Any visitExprConst(ifccParser::ExprConstContext *ctx) override;
        virtual antlrcpp::Any visitExprParen(ifccParser::ExprParenContext *ctx) override;
        virtual antlrcpp::Any visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx) override;
        virtual antlrcpp::Any visitExprUnaryNot(ifccParser::ExprUnaryNotContext *ctx) override;
        virtual antlrcpp::Any visitExprAdd(ifccParser::ExprAddContext *ctx) override;
        virtual antlrcpp::Any visitExprSub(ifccParser::ExprSubContext *ctx) override;
        virtual antlrcpp::Any visitExprMult(ifccParser::ExprMultContext *ctx) override;
        virtual antlrcpp::Any visitExprDiv(ifccParser::ExprDivContext *ctx) override;
        virtual antlrcpp::Any visitExprMod(ifccParser::ExprModContext *ctx) override;
        virtual antlrcpp::Any visitExprLt(ifccParser::ExprLtContext *ctx) override;
        virtual antlrcpp::Any visitExprGt(ifccParser::ExprGtContext *ctx) override;
        virtual antlrcpp::Any visitExprLe(ifccParser::ExprLeContext *ctx) override;
        virtual antlrcpp::Any visitExprGe(ifccParser::ExprGeContext *ctx) override;
        virtual antlrcpp::Any visitExprEq(ifccParser::ExprEqContext *ctx) override;
        virtual antlrcpp::Any visitExprNeq(ifccParser::ExprNeqContext *ctx) override;
        virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;

	private:
		std::map<std::string, int> &symbolTable;
		int nextOffset = 0;
		int allocTemp() { nextOffset -= 4; return nextOffset; }
};


