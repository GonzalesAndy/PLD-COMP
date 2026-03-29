/**
 * @file X86_64Backend.cpp
 * @brief Implementation of x86-64 code generation
 * @details Implements x86-64 architecture-specific assembly code emission,
 *          instruction selection, register management, and ABI compliance.
 * @author PLD-COMP Project
 */

#include "X86_64Backend.h"
#include "../../IR.h"   
#include <unordered_map>
#include <cstring>
#include <cstdint>

std::string X86_64Backend::var_to_addr(int index, int size) const
{
    return "-" + std::to_string(index) + "(%rbp)";
}

std::string X86_64Backend::loc(const std::string& param, CFG* cfg) const
{
    if (!param.empty() && param[0] == '#')
        return "$" + param.substr(1);   
    return cfg->IR_reg_to_asm(param);   
}

std::string X86_64Backend::size_suffix(Type t) const
{
    return isPointer(t) ? "q" : "l";
}

std::string X86_64Backend::get_register(const std::string& base_name, Type t) const
{
    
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
                               CFG* cfg, std::ostream& o)
{
    auto L = [&](int i) { return loc(params[i], cfg); };

    switch (op) {

        case Operation::ldconst:
            if (t == Type::DOUBLE) {
                double dval = std::stod(params[1].substr(1));
                uint64_t ival;
                std::memcpy(&ival, &dval, sizeof(ival)); 
                o << "    movabsq $" << ival << ", %rax\n"; 
                o << "    movq %rax, %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else if (t == Type::CHAR) {
                o << "    movb $" << params[1].substr(1) << ", " << L(0) << "\n";
            } else {
                o << "    movl $" << params[1].substr(1) << ", " << L(0) << "\n";
            }
            break;

        case Operation::copy: {
            Type dest_type = cfg->get_var_type(params[0]);
            Type src_type = cfg->get_var_type(params[1]);
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    movsd %xmm0, "  << L(0) << "\n";
            } else if (isPointer(dest_type)) {
                if (src_type == Type::INT) {
                    o << "    movslq " << L(1) << ", %rax\n";
                } else {
                    o << "    movq " << L(1) << ", %rax\n";
                }
                o << "    movq %rax, " << cfg->IR_reg_to_asm(params[0]) << "\n";
            } else if (dest_type == Type::CHAR) {
                if (src_type == Type::CHAR) {
                    o << "    movzbl " << L(1) << ", %eax\n";
                } else {
                    o << "    movl " << L(1) << ", %eax\n";
                }
                o << "    movb %al, " << cfg->IR_reg_to_asm(params[0]) << "\n";
            } else {
                o << "    movl " << L(1) << ", %eax\n";
                o << "    movl %eax, " << cfg->IR_reg_to_asm(params[0]) << "\n";
            }
            break;
        }

        case Operation::neg:
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                
                o << "    movabsq $9223372036854775808, %rax\n";
                o << "    movq %rax, %xmm1\n";
                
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
                o << "    idivl %ecx\n";         
                o << "    movl %eax, "  << L(0) << "\n";
            }
            break;

        case Operation::mod:
            o << "    movl " << L(1) << ", %eax\n";
            o << "    movl " << L(2) << ", %ecx\n";
            o << "    cltd\n";
            o << "    idivl %ecx\n";         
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
            if (t == Type::DOUBLE) {
                o << "    movsd " << L(0) << ", %xmm0\n";
            } else if (isPointer(t)) {
                o << "    movq " << L(0) << ", %rax\n";
            } else {
                o << "    movl " << L(0) << ", %eax\n";
            }
            break;

        case Operation::call: {
            static const char* arg_regs[] = {
                "edi", "esi", "edx", "ecx", "r8d", "r9d"
            };
            static const char* flt_regs[] = {
                "%xmm0", "%xmm1", "%xmm2", "%xmm3", "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            };
            const std::string& callee = params[0];
            const std::string& dest   = params[1];

            int ni = 0, nf = 0;

            for (int i = 2; i < (int)params.size(); ++i) {
                bool isConst = !params[i].empty() && params[i][0] == '#';
                Type arg_type = isConst ? Type::INT : cfg->get_var_type(params[i]);
                if (arg_type == Type::DOUBLE) {
                    o << "    movsd " << loc(params[i], cfg) << ", " << flt_regs[nf++] << "\n";
                } else if (isConst) {
                    o << "    movl " << loc(params[i], cfg) << ", %" << arg_regs[ni++] << "\n";
                } else {
                    std::string suffix = size_suffix(arg_type);
                    std::string reg = get_register(arg_regs[ni++], arg_type);
                    o << "    mov" << suffix << " " << loc(params[i], cfg) << ", " << reg << "\n";
                }
            }

            o << "    movl $" << nf << ", %eax\n"; 
            o << "    call " << callee << "\n";

            if (!dest.empty()) {
                Type dest_type = cfg->get_var_type(dest);
                if (dest_type == Type::DOUBLE) {
                    o << "    movsd %xmm0, " << cfg->IR_reg_to_asm(dest) << "\n";
                } else {
                    std::string suffix = size_suffix(dest_type);
                    std::string reg = get_register("eax", dest_type);
                    o << "    mov" << suffix << " " << reg << ", " << cfg->IR_reg_to_asm(dest) << "\n";
                }
            }
            break;
        }

        case Operation::param: {
            static const char* arg_regs[] = {
                "edi", "esi", "edx", "ecx", "r8d", "r9d"
            };
            static const char* flt_regs[] = {
                "%xmm0", "%xmm1", "%xmm2", "%xmm3", "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            };

            int i = std::stoi(params[1].substr(1));   
            if (t == Type::DOUBLE) {
                o << "    movsd " << flt_regs[i] << ", " << L(0) << "\n";
            } else {
                std::string reg = get_register(arg_regs[i], t);
                std::string suffix = size_suffix(t);
                o << "    mov" << suffix << " " << reg << ", " << L(0) << "\n";
            }
            break;
        }

        case Operation::addr_of:
            o << "    leaq " << L(1) << ", %rax\n";
            o << "    movq %rax, " << L(0) << "\n";
            break;

        case Operation::deref_read:
            o << "    movq " << L(1) << ", %rax\n";
            if (t == Type::CHAR) {
                o << "    movzbl (%rax), %ecx\n";
                o << "    movl %ecx, " << L(0) << "\n";
            } else if (t == Type::INT) {
                o << "    movl (%rax), %ecx\n";
                o << "    movl %ecx, " << L(0) << "\n";
            } else if (t == Type::DOUBLE) {
                o << "    movsd (%rax), %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {
                o << "    movq (%rax), %rcx\n";
                o << "    movq %rcx, " << L(0) << "\n";
            }
            break;

        case Operation::deref_write:
            o << "    movq " << L(0) << ", %rax\n";
            if (t == Type::CHAR) {
                o << "    movzbl " << L(1) << ", %ecx\n";
                o << "    movb %cl, (%rax)\n";
            } else if (t == Type::INT) {
                o << "    movl " << L(1) << ", %ecx\n";
                o << "    movl %ecx, (%rax)\n";
            } else if (t == Type::DOUBLE) {
                o << "    movsd " << L(1) << ", %xmm0\n";
                o << "    movsd %xmm0, (%rax)\n";
            } else {
                o << "    movq " << L(1) << ", %rcx\n";
                o << "    movq %rcx, (%rax)\n";
            }
            break;

        case Operation::array_addr: {
            Type elemType = pointedType(t);
            int elemSize = sizeOf(elemType == Type::VOID ? Type::INT_PTR : elemType);
            o << "    movl " << L(2) << ", %ecx\n";
            if (elemSize > 1) {
                o << "    imull $" << elemSize << ", %ecx\n";
            }
            o << "    movslq %ecx, %rcx\n";
            o << "    movq " << L(1) << ", %rax\n";
            o << "    addq %rcx, %rax\n";
            o << "    movq %rax, " << L(0) << "\n";
            break;
        }

        case Operation::array_read: {
            
            int elemSize = sizeOf(t);
            o << "    movl " << L(2) << ", %ecx\n";      
            if (elemSize > 1) {
                o << "    imull $" << elemSize << ", %ecx\n"; 
            }
            o << "    movslq %ecx, %rcx\n";              
            Type baseType = cfg->get_var_type(params[1]);
            if (isPointer(baseType)) {
                o << "    movq " << L(1) << ", %rax\n";
            } else {
                o << "    leaq " << L(1) << ", %rax\n";
            }
            if (t == Type::CHAR) {
                o << "    movzbl (%rax,%rcx,1), %ecx\n";
                o << "    movl %ecx, " << L(0) << "\n";
            } else if (t == Type::INT) {
                o << "    movl (%rax,%rcx,1), %ecx\n";
                o << "    movl %ecx, " << L(0) << "\n";
            } else if (t == Type::DOUBLE) {
                o << "    movsd (%rax,%rcx,1), %xmm0\n";
                o << "    movsd %xmm0, " << L(0) << "\n";
            } else {
                o << "    movq (%rax,%rcx,1), %rcx\n";
                o << "    movq %rcx, " << L(0) << "\n";
            }
            break;
        }

        case Operation::array_write: {
            
            int elemSize = sizeOf(t);
            o << "    movl " << L(1) << ", %ecx\n";      
            if (elemSize > 1) {
                o << "    imull $" << elemSize << ", %ecx\n"; 
            }
            o << "    movslq %ecx, %rcx\n";              
            Type baseType = cfg->get_var_type(params[0]);
            if (isPointer(baseType)) {
                o << "    movq " << L(0) << ", %rax\n";
            } else {
                o << "    leaq " << L(0) << ", %rax\n";
            }
            if (t == Type::CHAR) {
                o << "    movzbl " << L(2) << ", %edx\n";
                o << "    movb %dl, (%rax,%rcx,1)\n";
            } else if (t == Type::INT) {
                o << "    movl " << L(2) << ", %edx\n";
                o << "    movl %edx, (%rax,%rcx,1)\n";
            } else if (t == Type::DOUBLE) {
                o << "    movsd " << L(2) << ", %xmm0\n";
                o << "    movsd %xmm0, (%rax,%rcx,1)\n";
            } else {
                o << "    movq " << L(2) << ", %rdx\n";
                o << "    movq %rdx, (%rax,%rcx,1)\n";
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

void X86_64Backend::emit_unconditional_jump(const std::string& label, std::ostream& o)
{
    o << "    jmp " << label << "\n";
}

void X86_64Backend::emit_conditional_branch(const std::string& test_addr,
                                            const std::string& true_label,
                                            const std::string& false_label,
                                            std::ostream& o)
{
    o << "    cmpl $0, " << test_addr  << "\n";
    o << "    je  "      << false_label << "\n";
    o << "    jmp "      << true_label  << "\n";
}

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
    o << "    .globl " << name << "\n";
    o << "    .data\n";
    o << name << ":\n";
    if (t == Type::INT) {
        o << "    .long " << value << "\n";
    } else if (t == Type::CHAR) {
        o << "    .byte " << value << "\n";
    } else if (t == Type::DOUBLE) {
        double dval = value;
        uint64_t ival;
        std::memcpy(&ival, &dval, sizeof(ival));
        o << "    .quad " << ival << "\n";
    } else {
        o << "    .quad " << value << "\n"; 
    }
    o << "    .text\n";
}
