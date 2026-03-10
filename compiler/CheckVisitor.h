#pragma once

#include <map>
#include <set>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "type.h"
#include "generated/ifccBaseVisitor.h"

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

        bool hasError() const { return error; }
};
        // Table globale des fonctions déclarées {nom → signature}
        std::map<std::string, FuncSignature> funcTable;

    private:
        // Symbol table et état courant de la fonction visitée
        std::map<std::string, bool> symbolTable;
        std::set<std::string>       usedVars;
        Type                        currentReturnType = Type::VOID;
        bool                        error = false;
