#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "antlr4-runtime.h"
#include "generated/ifccBaseVisitor.h"

class CheckVisitor : public ifccBaseVisitor {
    public:
        // ── Existing visitors ─────────────────────────────────────────────────
        virtual antlrcpp::Any visitProg(ifccParser::ProgContext *ctx) override;
        virtual antlrcpp::Any visitDecl(ifccParser::DeclContext *ctx) override;
        virtual antlrcpp::Any visitAssign_stmt(ifccParser::Assign_stmtContext *ctx) override;
        virtual antlrcpp::Any visitExprId(ifccParser::ExprIdContext *ctx) override;
        virtual antlrcpp::Any visitReturn_stmt(ifccParser::Return_stmtContext *ctx) override;

        // ── Future visitors (implement when grammar is extended) ──────────────
        // virtual antlrcpp::Any visitBlock(ifccParser::BlockContext *ctx) override;
        // virtual antlrcpp::Any visitIf_stmt(ifccParser::If_stmtContext *ctx) override;
        // virtual antlrcpp::Any visitWhile_stmt(ifccParser::While_stmtContext *ctx) override;
        // virtual antlrcpp::Any visitFunc_def(ifccParser::Func_defContext *ctx) override;

        bool hasError() const { return error; }

        /**
         * Ordered list of (scopeDepth, name) pairs in declaration order.
         * IRGenVisitor uses this to pre-allocate stack slots with the correct
         * nesting depth so that shadowed variables get distinct IR names.
         */
        struct VarDecl {
            std::string name;
            int         scopeDepth;  ///< 0 = function scope
        };
        std::vector<VarDecl> declaredOrder;

    private:
        // ── Scope stack ───────────────────────────────────────────────────────
        // Each entry maps a source name to a "used" flag (true = read at least once).
        // Index 0 = function (outermost) scope; back() = current innermost scope.
        std::vector<std::map<std::string, bool>> scopeStack;

        std::set<std::string> usedVars;
        bool error = false;

        /** Open a new scope level (call when entering '{}', if-branch,
         *  while body, or function body). */
        void enterScope();

        /** Close the innermost scope and warn on unused variables declared in it. */
        void leaveScope();

        /** True iff @p name is declared in ANY visible scope (used for
         *  use-before-declare checks). */
        bool isDeclared(const std::string& name) const;

        /** True iff @p name is declared in the *current* (innermost) scope only
         *  (used to detect redeclarations in the same block). */
        bool isDeclaredInCurrentScope(const std::string& name) const;

        /** Current nesting depth (0 = function scope). */
        int currentDepth() const { return static_cast<int>(scopeStack.size()) - 1; }
};
