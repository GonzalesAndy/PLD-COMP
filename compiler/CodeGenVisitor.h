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
        virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
        virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
        virtual antlrcpp::Any visitExprConst(ifccParser::ExprConstContext *ctx) override;
        virtual antlrcpp::Any visitExprChar(ifccParser::ExprCharContext *ctx) override;
        virtual antlrcpp::Any visitExprParen(ifccParser::ExprParenContext *ctx) override;
        virtual antlrcpp::Any visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx) override;
        virtual antlrcpp::Any visitExprNot(ifccParser::ExprNotContext *ctx) override;
        virtual antlrcpp::Any visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx) override;
        virtual antlrcpp::Any visitExprAddSub(ifccParser::ExprAddSubContext *ctx) override;
        virtual antlrcpp::Any visitExprRelational(ifccParser::ExprRelationalContext *ctx) override;
        virtual antlrcpp::Any visitExprEquality(ifccParser::ExprEqualityContext *ctx) override;
        virtual antlrcpp::Any visitExprBitand(ifccParser::ExprBitandContext *ctx) override;
        virtual antlrcpp::Any visitExprBitxor(ifccParser::ExprBitxorContext *ctx) override;
        virtual antlrcpp::Any visitExprBitor(ifccParser::ExprBitorContext *ctx) override;
        virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;

	private:
		std::map<std::string, int> &symbolTable;
		int nextOffset = 0;
		int allocTemp() { nextOffset -= 4; return nextOffset; }
};


