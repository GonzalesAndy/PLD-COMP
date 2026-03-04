#pragma once

#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"
#include <map>
#include <string>

class CodeGenJVM : public ifccBaseVisitor {
public:
    CodeGenJVM(std::map<std::string, int> &symbolTable) : symbolTable(symbolTable) {
        // slot 0 = args de main, slot 1+ = variables locales
        int slot = 1;
        for (auto &[name, offset] : symbolTable) {
            jvmSlot[name] = slot++;
        }
        maxLocals = slot;
    }

    virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
    virtual antlrcpp::Any visitDecl_stmt(ifccParser::Decl_stmtContext *ctx) override;
    virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
    virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;
    virtual antlrcpp::Any visitExprConst(ifccParser::ExprConstContext *ctx) override;
    virtual antlrcpp::Any visitExprVar(ifccParser::ExprVarContext *ctx) override;
    virtual antlrcpp::Any visitExprParen(ifccParser::ExprParenContext *ctx) override;

private:
    std::map<std::string, int> &symbolTable;
    std::map<std::string, int> jvmSlot;  // nom -> numéro de slot JVM
    int maxLocals = 1;

    void pushInt(int value);  // helper : choisit iconst/bipush/sipush/ldc
};
