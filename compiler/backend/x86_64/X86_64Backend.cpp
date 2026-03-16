#include "X86_64Backend.h"
#include "../../IR.h"   // for CFG::IR_reg_to_asm
#include <unordered_map>


// Helpers
std::string X86_64Backend::var_to_addr(int index, int size) const
{
    return "-" + std::to_string(index + size) + "(%rbp)";
}

std::string X86_64Backend::loc(const std::string& param, CFG* cfg) const
{
    if (!param.empty() && param[0] == '#')
        return "$" + param.substr(1);   // immediate: #42 → $42
    return cfg->IR_reg_to_asm(param);   // variable / temp -> stack address
}

std::string X86_64Backend::size_suffix(Type t) const
{
    return isPointer(t) ? "q" : "l";
}

std::string X86_64Backend::get_register(const std::string& base_name, Type t) const
{
    // Mapping des registres 32→64 bits
    static const std::unordered_map<std::string, std::string> reg_map = {
        {"eax", "rax"}, {"ebx", "rbx"}, {"ecx", "rcx"}, {"edx", "rdx"},
        {"esi", "rsi"}, {"edi", "rdi"}, {"ebp", "rbp"}, {"esp", "rsp"},
        {"r8d", "r8"},  {"r9d", "r9"},  {"r10d", "r10"}, {"r11d", "r11"},
        {"r12d", "r12"}, {"r13d", "r13"}, {"r14d", "r14"}, {"r15d", "r15"}
    };

    if (isPointer(t)) {
        auto it = reg_map.find(base_name);
        return it != reg_map.end() ? "%" + it->second : "%" + base_name;
    }
    return "%" + base_name;
}

void X86_64Backend::emit_instr(Operation op, Type t,
                               const std::vector<std::string>& params,
                               CFG* cfg, std::ostream& o) {
    auto L = [&](int i) { return loc(params[i], cfg); };

    switch (op) {

        case Operation::ldconst:
            o << "    movl $" << params[1].substr(1) << ", " << L(0) << "\n";
            break;

        case Operation::copy: {
    		Type dest_type = cfg->get_var_type(params[0]);
    		if (isPointer(dest_type)) {
        		o << "    movq " << L(1) << ", %rax\n";
        		o << "    movq %rax, " << cfg->IR_reg_to_asm(params[0]) << "\n";
    		} else {
        		o << "    movl " << L(1) << ", %eax\n";
        		o << "    movl %eax, " << cfg->IR_reg_to_asm(params[0]) << "\n";
    		}
    		break;
		}

        case Operation::neg:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    negl %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::not_:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    cmpl $0, %eax\n";
            o << "    sete %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::add:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    addl %ecx, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::sub:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    subl %ecx, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::mul:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    imull %ecx, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::div:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cltd\n";
            o << "    idivl %ecx\n";         // quotient %eax
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::mod:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cltd\n";
            o << "    idivl %ecx\n";         // remainder %edx
            o << "    movl %edx, "  << L(0) << "\n";
            break;

        case Operation::band:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    andl %ecx, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::bor:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    orl %ecx, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::bxor:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    xorl %ecx, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_eq:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cmpl %ecx, %eax\n";
            o << "    sete %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_ne:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cmpl %ecx, %eax\n";
            o << "    setne %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_lt:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cmpl %ecx, %eax\n";
            o << "    setl %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_le:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cmpl %ecx, %eax\n";
            o << "    setle %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_gt:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cmpl %ecx, %eax\n";
            o << "    setg %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_ge:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cmpl %ecx, %eax\n";
            o << "    setge %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::land: {
            static int land_counter = 0;
            int id = land_counter++;
            std::string lbl_false = ".Lland_false" + std::to_string(id);
            std::string lbl_end   = ".Lland_end"   + std::to_string(id);
            o << "    cmpl $0, " << L(1) << "\n";
            o << "    je "       << lbl_false << "\n";
            o << "    cmpl $0, " << L(2) << "\n";
            o << "    je "       << lbl_false << "\n";
            o << "    movl $1, %eax\n";
            o << "    jmp "      << lbl_end << "\n";
            o << lbl_false << ":\n";
            o << "    movl $0, %eax\n";
            o << lbl_end << ":\n";
            o << "    movl %eax, " << L(0) << "\n";
            break;
        }
        case Operation::lor: {
            static int lor_counter = 0;
            int id = lor_counter++;
            std::string lbl_true  = ".Llor_true"  + std::to_string(id);
            std::string lbl_false = ".Llor_false" + std::to_string(id);
            std::string lbl_end   = ".Llor_end"   + std::to_string(id);
            o << "    cmpl $0, " << L(1) << "\n";
            o << "    jne "      << lbl_true << "\n";
            o << "    cmpl $0, " << L(2) << "\n";
            o << "    je "       << lbl_false << "\n";
            o << lbl_true << ":\n";
            o << "    movl $1, %eax\n";
            o << "    jmp "      << lbl_end << "\n";
            o << lbl_false << ":\n";
            o << "    movl $0, %eax\n";
            o << lbl_end << ":\n";
            o << "    movl %eax, " << L(0) << "\n";
            break;
        }




        case Operation::ret:
    		o << "    movl " << L(0) << ", %eax\n";
    		break;

        case Operation::call: {
            static const char* arg_regs[] = {
                "edi", "esi", "edx", "ecx", "r8d", "r9d"
            };
            const std::string& callee = params[0];
            const std::string& dest   = params[1];

            // Charger les arguments dans les registres ABI
            for (int i = 2; i < (int)params.size(); ++i) {
                bool isConst = !params[i].empty() && params[i][0] == '#';
                if (isConst) {
                    // Constante → toujours movl vers registre 32 bits
                    o << "    movl " << loc(params[i], cfg) << ", %" << arg_regs[i - 2] << "\n";
                } else {
                    // Variable → adapter selon le type (int=32 bits, ptr=64 bits)
                    Type arg_type = cfg->get_var_type(params[i]);
                    std::string suffix = size_suffix(arg_type);
                    std::string reg = get_register(arg_regs[i - 2], arg_type);
                    o << "    mov" << suffix << " " << loc(params[i], cfg) << ", " << reg << "\n";
                }
            }

    o << "    call " << callee << "\n";

    // Récupérer le résultat depuis %eax/%rax si non void
    if (!dest.empty()) {
        Type dest_type = cfg->get_var_type(dest);
        std::string suffix = size_suffix(dest_type);
        std::string reg = get_register("eax", dest_type);
        o << "    mov" << suffix << " " << reg << ", " << cfg->IR_reg_to_asm(dest) << "\n";
    }
    break;
}

        case Operation::param: {
            // Copie le i-ème registre ABI dans le slot pile dest.
            static const char* abi_regs[] = {
                "edi", "esi", "edx", "ecx", "r8d", "r9d"
            };
            int i = std::stoi(params[1].substr(1));   // "#i" → i
            Type param_type = cfg->get_var_type(params[0]);
            std::string suffix = size_suffix(param_type);
            std::string reg = get_register(abi_regs[i], param_type);
            o << "    mov" << suffix << " " << reg << ", " << L(0) << "\n";
            break;
        }

        case Operation::addr_of:
            o << "    leaq " << cfg->IR_reg_to_asm(params[1]) << ", %rax\n";
            o << "    movq %rax, " << cfg->IR_reg_to_asm(params[0]) << "\n";
            break;

        case Operation::deref_read:
            o << "    movq " << cfg->IR_reg_to_asm(params[1]) << ", %rax\n";  // charge le pointeur (64 bits)
            if (cfg->get_var_type(params[1]) == Type::CHAR_PTR) {
                o << "    movsbl (%rax), %eax\n";                              // déréférence char → int
            } else {
                o << "    movl (%rax), %eax\n";                                // déréférence int
            }
            o << "    movl %eax, " << cfg->IR_reg_to_asm(params[0]) << "\n";
            break;

        case Operation::deref_write:
            o << "    movq " << cfg->IR_reg_to_asm(params[0]) << ", %rax\n";  // charge le pointeur (64 bits)
            if (cfg->get_var_type(params[1]) == Type::CHAR) {
                o << "    movl " << cfg->IR_reg_to_asm(params[1]) << ", %ecx\n";  // charge la valeur (char dans cx/cl)
                o << "    movb %cl, (%rax)\n";                                     // écrit 1 octet via le pointeur
            } else if (isPointer(cfg->get_var_type(params[1]))) {
                o << "    movq " << cfg->IR_reg_to_asm(params[1]) << ", %rcx\n";  // charge la valeur (ptr 64 bits)
                o << "    movq %rcx, (%rax)\n";                                    // écrit 8 octets via le pointeur
            } else {
                o << "    movl " << cfg->IR_reg_to_asm(params[1]) << ", %ecx\n";  // charge la valeur (int 32 bits)
                o << "    movl %ecx, (%rax)\n";                                    // écrit 4 octets via le pointeur
            }
            break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Control flow
// ─────────────────────────────────────────────────────────────────────────────

void X86_64Backend::emit_unconditional_jump(const std::string& label,
                                            std::ostream& o)
{
    o << "    jmp " << label << "\n";
}

void X86_64Backend::emit_conditional_branch(const std::string& test_addr,
                                            const std::string& true_label,
                                            const std::string& false_label,
                                            std::ostream& o)
{
    // Jump to false branch when condition is zero; fall through to true branch.
    o << "    cmpl $0, " << test_addr  << "\n";
    o << "    je  "      << false_label << "\n";
    o << "    jmp "      << true_label  << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
//  Prologue / epilogue
// ─────────────────────────────────────────────────────────────────────────────

void X86_64Backend::emit_prologue(const std::string& funcName,
                                  int frameSize,
                                  std::ostream& o)
{
#ifdef __APPLE__
    o << "    .globl _" << funcName << "\n";
    o << "_" << funcName << ":\n";
#else
    o << "    .globl " << funcName << "\n";
    o << funcName << ":\n";
#endif
    o << "    pushq %rbp\n";
    o << "    movq %rsp, %rbp\n";
    if (frameSize > 0) {
        int aligned = (frameSize + 15) & ~15;
        o << "    subq $" << aligned << ", %rsp\n";
    }
}

void X86_64Backend::emit_epilogue(std::ostream& o)
{
    o << "    leave\n";
    o << "    ret\n";
}

void X86_64Backend::emit_global_decl(const std::string& name, Type t, int value, std::ostream& o)
{
    if (value == 0) {
        o << "    .comm " << name << ", 4, 4\n";
    } else {
        o << "    .data\n";
#ifdef __APPLE__
        o << "    .globl _" << name << "\n";
        o << "_" << name << ":\n";
#else
        o << "    .globl " << name << "\n";
        o << name << ":\n";
#endif
        o << "    .long " << value << "\n";
        o << "    .text\n";
    }
}
