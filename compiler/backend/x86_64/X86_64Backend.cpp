#include "X86_64Backend.h"
#include "../../IR.h"   // for CFG::IR_reg_to_asm
#include <cstring>


// Helpers
std::string X86_64Backend::var_to_addr(int index) const
{
    return "-" + std::to_string(index) + "(%rbp)";
}

std::string X86_64Backend::loc(const std::string& param, CFG* cfg) const
{
    if (!param.empty() && param[0] == '#')
        return "$" + param.substr(1);   // immediate: #42 → $42
    return cfg->IR_reg_to_asm(param);   // variable / temp -> stack address
}

void X86_64Backend::emit_instr(Operation op, Type t,
                               const std::vector<std::string>& params,
                               CFG* cfg, std::ostream& o)
{
    auto L = [&](int i) { return loc(params[i], cfg); };

    switch (op) {

        case Operation::ldconst:
            if (t == Type::DOUBLE) {
                double dval = std::stod(params[1].substr(1));
                uint64_t ival;
                std::memcpy(&ival, &dval, sizeof(ival)); // Copie bit-à-bit du double dans un int
                o << "    movabsq $" << ival << ", %rax\n"; 
                o << "    movq %rax, %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {
            o << "    movl $" << params[1].substr(1) << ", " << L(0) << "\n";
            }
            break;

        case Operation::copy:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    movsd %xmm0, "  << L(0) << "\n";
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl %eax, "  << L(0) << "\n";
            }
            break;

        case Operation::neg:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                // Masque pour inverser le bit de signe (0x8000000000000000)
                o << "    movabsq $9223372036854775808, %rax\n";
                o << "    movq %rax, %xmm1\n";
                // XOR bit à bit flottant pour inversion
                o << "    xorpd %xmm1, %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    negl %eax\n";
                o << "    movl %eax, "  << L(0) << "\n";
            }
            break;

        case Operation::not_:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    cmpl $0, %eax\n";
            o << "    sete %al\n";
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::add:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    movsd " << L(2) << ", %xmm1\n";
                o << "    addsd %xmm1, %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    addl %ecx, %eax\n";
                o << "    movl %eax, " << L(0) << "\n";
            }
            break;

        case Operation::sub:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    movsd " << L(2) << ", %xmm1\n";
                o << "    subsd %xmm1, %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    subl %ecx, %eax\n";
                o << "    movl %eax, "  << L(0) << "\n";
            }
            break;

        case Operation::mul:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    movsd " << L(2) << ", %xmm1\n";
                o << "    mulsd %xmm1, %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {    
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    imull %ecx, %eax\n";
                o << "    movl %eax, "  << L(0) << "\n";
            }
            break;

        case Operation::div:
            if(t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    movsd " << L(2) << ", %xmm1\n";
                o << "    divsd %xmm1, %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    cltd\n";
                o << "    idivl %ecx\n";         // quotient %eax
                o << "    movl %eax, "  << L(0) << "\n";
            }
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
            if(t == Type::DOUBLE){
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    ucomisd " << L(2) << ", %xmm0\n";
                o << "    sete %al\n"; 
                o << "    setnp %dl\n"; 
                o << "    andb %dl, %al\n";
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    cmpl %ecx, %eax\n";
                o << "    sete %al\n";
            }
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_ne:
             if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    ucomisd " << L(2) << ", %xmm0\n";
                o << "    setne %al\n"; 
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    cmpl %ecx, %eax\n";
                o << "    setne %al\n";
            }
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_lt:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    ucomisd " << L(2) << ", %xmm0\n";
                o << "    setb %al\n"; 
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    cmpl %ecx, %eax\n";
                o << "    setl %al\n";
            }
            
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_le:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    ucomisd " << L(2) << ", %xmm0\n";
                o << "    setbe %al\n"; 
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    cmpl %ecx, %eax\n";
                o << "    setle %al\n";
            }
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_gt:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    ucomisd " << L(2) << ", %xmm0\n";
                o << "    seta %al\n"; 
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    cmpl %ecx, %eax\n";
                o << "    setg %al\n";
            }
            o << "    movzbl %al, %eax\n";
            o << "    movl %eax, "  << L(0) << "\n";
            break;

        case Operation::cmp_ge:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    ucomisd " << L(2) << ", %xmm0\n";
                o << "    setae %al\n"; 
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl " << L(2) << ", %ecx\n";
                o << "    cmpl %ecx, %eax\n";
                o << "    setge %al\n";
            }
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
            // Load return value into %eax; epilogue is emitted by BasicBlock.
            if (t == Type::DOUBLE){
                o << "    movsd " << L(0) << ", %xmm0\n";
            } else {
                o << "    movl " << L(0) << ", %eax\n";
            }
            
            break;

        case Operation::call: {
            // params : {funcName, dest_var, arg0, arg1, ...}
            // dest_var == "" pour les appels void
            static const char* int_regs[] = {
                "%edi", "%esi", "%edx", "%ecx", "%r8d", "%r9d"
            };
            static const char* flt_regs[] = {
                "%xmm0", "%xmm1", "%xmm2", "%xmm3", "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            };

            const std::string& callee = params[0];
            const std::string& dest   = params[1];

            int ni = 0, nf = 0;
            
            // Charger les arguments dans les registres ABI
            for (int i = 2; i < (int)params.size(); ++i) {
                if (cfg->get_var_type(params[i]) == Type::DOUBLE) {
                    o << "    movsd " << loc(params[i], cfg) << ", " << flt_regs[nf++] << "\n";
                } else {
                    o << "    movl " << loc(params[i], cfg) << ", " << int_regs[ni++] << "\n";
                }
            }
            o << "    movl $" << nf << ", %eax\n"; 
            o << "    call " << callee << "\n";
            // Récupérer le résultat depuis %eax si non void
            if (!dest.empty()) {
                if (t == Type::DOUBLE) { 
                    o << "    movsd %xmm0, " << cfg->IR_reg_to_asm(dest) << "\n";
                } else {
                    o << "    movl %eax, " << cfg->IR_reg_to_asm(dest) << "\n";
                }
            }
            break;
        }

        case Operation::param: {
            // Copie le i-ème registre ABI (32 bits) dans le slot pile dest.
            static const char* int_abi[] = {
                "%edi", "%esi", "%edx", "%ecx", "%r8d", "%r9d"
            };
            static const char* flt_abi[] = {
                "%xmm0", "%xmm1", "%xmm2", "%xmm3", "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            };

            int i = std::stoi(params[1].substr(1));   // "#i" → i
            if (t == Type::DOUBLE) {
                o << "    movsd " << flt_abi[i] << ", " << L(0) << "\n";
            } else {
                o << "    movl " << int_abi[i] << ", " << L(0) << "\n";
            }
            break;
        }

        case Operation::int_to_double:
        o << "    movl " << L(1) << ", %eax\n";
        o << "    cvtsi2sd %eax, %xmm0\n";
        o << "    movsd %xmm0, " << L(0) << "\n";
        break;

        case Operation::double_to_int:
            o << "    movsd " << L(1) << ", %xmm0\n";
            o << "    cvttsd2si %xmm0, %eax\n";
            o << "    movl %eax, " << L(0) << "\n";
            break;

        case Operation::char_to_double:
            // extension char → int puis int → double
            o << "    movsbl " << L(1) << ", %eax\n";
            o << "    cvtsi2sd %eax, %xmm0\n";
            o << "    movsd %xmm0, " << L(0) << "\n";
            break;

        case Operation::char_to_int:
            o << "    movsbl " << L(1) << ", %eax\n";
            o << "    movl %eax, " << L(0) << "\n";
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
