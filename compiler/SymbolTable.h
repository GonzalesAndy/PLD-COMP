#pragma once

#include <map>
#include <string>
#include <vector>
#include <stdexcept>

#include "type.h"

/**
 * Scoped symbol table.
 *
 * Stores per-variable metadata (type, used-flag, declaration order) across
 * nested lexical scopes.  Designed to be driven by a visitor:
 *
 *   table.enterScope();          // entering a function / block
 *   table.declare("x", Type::INT);
 *   table.markUsed("x");
 *   table.leaveScope();          // leaving the block
 *
 * Lookup walks from the innermost scope outward, implementing the standard
 * C scoping rules (inner declarations shadow outer ones).
 */
class SymbolTable {
public:
    // ── Variable metadata ─────────────────────────────────────────────────────
    struct Symbol {
        Type        type;
        bool        used       = false;
        std::string name;       
        std::string irName;     // Unique IR name, e.g. "a_1" or "a_0"
        int         depth;      
        int         arraySize  = -1;  // -1 if not an array, >= 0 for array size
    };
    
    // ── Scope management ─────────────────────────────────────────────────────

    /** Open a new scope level (call on entering '{', if-branch, while body,
     *  or function body). */
    void enterScope();

    /**
     * Close the innermost scope.  Returns the symbols that were declared in
     * that scope (so the caller can warn on unused variables, etc.).
     * @throws std::runtime_error if called with no open scope.
     */
    std::map<std::string, Symbol> leaveScope();

    /**
     * Declare a new variable in the current scope.
     * @return true if declaration succeeded, false if name already exists in
     *         the current scope (shadowing allowed, redeclaration not).
     */
    bool declare(const std::string& name, Type t, const std::string& irName = "");

    /**
     * Declare a new array variable in the current scope.
     * @return true if declaration succeeded, false if name already exists in
     *         the current scope.
     */
    bool declareArray(const std::string& name, Type elementType, int size, const std::string& irName = "");

    /**
     * Mark a variable as used.  Silently succeeds if the variable is not
     * declared (the frontend should ensure declarations exist).
     */
    bool markUsed(const std::string& name);

    /**
     * Check whether a variable is declared in *any* accessible scope.
     */
    bool isDeclared(const std::string& name) const;

    /**
     * Check whether a variable is declared in the *current* scope.
     */
    bool isDeclaredInCurrentScope(const std::string& name) const;

    /**
     * Look up a variable by name, walking scopes from innermost to outermost.
     * @throws std::runtime_error if the variable is not declared in any scope.
     */
    const Symbol& lookup(const std::string& name) const;

    // ── Accessors ─────────────────────────────────────────────────────────────

    /** Current nesting depth (0 = outermost open scope). */
    int currentDepth() const { return static_cast<int>(scopeStack.size()) - 1; }

    bool empty() const { return scopeStack.empty(); }

private:
    std::vector<std::map<std::string, Symbol>> scopeStack;
};
