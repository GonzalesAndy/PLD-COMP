#include "SymbolTable.h"

// ── Scope management ──────────────────────────────────────────────────────────

void SymbolTable::enterScope()
{
    scopeStack.push_back({});
}

std::map<std::string, SymbolTable::Symbol*> SymbolTable::leaveScope()
{
    if (scopeStack.empty()) {
        throw std::runtime_error("leaveScope() called with no open scope");
    }
    auto result = scopeStack.back();
    scopeStack.pop_back();
    return result;
}

// ── Declaration & lookup ──────────────────────────────────────────────────────

SymbolTable::Symbol* SymbolTable::declare(const std::string& name, Type t, std::string blockPrefix)
{
    if (scopeStack.empty()) {
        enterScope(); 
    }

    // Reject redeclaration in the current scope
    if (scopeStack.back().count(name)) {
        return nullptr;
    }

    Symbol sym;
    sym.type        = t;
    sym.used        = false;
    sym.name        = name;
    sym.blockPrefix = blockPrefix;
    sym.depth       = currentDepth();
    sym.index       = nextIndex++;

    allSymbols.push_back(sym);
    Symbol* ptr = &allSymbols.back();
    scopeStack.back()[name] = ptr;
    return ptr;
}

bool SymbolTable::markUsed(const std::string& name)
{
    for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
        auto map_it = it->find(name);
        if (map_it != it->end()) {
            map_it->second->used = true;
            return true;
        }
    }
    return false;
}

bool SymbolTable::isDeclared(const std::string& name) const
{
    for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
        if (it->count(name)) {
            return true;
        }
    }
    return false;
}

bool SymbolTable::isDeclaredInCurrentScope(const std::string& name) const
{
    if (scopeStack.empty()) return false;
    return scopeStack.back().count(name) > 0;
}

const SymbolTable::Symbol& SymbolTable::lookup(const std::string& name) const
{
    for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
        auto map_it = it->find(name);
        if (map_it != it->end()) {
            return *(map_it->second);
        }
    }
    throw std::runtime_error("Symbol not found: " + name);
}