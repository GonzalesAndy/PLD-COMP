#pragma once

#include "../Backend.h"

/**
 * x86-64 (AT&T syntax, System V ABI) backend.
 */
class X86_64Backend : public Backend {
public:
std::string var_to_addr(int index, int size) const override;

    void emit_instr(Operation op, Type t,
                    const std::vector<std::string>& params,
                    CFG* cfg, std::ostream& o) override;

    void emit_unconditional_jump(const std::string& label,
                                 std::ostream& o) override;

    void emit_conditional_branch(const std::string& test_addr,
                                 const std::string& true_label,
                                 const std::string& false_label,
                                 std::ostream& o) override;

    void emit_prologue(const std::string& funcName,
                       int frameSize,
                       std::ostream& o) override;

    void emit_epilogue(std::ostream& o) override;

    void emit_global_decl(const std::string& name, Type t, int value, std::ostream& o) override;

private:
    // Resolve one parameter to its assembly operand
    std::string loc(const std::string& param, CFG* cfg) const;

    // Helper: retourne le suffixe d'instruction (l/q) selon le type
    std::string size_suffix(Type t) const;

    // Helper: retourne le registre approprié (32/64 bits) selon le type
    std::string get_register(const std::string& base_name, Type t) const;
};
