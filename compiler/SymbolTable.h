#pragma once

#include <map>
#include <string>
#include <list>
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
        string      name;       ///< source name (for error messages)
        string      blockPrefix; ///< prefix for IR name (e.g. "x" or "x_1")
        int         depth;      ///< nesting depth (0 = outermost scope)
        int         index;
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
    std::map<std::string, Symbol*> leaveScope();

    // ── Declaration & lookup ────────────────────────────────────────────────

    /**
     * Declare @p name in the current (innermost) scope.
     * @returns a pointer to the new symbol, or nullptr if already declared in
     *          the current scope.
     */
    Symbol* declare(const std::string& name, Type t, std::string blockPrefix);

    /** Mark @p name as used (read).  Walks outward through all scopes.
     *  @returns false if the name was not found (use-before-declare). */
    bool markUsed(const std::string& name);

    /** True iff @p name is visible in any enclosing scope. */
    bool isDeclared(const std::string& name) const;

    /** True iff @p name is declared in the innermost scope only. */
    bool isDeclaredInCurrentScope(const std::string& name) const;

    /**
     * Look up the symbol for @p name, searching from the innermost scope
     * outward.
     * @throws std::runtime_error if not found.
     */
    const Symbol& lookup(const std::string& name) const;

    // ── Accessors ─────────────────────────────────────────────────────────────

    /** Current nesting depth (0 = outermost open scope). */
    int currentDepth() const { return static_cast<int>(scopeStack.size()) - 1; }

    bool empty() const { return scopeStack.empty(); }

    int getNextIndex() const { return nextIndex; }

private:
    // All symbols created, kept for pointer stability.
    std::list<Symbol> allSymbols;

    // Index 0 = outermost scope; back() = innermost (current) scope.
    // Each map points into elements of allSymbols.
    std::vector<std::map<std::string, Symbol*>> scopeStack;

    int nextIndex = 0;   ///< monotonic counter for declaration order
};
