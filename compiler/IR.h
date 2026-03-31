/**
 * @file IR.h
 * @brief Intermediate Representation (IR) definitions for the ifcc compiler
 * @details Defines the three-address IR instruction format, basic blocks,
 *          and control flow graphs (CFGs) for function compilation.
 *          Handles symbol management and assembly generation.
 * @author PLD-COMP Project
 */

#ifndef IR_H
#define IR_H

#include <vector>
#include <string>
#include <map>
#include <iostream>

#include "type.h"
#include "SymbolTable.h"
#include "backend/Backend.h"   

class BasicBlock;
class CFG;

/**
 * @class IRInstr
 * @brief Represents a single three-address intermediate representation instruction
 * @details Each instruction consists of an operation, type, and a list of parameters
 *          (operands). Maps directly to backend code generation.
 */
class IRInstr {
public:
    
    using Operation = ::Operation;

    /**
     * @brief Constructor for an intermediate representation instruction
     * @param bb Pointer to the containing BasicBlock
     * @param op The operation type (copy, add, load, store, etc.)
     * @param t The data type of the instruction
     * @param params Vector of operand parameters
     */
    IRInstr(BasicBlock* bb, Operation op, Type t, std::vector<std::string> params);

    /**
     * @brief Generate assembly code for this instruction
     * @param o Output stream for assembly generation
     */
    void gen_asm(std::ostream& o);

private:
    BasicBlock*              bb;  ///< Parent basic block
    Operation                op;  ///< Operation type
    Type                     t;   ///< Data type
    std::vector<std::string> params;  ///< Instruction operands
};

/**
 * @class BasicBlock
 * @brief A sequence of IR instructions with at most two successors
 * @details Represents a straight-line code block with conditional or unconditional jumps.
 *          Forms nodes in the control flow graph.
 */
class BasicBlock {
public:
    /**
     * @brief Constructor for a basic block
     * @param cfg Parent control flow graph
     * @param entry_label Unique label for this block
     */
    BasicBlock(CFG* cfg, std::string entry_label);

    /**
     * @brief Generate assembly code for this block
     * @param o Output stream for assembly generation
     */
    void gen_asm(std::ostream& o);

    /**
     * @brief Add an instruction to this basic block
     * @param op The operation type
     * @param t The data type
     * @param params The instruction operands
     */
    void add_IRInstr(Operation op, Type t, std::vector<std::string> params);

    BasicBlock*           exit_true;   ///< Target for true branch (nullptr for return block)
    BasicBlock*           exit_false;  ///< Target for false branch (nullptr for unconditional)
    std::string           label;       ///< Assembly label for this block
    CFG*                  cfg;         ///< Parent control flow graph
    std::vector<IRInstr*> instrs;      ///< Instructions in this block
    std::string           test_var_name;  ///< Variable used for conditional branch test
};

/**
 * @class CFG
 * @brief Control Flow Graph representing a single function
 * @details Manages symbol table, basic blocks, and code generation for a function.
 *          Handles variable allocation on the stack and register management.
 */
class CFG {
public:
    /**
     * @brief Constructor for a control flow graph
     * @param funcName Function name
     * @param returnType Return type of the function
     * @param funcParams Function parameters with their types
     * @param backend Backend code generator
     * @param globalNames List of global variable names
     */
    CFG(const std::string& funcName, Type returnType, const std::vector<std::pair<std::string,Type>>& funcParams, Backend* backend, const std::vector<std::string>& globalNames);

    std::vector<std::string> globalNames;  ///< Names of global variables
    std::map<std::string, Type> globalTypes;  ///< Type of each global variable

    std::string funcName;  ///< Function name
    Backend*    backend;   ///< Active backend for code generation

    /**
     * @brief Add a basic block to this CFG
     * @param bb The basic block to add
     */
    void add_bb(BasicBlock* bb);

    /**
     * @brief Generate assembly code for this function
     * @param o Output stream for assembly generation
     */
    void gen_asm(std::ostream& o);

    /**
     * @brief Generate function prologue (entry code)
     * @param o Output stream for assembly generation
     */
    void gen_asm_prologue(std::ostream& o);

    /**
     * @brief Generate function epilogue (exit code)
     * @param o Output stream for assembly generation
     */
    void gen_asm_epilogue(std::ostream& o);

    /**
     * @brief Convert an IR name to assembly addressing syntax
     * @param name The IR variable name
     * @return Assembly address string
     */
    std::string IR_reg_to_asm(const std::string& name);

    /**
     * @brief Add a variable to the local symbol table
     * @param sourceName Source-level variable name
     * @param t Variable type
     * @return IR name of the variable
     */
    std::string add_to_symbol_table(const std::string& sourceName, Type t);

    /**
     * @brief Add an array to the local symbol table
     * @param sourceName Source-level array name
     * @param elemType Type of array elements
     * @param arraySize Number of elements
     * @return IR name of the array
     */
    std::string add_array_to_symbol_table(const std::string& sourceName, Type elemType, int arraySize);

    /**
     * @brief Create a new temporary variable
     * @param t Type of the temporary
     * @return IR name of the temporary
     */
    std::string create_new_tempvar(Type t);

    /**
     * @brief Get the variable index in the symbol table
     * @param name IR name of the variable
     * @return Stack offset index
     */
    int         get_var_index(const std::string& name);

    /**
     * @brief Get the type of a variable
     * @param name IR name of the variable
     * @return Type of the variable
     */
    Type        get_var_type(const std::string& name);

    /**
     * @brief Get the IR name of a variable given its source name
     * @param sourceName Name from the source code
     * @return IR name (with version suffix)
     */
    std::string get_var_ir_name(const std::string& sourceName);

    /**
     * @brief Check whether a source-level symbol is a local array
     * @param sourceName Source-level symbol name
     * @return true if symbol exists in local scopes and is declared as an array
     */
    bool is_source_array(const std::string& sourceName) const;

    /**
     * @brief Get source-level array size if symbol is an array
     * @param sourceName Source-level symbol name
     * @return Array length, or -1 if symbol is not an array or not found
     */
    int source_array_size(const std::string& sourceName) const;

    /**
     * @brief Enter a new scope
     */
    void enterScope() { symbolTable.enterScope(); }

    /**
     * @brief Leave the current scope
     */
    void leaveScope() { symbolTable.leaveScope(); }

    /**
     * @brief Generate a new unique basic block name
     * @return New block name
     */
    std::string new_BB_name();

    /**
     * @brief Get the current active basic block
     */
    BasicBlock* current_bb;

    /**
     * @brief Get the return type of this function
     * @return Return type
     */
    Type get_return_type() const { return returnType; }

protected:
    Type returnType;
    std::vector<std::pair<std::string, Type>> funcParams;
    SymbolTable symbolTable;
    std::map<std::string, Type> SymbolType;
    std::map<std::string, int>  SymbolIndex;
    std::map<std::string, int>  ArraySize;  
    std::vector<std::string> globals; 
    int nextFreeSymbolIndex;
    int nextBBnumber;
    int nextTempIndex;
    int nextVarId;

    std::vector<BasicBlock*> bbs;
};

#endif 
