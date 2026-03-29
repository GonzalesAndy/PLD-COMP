/**
 * @file IR.cpp
 * @brief Implementation of intermediate representation classes
 * @details Implements IRInstr, BasicBlock, and CFG classes for IR generation,
 *          symbol management, and assembly code emission.
 * @author PLD-COMP Project
 */

#include "IR.h"

IRInstr::IRInstr(BasicBlock* bb, Operation op, Type t, std::vector<std::string> params)
    : bb(bb), op(op), t(t), params(params)
{}

void IRInstr::gen_asm(std::ostream& o)
{
    bb->cfg->backend->emit_instr(op, t, params, bb->cfg, o);
}

BasicBlock::BasicBlock(CFG* cfg, std::string entry_label)
    : exit_true(nullptr), exit_false(nullptr),
      label(entry_label), cfg(cfg)
{}

void BasicBlock::add_IRInstr(Operation op, Type t, std::vector<std::string> params)
{
    instrs.push_back(new IRInstr(this, op, t, params));
}

void BasicBlock::gen_asm(std::ostream& o)
{
    if (label != cfg->funcName) {
        o << label << ":\n";
    }

    for (IRInstr* instr : instrs) {
        instr->gen_asm(o);
    }

    if (exit_true == nullptr) {
        
        cfg->backend->emit_epilogue(o);
    } else if (exit_false == nullptr) {
        
        cfg->backend->emit_unconditional_jump(exit_true->label, o);
    } else {
        
        cfg->backend->emit_conditional_branch(
            cfg->IR_reg_to_asm(test_var_name),
            exit_true->label,
            exit_false->label,
            o);
    }
}

CFG::CFG(const std::string&                              funcName,
         Type                                            returnType,
         const std::vector<std::pair<std::string,Type>>& funcParams,
         Backend*                                        backend,
         const std::vector<std::string>&                  globalNames)
    : funcName(funcName), returnType(returnType), funcParams(funcParams),
      backend(backend), globalNames(globalNames), current_bb(nullptr),
      nextFreeSymbolIndex(0), nextBBnumber(0), nextTempIndex(0), nextVarId(0)
{
    
    symbolTable.enterScope();
    for (const auto& [name, type] : funcParams) {
        add_to_symbol_table(name, type);
    }

    BasicBlock* entry = new BasicBlock(this, funcName);
    add_bb(entry);
    current_bb = entry;

    for (int i = 0; i < (int)funcParams.size(); ++i) {
        const auto& [name, type] = funcParams[i];
        std::string irName = get_var_ir_name(name);
        current_bb->add_IRInstr(Operation::param, type, {irName, "#" + std::to_string(i)});
    }
}

void CFG::add_bb(BasicBlock* bb)
{
    bbs.push_back(bb);
}

void CFG::gen_asm(std::ostream& o)
{
    gen_asm_prologue(o);
    for (BasicBlock* bb : bbs) {
        bb->gen_asm(o);
    }
}

void CFG::gen_asm_prologue(std::ostream& o)
{
    backend->emit_prologue(funcName, nextFreeSymbolIndex, o);
}

void CFG::gen_asm_epilogue(std::ostream& o)
{
    backend->emit_epilogue(o);
}

std::string CFG::IR_reg_to_asm(const std::string& name)
{
    
    for (const auto& g : globalNames) {
        if (g == name) {
#if defined(__APPLE__) && defined(__aarch64__)
            return "_" + name;
#elif defined(__APPLE__)
            return "_" + name + "(%rip)";
#else
            return name + "(%rip)";
#endif
        }
    }
    
    int index = SymbolIndex.at(name);
    int size  = sizeOf(SymbolType.at(name));
    return backend->var_to_addr(index, size);
}

std::string CFG::add_to_symbol_table(const std::string& sourceName, Type t)
{
    std::string irName = sourceName + "_" + std::to_string(nextVarId++);
    symbolTable.declare(sourceName, t, irName);
    
    SymbolType[irName]  = t;
    int size = sizeOf(t);
    
    if (size == 8 && nextFreeSymbolIndex % 8 != 0) {
        nextFreeSymbolIndex += (8 - (nextFreeSymbolIndex % 8));
    }
    nextFreeSymbolIndex += size;
    
    SymbolIndex[irName] = nextFreeSymbolIndex;
    return irName;
}

std::string CFG::add_array_to_symbol_table(const std::string& sourceName, Type elemType, int arraySize)
{
    std::string irName = sourceName + "_" + std::to_string(nextVarId++);
    symbolTable.declareArray(sourceName, elemType, arraySize, irName);
    
    SymbolType[irName]  = elemType;
    ArraySize[irName]   = arraySize;  
    int elemSize = sizeOf(elemType);
    int totalSize = elemSize * arraySize;
    
    if (totalSize % 8 != 0) {
        totalSize += (8 - (totalSize % 8));
    }
    if (elemSize == 8 && nextFreeSymbolIndex % 8 != 0) {
        nextFreeSymbolIndex += (8 - (nextFreeSymbolIndex % 8));
    }
    nextFreeSymbolIndex += totalSize;
    
    SymbolIndex[irName] = nextFreeSymbolIndex;
    return irName;
}

std::string CFG::create_new_tempvar(Type t)
{
    std::string name = "!tmp" + std::to_string(nextTempIndex++);
    SymbolType[name] = t;
    int size = sizeOf(t);
    
    if (size == 8 && nextFreeSymbolIndex % 8 != 0) {
        nextFreeSymbolIndex += (8 - (nextFreeSymbolIndex % 8));
    }
    nextFreeSymbolIndex += size;
    
    SymbolIndex[name] = nextFreeSymbolIndex;
    return name;
}

std::string CFG::get_var_ir_name(const std::string& sourceName)
{
    if (symbolTable.isDeclared(sourceName)) {
        return symbolTable.lookup(sourceName).irName;
    }
    
    for (const auto& g : globalNames) {
        if (g == sourceName) {
            return sourceName; 
        }
    }
    throw std::runtime_error("Symbol not found: " + sourceName);
}

bool CFG::is_source_array(const std::string& sourceName) const
{
    if (!symbolTable.isDeclared(sourceName)) {
        return false;
    }
    return symbolTable.lookup(sourceName).arraySize >= 0;
}

int CFG::source_array_size(const std::string& sourceName) const
{
    if (!symbolTable.isDeclared(sourceName)) {
        return -1;
    }
    return symbolTable.lookup(sourceName).arraySize;
}

int CFG::get_var_index(const std::string& name)
{
    return SymbolIndex.at(name);
}

Type CFG::get_var_type(const std::string& name)
{
    if (!name.empty() && name[0] == '#') {
        
        return Type::INT;
    }
    
    auto it = globalTypes.find(name);
    if (it != globalTypes.end()) return it->second;
    return SymbolType.at(name);
}

std::string CFG::new_BB_name()
{
    return funcName + "_BB_" + std::to_string(nextBBnumber++);
}
