/**
 * @file IRGenVisitor.h
 * @brief Intermediate representation code generator for the ifcc compiler
 * @details Implements the second compilation pass which generates three-address
 *          intermediate representation instructions and control flow graphs
 *          from the parse tree.
 * @author PLD-COMP Project
 */

#pragma once

#include <stack>
#include <utility>
#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"
#include "IR.h"
#include "CheckVisitor.h"

/**
 * @class IRGenVisitor
 * @brief Visitor class for generating intermediate representation code
 * @details Traverses the parse tree to generate three-address IR instructions,
 *          manage control flow graphs, and prepare for backend assembly generation.
 */
class IRGenVisitor : public ifccBaseVisitor {
public:
    /**
     * @brief Constructor for IR generator
     * @param backend Backend code generator for assembly emission
     * @param check Reference to results from semantic analysis pass
     */
    IRGenVisitor(Backend* backend, const CheckVisitor& check);

    /**
     * @brief Destructor for IR generator
     */
    ~IRGenVisitor();

    /**
     * @brief Get all generated control flow graphs
     * @return Vector of CFG pointers
     */
    const std::vector<CFG*>& getCFGs() const { return cfgs; }

    /**
     * @brief Generate assembly code for global variables
     * @param o Output stream for assembly generation
     */
    void gen_asm_globals(std::ostream& o);

    /**
     * @brief Visit a program node
     * @param ctx Parser context for program
     * @return Generation result
     */
    virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;

    /**
     * @brief Visit a function definition node
     * @param ctx Parser context for function definition
     * @return Generation result
     */
    virtual antlrcpp::Any visitFunc_def(ifccParser::Func_defContext *ctx) override;

    /**
     * @brief Visit a function declaration node
     * @param ctx Parser context for function declaration
     * @return Generation result
     */
    virtual antlrcpp::Any visitFunc_decl(ifccParser::Func_declContext *ctx) override;

    /**
     * @brief Visit a block/compound statement node
     * @param ctx Parser context for block
     * @return Generation result
     */
    virtual antlrcpp::Any visitBlock(ifccParser::BlockContext *ctx) override;

    /**
     * @brief Visit a return statement node
     * @param ctx Parser context for return statement
     * @return Generation result
     */
    virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;

    /**
     * @brief Visit an assignment expression node
     * @param ctx Parser context for assignment
     * @return Generation result
     */
    virtual antlrcpp::Any visitExprAssign(ifccParser::ExprAssignContext *ctx) override;

    /**
     * @brief Visit a declaration node
     * @param ctx Parser context for declaration
     * @return Generation result
     */
    virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;

    virtual antlrcpp::Any visitDecl_for(ifccParser::Decl_forContext *ctx) override;

    /**
     * @brief Visit a declarator node
     * @param ctx Parser context for declarator
     * @return Generation result
     */
    virtual antlrcpp::Any visitDeclarator(ifccParser::DeclaratorContext *ctx) override;

    /**
     * @brief Visit an array declaration node
     * @param ctx Parser context for array declaration
     * @return Generation result
     */
    virtual antlrcpp::Any visitArray_decl(ifccParser::Array_declContext *ctx) override;

    /**
     * @brief Visit an array assignment statement node
     * @param ctx Parser context for array assignment
     * @return Generation result
     */
    virtual antlrcpp::Any visitArray_assign_stmt(ifccParser::Array_assign_stmtContext *ctx) override;

    /**
     * @brief Visit an if condition statement node
     * @param ctx Parser context for condition statement
     * @return Generation result
     */
    virtual antlrcpp::Any visitCondition_stmt(ifccParser::Condition_stmtContext *ctx) override;

    /**
     * @brief Visit a while loop statement node
     * @param ctx Parser context for while statement
     * @return Generation result
     */
    virtual antlrcpp::Any visitWhile_stmt(ifccParser::While_stmtContext *ctx) override;

    /**
     * @brief Visit a do-while loop statement node
     * @param ctx Parser context for do-while statement
     * @return Generation result
     */
    virtual antlrcpp::Any visitDo_while_stmt(ifccParser::Do_while_stmtContext *ctx) override;

    /**
     * @brief Visit a for loop statement node
     * @param ctx Parser context for for loop
     * @return Generation result
     */
    virtual antlrcpp::Any visitFor_loop_stmt(ifccParser::For_loop_stmtContext *ctx) override;

    /**
     * @brief Visit a switch statement node
     * @param ctx Parser context for switch statement
     * @return Generation result
     */
    virtual antlrcpp::Any visitSwitch_stmt(ifccParser::Switch_stmtContext *ctx) override;

    /**
     * @brief Visit a break statement node
     * @param ctx Parser context for break statement
     * @return Generation result
     */
    virtual antlrcpp::Any visitBreak_stmt(ifccParser::Break_stmtContext *ctx) override;

    /**
     * @brief Visit a continue statement node
     * @param ctx Parser context for continue statement
     * @return Generation result
     */
    virtual antlrcpp::Any visitContinue_stmt(ifccParser::Continue_stmtContext *ctx) override;

    /**
     * @brief Visit a constant expression node
     * @param ctx Parser context for constant
     * @return IR name of the resulting value
     */
    virtual antlrcpp::Any visitExprConst(ifccParser::ExprConstContext *ctx) override;

    /**
     * @brief Visit a character constant expression node
     * @param ctx Parser context for character constant
     * @return IR name of the resulting value
     */
    virtual antlrcpp::Any visitExprChar(ifccParser::ExprCharContext *ctx) override;

    /**
     * @brief Visit an identifier expression node
     * @param ctx Parser context for identifier
     * @return IR name of the variable
     */
    virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;

    /**
     * @brief Visit a parenthesized expression node
     * @param ctx Parser context for parenthesized expression
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprParen(ifccParser::ExprParenContext *ctx) override;

    /**
     * @brief Visit a unary minus expression node
     * @param ctx Parser context for negation
     * @return IR name of the negated value
     */
    virtual antlrcpp::Any visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx) override;

    /**
     * @brief Visit a logical NOT expression node
     * @param ctx Parser context for logical not
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprNot(ifccParser::ExprNotContext *ctx) override;

    /**
     * @brief Visit an addition or subtraction expression node
     * @param ctx Parser context for binary operation
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprAddSub(ifccParser::ExprAddSubContext *ctx) override;

    /**
     * @brief Visit a multiplication, division, or modulo expression node
     * @param ctx Parser context for binary operation
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx) override;

    /**
     * @brief Visit a relational comparison expression node
     * @param ctx Parser context for relational operation
     * @return IR name of the comparison result
     */
    virtual antlrcpp::Any visitExprRelational(ifccParser::ExprRelationalContext *ctx) override;

    /**
     * @brief Visit an equality comparison expression node
     * @param ctx Parser context for equality operation
     * @return IR name of the comparison result
     */
    virtual antlrcpp::Any visitExprEquality(ifccParser::ExprEqualityContext *ctx) override;

    /**
     * @brief Visit a bitwise AND expression node
     * @param ctx Parser context for bitwise operation
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprBitand(ifccParser::ExprBitandContext *ctx) override;

    /**
     * @brief Visit a bitwise XOR expression node
     * @param ctx Parser context for bitwise operation
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprBitxor(ifccParser::ExprBitxorContext *ctx) override;

    /**
     * @brief Visit a bitwise OR expression node
     * @param ctx Parser context for bitwise operation
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprBitor(ifccParser::ExprBitorContext *ctx) override;

    /**
     * @brief Visit a function call expression node
     * @param ctx Parser context for function call
     * @return IR name of the return value
     */
    virtual antlrcpp::Any visitExprCall(ifccParser::ExprCallContext *ctx) override;

    virtual antlrcpp::Any visitExprSizeof(ifccParser::ExprSizeofContext *ctx) override;

    /**
     * @brief Visit a logical AND expression node
     * @param ctx Parser context for logical operation
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprLogicalAnd(ifccParser::ExprLogicalAndContext *ctx) override;

    /**
     * @brief Visit a logical OR expression node
     * @param ctx Parser context for logical operation
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprLogicalOr(ifccParser::ExprLogicalOrContext *ctx) override;

    /**
     * @brief Visit an array element access expression node
     * @param ctx Parser context for array access
     * @return IR name of the accessed element
     */
    virtual antlrcpp::Any visitExprArrayAccess(ifccParser::ExprArrayAccessContext *ctx) override;

    /**
     * @brief Visit a compound assignment statement node
     * @param ctx Parser context for compound assignment
     * @return Generation result
     */
    virtual antlrcpp::Any visitCompound_assign_stmt(ifccParser::Compound_assign_stmtContext *ctx) override;

    /**
     * @brief Visit a pre-increment/decrement statement node
     * @param ctx Parser context
     * @return Generation result
     */
    virtual antlrcpp::Any visitPreIncrDecrStmt(ifccParser::PreIncrDecrStmtContext *ctx) override;

    /**
     * @brief Visit a post-increment/decrement statement node
     * @param ctx Parser context
     * @return Generation result
     */
    virtual antlrcpp::Any visitPostIncrDecrStmt(ifccParser::PostIncrDecrStmtContext *ctx) override;

    /**
     * @brief Visit a pre-increment expression node
     * @param ctx Parser context
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprPreIncr(ifccParser::ExprPreIncrContext *ctx) override;

    /**
     * @brief Visit a pre-decrement expression node
     * @param ctx Parser context
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprPreDecr(ifccParser::ExprPreDecrContext *ctx) override;

    /**
     * @brief Visit a post-increment expression node
     * @param ctx Parser context
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprPostIncr(ifccParser::ExprPostIncrContext *ctx) override;

    /**
     * @brief Visit a post-decrement expression node
     * @param ctx Parser context
     * @return IR name of the result
     */
    virtual antlrcpp::Any visitExprPostDecr(ifccParser::ExprPostDecrContext *ctx) override;

    /**
     * @brief Visit an address-of (unary &) expression node
     * @param ctx Parser context for address-of expression
     * @return IR name of the address value
     */
    virtual antlrcpp::Any visitExprAddressOf(ifccParser::ExprAddressOfContext *ctx) override;

    /**
     * @brief Visit a dereference (unary *) expression node
     * @param ctx Parser context for dereference expression
     * @return IR name of the dereferenced value
     */
    virtual antlrcpp::Any visitExprDereference(ifccParser::ExprDereferenceContext *ctx) override;

    /**
     * @brief Visit a pointer dereference assignment statement node
     * @param ctx Parser context
     * @return Generation result
     */
    virtual antlrcpp::Any visitDeref_assign_stmt(ifccParser::Deref_assign_stmtContext *ctx) override;

private:
    Backend* backend;  ///< Backend code generator
    const CheckVisitor& check;  ///< Reference to semantic analysis results
    CFG* cfg;  ///< Current control flow graph
    std::vector<CFG*> cfgs;  ///< All generated control flow graphs

    std::stack<BasicBlock*> breakTargetStack; ///< Stack of target blocks for break statements
    std::stack<BasicBlock*> continueTargetStack; ///< Stack of target blocks for continue statements

    /**
     * @brief Ordered names of global variables
     */
    std::vector<std::string> globalOrderedNames;

    /**
     * @brief Initial values for global variables
     */
    std::map<std::string, int> globalInitialValues;

    /**
     * @brief Types of global variables
     */
    std::map<std::string, Type> globalTypesMap;  

    /**
     * @brief Stack of loop entry and exit blocks for break/continue
     */
    std::stack<std::pair<BasicBlock*, BasicBlock*>> loopStack;

    /**
     * @brief Compile-time constant values
     */
    std::map<std::string,int> constValues;

    /**
     * @brief Current declaration type context
     */
    Type currentDeclType = Type::INT;

    /**
     * @brief Check if a variable is a compile-time constant
     * @param varName Variable name
     * @return true if the variable is a constant
     */
    bool isConstant(const std::string& varName) const;

    /**
     * @brief Get the compile-time constant value of a variable
     * @param varName Variable name
     * @return Constant integer value
     */
    int getConstantValue(const std::string& varName) const;

    /**
     * @brief Create a constant literal
     * @param value Integer value
     * @return IR name for the constant
     */
    std::string makeConstant(int value) const;

    /**
     * @brief Evaluate a binary operation with two operand expressions
     * @param left Left operand expression context
     * @param right Right operand expression context
     * @return Pair of (left IR name, right IR name) for the operation
     */
    std::pair<std::string,std::string> evalBinary(
        ifccParser::ExprContext* left,
        ifccParser::ExprContext* right);

    /**
     * @brief Insert a type conversion instruction if needed
     * @param src Source IR name
     * @param from Source type
     * @param to Destination type
     * @return IR name of the converted value
     */
    std::string insertConversion(const std::string& src, Type from, Type to);
};
