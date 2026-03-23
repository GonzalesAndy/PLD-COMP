#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "type.h"
#include "SymbolTable.h"
#include "generated/ifccBaseVisitor.h"

class CheckVisitor : public ifccBaseVisitor {
public:
        // Signature d'une fonction connue du compilateur
        struct FuncSignature {
            Type              returnType;
            std::vector<Type> paramTypes;
        };

        virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
        virtual antlrcpp::Any visitFunc_def(ifccParser::Func_defContext *ctx) override;
        virtual antlrcpp::Any visitFunc_decl(ifccParser::Func_declContext *ctx) override;
        virtual antlrcpp::Any visitBlock(ifccParser::BlockContext *ctx) override;
        virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
        virtual antlrcpp::Any visitExprAssign(ifccParser::ExprAssignContext *ctx) override;
        virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
        virtual antlrcpp::Any visitExprCall(ifccParser::ExprCallContext *ctx) override;
        virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;
        virtual antlrcpp::Any visitCondition_stmt(ifccParser::Condition_stmtContext *ctx) override;
        virtual antlrcpp::Any visitWhile_stmt(ifccParser::While_stmtContext *ctx) override;
        virtual antlrcpp::Any visitDo_while_stmt(ifccParser::Do_while_stmtContext *ctx) override;
        virtual antlrcpp::Any visitFor_loop_stmt(ifccParser::For_loop_stmtContext *ctx) override;
        virtual antlrcpp::Any visitSwitch_stmt(ifccParser::Switch_stmtContext *ctx) override;
        virtual antlrcpp::Any visitBreak_stmt(ifccParser::Break_stmtContext *ctx) override;
        virtual antlrcpp::Any visitContinue_stmt(ifccParser::Continue_stmtContext *ctx) override;

        virtual antlrcpp::Any visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx) override;
        virtual antlrcpp::Any visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx) override;
        virtual antlrcpp::Any visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx) override;
        virtual antlrcpp::Any visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx) override;
        virtual antlrcpp::Any visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx) override;
        virtual antlrcpp::Any visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx) override;

        virtual antlrcpp::Any visitExprAddressOf(ifccParser::ExprAddressOfContext *ctx) override;
        virtual antlrcpp::Any visitExprDereference(ifccParser::ExprDereferenceContext *ctx) override;
        virtual antlrcpp::Any visitDeref_assign_stmt(ifccParser::Deref_assign_stmtContext *ctx) override;

        virtual antlrcpp::Any visitExprConst(ifccParser::ExprConstContext *ctx) override;
        virtual antlrcpp::Any visitExprChar(ifccParser::ExprCharContext *ctx) override;
        virtual antlrcpp::Any visitExprParen(ifccParser::ExprParenContext *ctx) override;
        virtual antlrcpp::Any visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx) override;
        virtual antlrcpp::Any visitExprNot(ifccParser::ExprNotContext *ctx) override;
        virtual antlrcpp::Any visitExprAddSub(ifccParser::ExprAddSubContext *ctx) override;
        virtual antlrcpp::Any visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx) override;
        virtual antlrcpp::Any visitExprRelational(ifccParser::ExprRelationalContext *ctx) override;
        virtual antlrcpp::Any visitExprEquality(ifccParser::ExprEqualityContext *ctx) override;
        virtual antlrcpp::Any visitExprBitand(ifccParser::ExprBitandContext *ctx) override;
        virtual antlrcpp::Any visitExprBitxor(ifccParser::ExprBitxorContext *ctx) override;
        virtual antlrcpp::Any visitExprBitor(ifccParser::ExprBitorContext *ctx) override;
        virtual antlrcpp::Any visitExprLogicalAnd(ifccParser::ExprLogicalAndContext *ctx) override;
        virtual antlrcpp::Any visitExprLogicalOr(ifccParser::ExprLogicalOrContext *ctx) override;
        
        virtual antlrcpp::Any visitArray_decl(ifccParser::Array_declContext *ctx) override;
        virtual antlrcpp::Any visitArray_assign_stmt(ifccParser::Array_assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitExprArrayAccess(ifccParser::ExprArrayAccessContext *ctx) override;

        bool hasError() const { return error; }

        // Table globale des fonctions déclarées {nom → signature}
        std::map<std::string, FuncSignature> funcTable;

        // Dans CheckVisitor.h (public)
        const SymbolTable& getSymbolTable() const { return symbolTable; }
        Type getExprType(ifccParser::ExprContext* ctx) const { return exprTypes.at(ctx); }
        
private:
        // Symbol table et état courant de la fonction visitée
        SymbolTable                 symbolTable;
        Type                        currentReturnType = Type::VOID;
        bool                        error = false;
        int                         loopDepth = 0; // tracks nesting level of loops
        int                         switchDepth = 0; // tracks nesting level of switch statements

        // Map qui stocke le type de chaque expression (pour IRGenVisitor)
        std::map<ifccParser::ExprContext*, Type> exprTypes;

};
