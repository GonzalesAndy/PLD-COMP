#ifndef IR_H
#define IR_H

#include <vector>
#include <string>
#include <map>
#include <iostream>

#include "type.h"
#include "SymbolTable.h"
#include "backend/Backend.h"   // defines Operation enum and Backend interface


class BasicBlock;
class CFG;


// ─────────────────────────────────────────────────────────────────────────────
//  IRInstr  –  one 3-address instruction
// ─────────────────────────────────────────────────────────────────────────────
class IRInstr {
public:
    /**
     * Type alias so callers can still write IRInstr::Operation as a type.
     * Values must be spelled  Operation::copy, Operation::add, etc.
     *
     * Params convention:
     *   ldconst : {dest, "#const"}
     *   copy    : {dest, src}
     *   neg     : {dest, src}
     *   not_    : {dest, src}
     *   add/sub/mul/div/mod/band/bor/bxor : {dest, left, right}
     *   cmp_*   : {dest, left, right}
     *   ret     : {src}
     *   param   : {dest_var, "#i"}  – copie registre ABI i → dest_var (prologue)
     */
    using Operation = ::Operation;

    IRInstr(BasicBlock* bb, Operation op, Type t, std::vector<std::string> params);

    /** Delegates entirely to cfg->backend->emit_instr(). */
    void gen_asm(std::ostream& o);

private:
    BasicBlock*              bb;
    Operation                op;
    Type                     t;
    std::vector<std::string> params;
};


// ─────────────────────────────────────────────────────────────────────────────
//  BasicBlock
// ─────────────────────────────────────────────────────────────────────────────
/**
 * A straight-line sequence of IRInstrs with at most two successors.
 *
 * Jump generation at the end of gen_asm():
 *   exit_true == nullptr                        → emit epilogue (return)
 *   exit_true != nullptr, exit_false == nullptr → unconditional jump
 *   both non-null                               → conditional branch
 */
class BasicBlock {
public:
    BasicBlock(CFG* cfg, std::string entry_label);

    void gen_asm(std::ostream& o);
    void add_IRInstr(Operation op, Type t, std::vector<std::string> params);

    BasicBlock*           exit_true;
    BasicBlock*           exit_false;
    std::string           label;
    CFG*                  cfg;
    std::vector<IRInstr*> instrs;
    std::string           test_var_name;
};


// ─────────────────────────────────────────────────────────────────────────────
//  CFG  –  control-flow graph + symbol table for one function
// ─────────────────────────────────────────────────────────────────────────────
class CFG {
public:
    CFG(const std::string& funcName, Type returnType, const std::vector<std::pair<std::string,Type>>& funcParams, Backend* backend, const std::vector<std::string>& globalNames);

    std::vector<std::string> globalNames;
    std::map<std::string, Type> globalTypes;  ///< type of each global variable

    std::string funcName;
    Backend*    backend;   ///< active backend – swap to retarget

    void add_bb(BasicBlock* bb);

    // ── Assembly generation ──────────────────────────────────────────────────
    void gen_asm(std::ostream& o);
    void gen_asm_prologue(std::ostream& o);
    void gen_asm_epilogue(std::ostream& o);

    /** Variable / temp name → assembly address string via backend. */
    std::string IR_reg_to_asm(const std::string& name);

    // ── Symbol table ─────────────────────────────────────────────────────────
    std::string add_to_symbol_table(const std::string& name, Type t);
    std::string add_array_to_symbol_table(const std::string& name, Type elemType, int arraySize);
    std::string create_new_tempvar(Type t);
    int         get_var_index(const std::string& name); // called with IR name
    Type        get_var_type(const std::string& name); // called with IR name
    std::string get_var_ir_name(const std::string& sourceName);

    void enterScope() { symbolTable.enterScope(); }
    void leaveScope() { symbolTable.leaveScope(); }

    // ── Basic-block management ───────────────────────────────────────────────
    std::string new_BB_name();
    BasicBlock* current_bb;

    Type get_return_type() const { return returnType; }

protected:
    Type returnType;
    std::vector<std::pair<std::string, Type>> funcParams;
    SymbolTable symbolTable;
    std::map<std::string, Type> SymbolType;
    std::map<std::string, int>  SymbolIndex;
    std::map<std::string, int>  ArraySize;  ///< Track array sizes by IR name
    std::vector<std::string> globals; // List of global variable names
    int nextFreeSymbolIndex;
    int nextBBnumber;
    int nextTempIndex;
    int nextVarId;

    std::vector<BasicBlock*> bbs;
};


#endif // IR_H
