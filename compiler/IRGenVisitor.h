#pragma once

#include <stack>
#include <utility>
#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"
#include "IR.h"
#include "CheckVisitor.h"

/**
 * IRGenVisitor  –  AST → IR pass.
 *
 * Each expression visitor returns the name (std::string) of the CFG variable
 * or temporary that holds the result, retrieved via std::any_cast<std::string>.
 *
 * After visit(tree), call getCFG()->gen_asm(std::cout) to emit assembly.
 */
class IRGenVisitor : public ifccBaseVisitor {
public:
    /**
     * @param backend  The code-generation backend to use (e.g. X86_64Backend).
     * @param check    The completed CheckVisitor whose validated, ordered symbol
     *                 table is used to pre-populate the CFG — eliminating the
     *                 duplicate symbol table that would otherwise be rebuilt here.
     */
    IRGenVisitor(Backend* backend, const CheckVisitor& check);
    ~IRGenVisitor();

    /** Tous les CFG générés, un par fonction, dans l'ordre de déclaration. */
    const std::vector<CFG*>& getCFGs() const { return cfgs; }

    /** Émettre les déclarations des variables globales. */
    void gen_asm_globals(std::ostream& o);

    // ── Statements ────────────────────────────────────────────────────────────
    virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
    virtual antlrcpp::Any visitFunc_def(ifccParser::Func_defContext *ctx) override;
    virtual antlrcpp::Any visitFunc_decl(ifccParser::Func_declContext *ctx) override;
    virtual antlrcpp::Any visitBlock(ifccParser::BlockContext *ctx) override;
    virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;
    virtual antlrcpp::Any visitExprAssign(ifccParser::ExprAssignContext *ctx) override;
    virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
    virtual antlrcpp::Any visitDeclarator(ifccParser::DeclaratorContext *ctx) override;
    virtual antlrcpp::Any visitArray_decl(ifccParser::Array_declContext *ctx) override;
    virtual antlrcpp::Any visitArray_assign_stmt(ifccParser::Array_assign_stmtContext *ctx) override;
    virtual antlrcpp::Any visitCondition_stmt(ifccParser::Condition_stmtContext *ctx) override;
    virtual antlrcpp::Any visitWhile_stmt(ifccParser::While_stmtContext *ctx) override;
    virtual antlrcpp::Any visitDo_while_stmt(ifccParser::Do_while_stmtContext *ctx) override;
    virtual antlrcpp::Any visitFor_loop_stmt(ifccParser::For_loop_stmtContext *ctx) override;
    virtual antlrcpp::Any visitSwitch_stmt(ifccParser::Switch_stmtContext *ctx) override;
    virtual antlrcpp::Any visitBreak_stmt(ifccParser::Break_stmtContext *ctx) override;
    virtual antlrcpp::Any visitContinue_stmt(ifccParser::Continue_stmtContext *ctx) override;

    // ── Expressions (each returns std::string: name of result variable) ───────
    virtual antlrcpp::Any visitExprConst(ifccParser::ExprConstContext *ctx) override;
    virtual antlrcpp::Any visitExprChar(ifccParser::ExprCharContext *ctx) override;
    virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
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
    virtual antlrcpp::Any visitExprCall(ifccParser::ExprCallContext *ctx) override;
    virtual antlrcpp::Any visitExprLogicalAnd(ifccParser::ExprLogicalAndContext *ctx) override;
    virtual antlrcpp::Any visitExprLogicalOr(ifccParser::ExprLogicalOrContext *ctx) override;
    virtual antlrcpp::Any visitExprArrayAccess(ifccParser::ExprArrayAccessContext *ctx) override;

    //Syntaxic Suger (++, += ...) operators
    virtual antlrcpp::Any visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx) override;
    virtual antlrcpp::Any visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx) override;
    virtual antlrcpp::Any visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx) override;
    virtual antlrcpp::Any visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx) override;
    virtual antlrcpp::Any visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx) override;
    virtual antlrcpp::Any visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx) override;
    virtual antlrcpp::Any visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx) override;

    //Pointer operations
    virtual antlrcpp::Any visitExprAddressOf(ifccParser::ExprAddressOfContext *ctx) override;
    virtual antlrcpp::Any visitExprDereference(ifccParser::ExprDereferenceContext *ctx) override;
    virtual antlrcpp::Any visitDeref_assign_stmt(ifccParser::Deref_assign_stmtContext *ctx) override;

private:
    Backend* backend;
    const CheckVisitor& check;
    CFG* cfg;
    std::vector<CFG*> cfgs;
    std::vector<std::string> globalOrderedNames;
    std::map<std::string, int> globalInitialValues;
    std::map<std::string, Type> globalTypesMap;  ///< type of each global variable

    // Stacks for nested control flow targets
    std::stack<BasicBlock*> breakTargetStack;
    std::stack<BasicBlock*> continueTargetStack;

    //Map les noms de variables à leurs valeurs constantes (pour propagation de constantes)
    std::map<std::string,int> constValues;

    // Type de base courant pour les déclarations
    Type currentDeclType = Type::INT;

    bool isConstant(const std::string& varName) const;
    int getConstantValue(const std::string& varName) const;
    std::string makeConstant(int value) const;

    /** Evaluate both sub-expressions, return {leftVar, rightVar}. */
    std::pair<std::string,std::string> evalBinary(
        ifccParser::ExprContext* left,
        ifccParser::ExprContext* right);

    std::string insertConversion(const std::string& src, Type from, Type to);
};
