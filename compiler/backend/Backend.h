#pragma once

#include <string>
#include <vector>
#include <iostream>

#include "../type.h"

class CFG;

enum class Operation {
    ldconst,
    copy,
    neg,
    not_,
    add,
    sub,
    mul,
    div,
    mod,
    band,
    bor,
    bxor,
    land,
    lor,
    cmp_eq,
    cmp_ne,
    cmp_lt,
    cmp_le,
    cmp_gt,
    cmp_ge,
    ret,
    /**
     * call : {funcName, result_var, arg1, arg2, ...}
     * result_var is "" for void calls.
     */
    call,
    /**
     * param : {dest_var, "#i"}
     * Copie le i-ème registre ABI (0=%edi … 5=%r9d) dans dest_var.
     * Émis uniquement dans le prologue de chaque fonction.
     */
    param,
    /**
     * addr_of : {dest, src}
     * Charge l'adresse pile de src dans dest.
     * dest est de type pointeur (8 octets).
     */
    addr_of,
    /**
     * deref_read : {dest, ptr}
     * Lit la valeur pointée par ptr et la stocke dans dest.
     * Le type t indique le type pointé (INT, CHAR).
     */
    deref_read,
    /**
     * deref_write : {ptr, val}
     * Écrit val à l'adresse pointée par ptr.
     * Le type t indique le type pointé (INT, CHAR).
     */
    deref_write,
    /**
     * array_read : {dest, array, index}
     * Lit l'élément array[index] et le stocke dans dest.
     * Le type t indique le type des éléments du tableau.
     */
    array_read,
    /**
     * array_write : {array, index, val}
     * Écrit val dans array[index].
     * Le type t indique le type des éléments du tableau.
     */
    array_write,
    int_to_double,
    double_to_int,
    char_to_double,
    char_to_int,
};


class Backend {
public:
    virtual ~Backend() = default;

    /**
     * Convert a stack-slot index (byte offset from frame base) to the
     * addressing string used in assembly, e.g. "-8(%rbp)" on x86-64.
     */
    virtual std::string var_to_addr(int index, int size) const = 0;

    /**
     * Emit the assembly for one IR instruction.
     *  @param op     the operation kind
     *  @param t      value type
     *  @param params operand names or "#literal" strings
     *  @param cfg    owning CFG (used to resolve variable → address)
     *  @param o      output stream
     */
    virtual void emit_instr(Operation op, Type t,
                            const std::vector<std::string>& params,
                            CFG* cfg, std::ostream& o) = 0;

    /** Emit an unconditional jump to @p label. */
    virtual void emit_unconditional_jump(const std::string& label,
                                         std::ostream& o) = 0;

    /**
     * Emit a conditional branch.
     * Jump to @p false_label when @p test_addr == 0, else jump to
     * @p true_label.
     */
    virtual void emit_conditional_branch(const std::string& test_addr,
                                         const std::string& true_label,
                                         const std::string& false_label,
                                         std::ostream& o) = 0;

    /**
     * Emit the function prologue.
     *  @param funcName   symbol name (e.g. "main")
     *  @param frameSize  total bytes to reserve on the stack
     */
    virtual void emit_prologue(const std::string& funcName,
                               int frameSize,
                               std::ostream& o) = 0;

    /** Emit the function epilogue (frame teardown + return). */
    virtual void emit_epilogue(std::ostream& o) = 0;

    /**
     * Emit a global variable declaration.
     *  @param name   the variable name
     *  @param t      the type
     *  @param value  the initial value (0 if uninitialized or zero-initialized)
     *  @param o      output stream
     */
    virtual void emit_global_decl(const std::string& name, Type t, int value, std::ostream& o) = 0;
};
