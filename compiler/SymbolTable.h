/**
 * @file SymbolTable.h
 * @brief Symbol table management for scope handling
 * @details Implements a scoped symbol table for managing variable declarations,
 *          types, and IR name mappings across nested scopes (global, function, blocks).
 * @author PLD-COMP Project
 */

#pragma once

#include <map>
#include <string>
#include <vector>
#include <stdexcept>

#include "type.h"

/**
 * @class SymbolTable
 * @brief Manages symbol declarations and scopes
 * @details Implements a stack-based scoping mechanism for variable declarations,
 *          type tracking, and IR name management across nested scopes.
 */
class SymbolTable {
public:
    /**
     * @struct Symbol
     * @brief Represents a declared symbol (variable or array)
     */
    struct Symbol {
        Type        type;       ///< Data type of the symbol
        bool        used = false;  ///< Whether the symbol has been used
        std::string name;       ///< Source name of the symbol
        std::string irName;     ///< Generated IR name with version suffix
        int         depth;      ///< Scope depth of the symbol
        int         arraySize = -1;  ///< Array size if applicable, -1 otherwise
    };
    
    /**
     * @brief Enter a new scope
     * @details Pushes a new scope level onto the scope stack for nested blocks
     */
    void enterScope();

    /**
     * @brief Leave the current scope
     * @return Map of symbols declared in the scope being left
     */
    std::map<std::string, Symbol> leaveScope();

    /**
     * @brief Declare a variable in the current scope
     * @param name Variable name
     * @param t Variable type
     * @param irName Optional IR name (auto-generated if empty)
     * @return true if declaration successful, false if already declared
     */
    bool declare(const std::string& name, Type t, const std::string& irName = "");

    /**
     * @brief Declare an array in the current scope
     * @param name Array name
     * @param elementType Type of array elements
     * @param size Number of elements
     * @param irName Optional IR name (auto-generated if empty)
     * @return true if declaration successful, false if already declared
     */
    bool declareArray(const std::string& name, Type elementType, int size, const std::string& irName = "");

    /**
     * @brief Mark a symbol as used
     * @param name Symbol name
     * @return true if symbol found and marked, false otherwise
     */
    bool markUsed(const std::string& name);

    /**
     * @brief Check if a symbol is declared in any accessible scope
     * @param name Symbol name
     * @return true if symbol is declared, false otherwise
     */
    bool isDeclared(const std::string& name) const;

    /**
     * @brief Check if a symbol is declared in the current scope only
     * @param name Symbol name
     * @return true if symbol is declared in current scope, false otherwise
     */
    bool isDeclaredInCurrentScope(const std::string& name) const;

    /**
     * @brief Look up a symbol in accessible scopes
     * @param name Symbol name
     * @return Const reference to the Symbol information
     * @throw std::runtime_error if symbol not found
     */
    const Symbol& lookup(const std::string& name) const;

    /**
     * @brief Get the current scope depth
     * @return Current depth (0 for global scope)
     */
    int currentDepth() const { return static_cast<int>(scopeStack.size()) - 1; }

    /**
     * @brief Check if symbol table is empty
     * @return true if no scopes are active
     */
    bool empty() const { return scopeStack.empty(); }

private:
    /**
     * @brief Stack of scopes, with each scope containing a map of symbols
     */
    std::vector<std::map<std::string, Symbol>> scopeStack;
};
