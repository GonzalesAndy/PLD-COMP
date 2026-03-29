/**
 * @file Backend.h
 * @brief Abstract backend interface for code generation
 * @details Defines the operation types for three-address IR and the abstract
 *          backend interface for architecture-specific assembly code generation.
 * @author PLD-COMP Project
 */

#pragma once

#include <string>
#include <vector>
#include <iostream>

#include "../type.h"

class CFG;

/**
 * @enum Operation
 * @brief Enumeration of all intermediate representation instruction types
 */
enum class Operation {
    ldconst,        ///< Load constant value
    copy,           ///< Copy between registers/memory
    neg,            ///< Negation (unary minus)
    not_,           ///< Bitwise NOT
    add,            ///< Binary addition
    sub,            ///< Binary subtraction
    mul,            ///< Binary multiplication
    div,            ///< Binary division
    mod,            ///< Binary modulo
    band,           ///< Bitwise AND
    bor,            ///< Bitwise OR
    bxor,           ///< Bitwise XOR
    land,           ///< Logical AND
    lor,            ///< Logical OR
    cmp_eq,         ///< Equality comparison (==)
    cmp_ne,         ///< Inequality comparison (!=)
    cmp_lt,         ///< Less-than comparison (<)
    cmp_le,         ///< Less-than-or-equal comparison (<=)
    cmp_gt,         ///< Greater-than comparison (>)
    cmp_ge,         ///< Greater-than-or-equal comparison (>=)
    ret,            ///< Return from function
    call,           ///< Function call
    param,          ///< Function parameter assignment
    addr_of,        ///< Address-of operation (unary &)
    deref_read,     ///< Pointer dereference read (unary *)
    deref_write,    ///< Pointer dereference write (*=)
    array_addr,     ///< Address of indexed element (base + index * sizeof(T))
    array_read,     ///< Array element access read
    array_write,    ///< Array element access write
    int_to_double,   ///< Type conversion int to double
    double_to_int,   ///< Type conversion double to int
    char_to_double,  ///< Type conversion char to double
    char_to_int,     ///< Type conversion char to int
};

/**
 * @class Backend
 * @brief Abstract base class for architecture-specific code generation
 * @details Defines the interface for emitting assembly code from IR instructions.
 *          Subclasses implement architecture-specific behavior (e.g., x86-64).
 */
class Backend {
public:
    /**
     * @brief Virtual destructor
     */
    virtual ~Backend() = default;

    /**
     * @brief Convert variable index to assembly address syntax
     * @param index Stack frame index of variable
     * @param size Size of variable in bytes
     * @return Assembly addressing string (e.g., "-8(%rbp)")
     */
    virtual std::string var_to_addr(int index, int size) const = 0;

    /**
     * @brief Emit assembly code for an IR instruction
     * @param op The operation type
     * @param t The data type
     * @param params Vector of operand names
     * @param cfg The current control flow graph context
     * @param o Output stream for assembly
     */
    virtual void emit_instr(Operation op, Type t,
                            const std::vector<std::string>& params,
                            CFG* cfg, std::ostream& o) = 0;

    /**
     * @brief Emit an unconditional jump instruction
     * @param label Target label
     * @param o Output stream for assembly
     */
    virtual void emit_unconditional_jump(const std::string& label,
                                         std::ostream& o) = 0;

    /**
     * @brief Emit a conditional branch instruction
     * @param test_addr Address of the test variable
     * @param true_label Label for true condition
     * @param false_label Label for false condition
     * @param o Output stream for assembly
     */
    virtual void emit_conditional_branch(const std::string& test_addr,
                                         const std::string& true_label,
                                         const std::string& false_label,
                                         std::ostream& o) = 0;

    /**
     * @brief Emit function prologue (setup code at function entry)
     * @param funcName Function name
     * @param frameSize Size of stack frame in bytes
     * @param o Output stream for assembly
     */
    virtual void emit_prologue(const std::string& funcName,
                               int frameSize,
                               std::ostream& o) = 0;

    /**
     * @brief Emit function epilogue (cleanup code at function exit)
     * @param o Output stream for assembly
     */
    virtual void emit_epilogue(std::ostream& o) = 0;

    /**
     * @brief Emit a global variable declaration with optional initialization
     * @param name Variable name
     * @param t Variable type
     * @param value Initial value (for integral types)
     * @param o Output stream for assembly
     */
    virtual void emit_global_decl(const std::string& name, Type t, int value, std::ostream& o) = 0;
};
