/**
 * @file SymbolTable.cpp
 * @brief Implementation of scoped symbol table management
 * @details Implements symbol declaration, scope management, and variable lookup
 *          with support for nested scopes and type tracking.
 * @author PLD-COMP Project
 */

#include "SymbolTable.h"

void SymbolTable::enterScope() {
    scopeStack.push_back(std::map<std::string, Symbol>());
}

std::map<std::string, SymbolTable::Symbol> SymbolTable::leaveScope() {
    if (scopeStack.empty()) {
        throw std::runtime_error("No open scope to leave");
    }
    auto symbols = scopeStack.back();
    scopeStack.pop_back();
    return symbols;
}

bool SymbolTable::declare(const std::string& name, Type t, const std::string& irName) {
    if (scopeStack.empty()) {
        throw std::runtime_error("No open scope");
    }
    auto& currentScope = scopeStack.back();
    if (currentScope.find(name) != currentScope.end()) {
        return false; 
    }
    
    Symbol sym;
    sym.type = t;
    sym.name = name;
    sym.irName = irName.empty() ? name : irName;
    sym.depth = currentDepth();
    sym.used = false;
    sym.arraySize = -1;  
    
    currentScope[name] = sym;
    return true;
}

bool SymbolTable::declareArray(const std::string& name, Type elementType, int size, const std::string& irName) {
    if (scopeStack.empty()) {
        throw std::runtime_error("No open scope");
    }
    auto& currentScope = scopeStack.back();
    if (currentScope.find(name) != currentScope.end()) {
        return false; 
    }
    
    Symbol sym;
    sym.type = elementType;
    sym.name = name;
    sym.irName = irName.empty() ? name : irName;
    sym.depth = currentDepth();
    sym.used = false;
    sym.arraySize = size;  
    
    currentScope[name] = sym;
    return true;
}

bool SymbolTable::markUsed(const std::string& name) {
    for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
        if (it->find(name) != it->end()) {
            it->at(name).used = true;
            return true;
        }
    }
    return false;
}

bool SymbolTable::isDeclared(const std::string& name) const {
    for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
        if (it->find(name) != it->end()) {
            return true;
        }
    }
    return false;
}

bool SymbolTable::isDeclaredInCurrentScope(const std::string& name) const {
    if (scopeStack.empty()) return false;
    const auto& currentScope = scopeStack.back();
    return currentScope.find(name) != currentScope.end();
}

const SymbolTable::Symbol& SymbolTable::lookup(const std::string& name) const {
    for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
        if (it->find(name) != it->end()) {
            return it->at(name);
        }
    }
    throw std::runtime_error("Symbol not found: " + name);
}
