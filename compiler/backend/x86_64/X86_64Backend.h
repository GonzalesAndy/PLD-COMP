/**
 * @file X86_64Backend.h
 * @brief x86-64 architecture-specific code generation backend
 * @details Implements the Backend interface for generating x86-64 assembly code
 *          from intermediate representation instructions using AT&T syntax.
 * @author PLD-COMP Project
 */

#pragma once

#include "../Backend.h"

/**
 * @class X86_64Backend
 * @brief Backend for x86-64 architecture code generation
 * @details Emits AT&T syntax x86-64 assembly code for the ifcc compiler,
 *          handling register allocation, calling conventions, and stack management.
 */
class X86_64Backend : public Backend {
public:
    /**
     * @brief Convert variable stack index to x86-64 address syntax
     * @param index Stack frame offset
     * @param size Variable size in bytes
     * @return Address string in format "-offset(%rbp)"
     */
    std::string var_to_addr(int index, int size) const override;

    /**
     * @brief Emit x86-64 assembly for an IR instruction
     * @param op The operation type
     * @param t The data type
     * @param params Vector of operand names or addresses
     * @param cfg The current control flow graph context
     * @param o Output stream for assembly
     */
    void emit_instr(Operation op, Type t,
                    const std::vector<std::string>& params,
                    CFG* cfg, std::ostream& o) override;

    /**
     * @brief Emit an unconditional jump instruction
     * @param label Target label
     * @param o Output stream for assembly
     */
    void emit_unconditional_jump(const std::string& label,
                                 std::ostream& o) override;

    /**
     * @brief Emit a conditional branch instruction
     * @param test_addr Address of the test variable
     * @param true_label Label for true/non-zero condition
     * @param false_label Label for false/zero condition
     * @param o Output stream for assembly
     */
    void emit_conditional_branch(const std::string& test_addr,
                                 const std::string& true_label,
                                 const std::string& false_label,
                                 std::ostream& o) override;

    /**
     * @brief Emit function prologue
     * @param funcName Function name
     * @param frameSize Stack frame size in bytes
     * @param o Output stream for assembly
     * @details Allocates stack frame and sets up base pointer
     */
    void emit_prologue(const std::string& funcName,
                       int frameSize,
                       std::ostream& o) override;

    /**
     * @brief Emit function epilogue
     * @param o Output stream for assembly
     * @details Restores base pointer and returns to caller
     */
    void emit_epilogue(std::ostream& o) override;

    /**
     * @brief Emit a global variable declaration
     * @param name Variable name
     * @param t Variable type
     * @param value Initial integer value
     * @param o Output stream for assembly
     */
    void emit_global_decl(const std::string& name, Type t, int value, std::ostream& o) override;

private:
    /**
     * @brief Convert an IR operand name to an assembly location
     * @param param Operand name (variable, temporary, or constant)
     * @param cfg Control flow graph for looking up variable addresses
     * @return Assembly operand (register, memory address, or literal)
     */
    std::string loc(const std::string& param, CFG* cfg) const;

    /**
     * @brief Get the assembly instruction suffix for a type
     * @param t Data type
     * @return Suffix: "b" for byte, "l" for long (32-bit), "q" for quad (64-bit)
     */
    std::string size_suffix(Type t) const;

    /**
     * @brief Get the appropriate x86-64 register name for a type
     * @param base_name Base register name (e.g., "rax")
     * @param t Data type
     * @return Sized register name (e.g., "al" for char, "eax" for int)
     */
    std::string get_register(const std::string& base_name, Type t) const;
};
