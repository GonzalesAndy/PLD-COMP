#include "SymbolTable.h"

// ── Scope management ──────────────────────────────────────────────────────────

void SymbolTable::enterScope()
{
    scopeStack.clear();
}

std::map<std::string, SymbolTable::Symbol> SymbolTable::leaveScope()
{
    if (scopeStack.empty()) {
        throw std::runtime_error("leaveScope() called with no open scope");
    }
    auto result = scopeStack;
    scopeStack.clear();
    return result;
}

// ── Declaration & lookup ──────────────────────────────────────────────────────

bool SymbolTable::declare(const std::string& name, Type t, std::string blockPrefix)
{
    // Reject redeclaration in the current scope
    if (scopeStack.count(name)) {
        return false;
    }

    Symbol sym;
    sym.type        = t;
    sym.used        = false;
    sym.name        = name;
    sym.blockPrefix = blockPrefix;
    sym.depth       = currentDepth();
    sym.index       = nextIndex++;

    scopeStack[name + "_" + blockPrefix] = sym;
    return true;
}

bool SymbolTable::declare(const std::string& name, Type t, int blockIndex)
{
    return declare(name, t, "anon_" + std::to_string(blockIndex));
}

bool SymbolTable::markUsed(const std::string& name)
{
    auto it = scopeStack.find(name);
    if (it == scopeStack.end()) {
        return false;
    }
    it->second.used = true;
    return true;
}

bool SymbolTable::isDeclared(const std::string& name) const
{
    return scopeStack.count(name) > 0;
}

const SymbolTable::Symbol& SymbolTable::lookup(const std::string& name) const
{
    auto it = scopeStack.find(name);
    if (it == scopeStack.end()) {
        throw std::runtime_error("Symbol not found: " + name);
    }
    return it->second;
}