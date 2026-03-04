#include "CodeGenJVM.h"
#include <iostream>

// ─────────────────────────────────────────────────────────────────────────────
// En JVM, pas de registres ni de pile mémoire comme x86.
// Les variables locales sont dans des "slots" numérotés (istore/iload).
// Les expressions poussent leur résultat sur la pile d'opérandes JVM.
// Le code de retour du processus passe par System.exit(valeur).
// ─────────────────────────────────────────────────────────────────────────────

// Helper : pousse un entier sur la pile JVM avec l'instruction la plus compacte
void CodeGenJVM::pushInt(int value)
{
    if (value >= -1 && value <= 5)
        std::cout << "    iconst_" << value << "\n";
    else if (value >= -128 && value <= 127)
        std::cout << "    bipush " << value << "\n";
    else if (value >= -32768 && value <= 32767)
        std::cout << "    sipush " << value << "\n";
    else
        std::cout << "    ldc " << value << "\n";
}

antlrcpp::Any CodeGenJVM::visitProg(ifccParser::ProgContext *ctx)
{
    std::cout << ".class public Main\n";
    std::cout << ".super java/lang/Object\n\n";
    std::cout << ".method public static main([Ljava/lang/String;)V\n";
    std::cout << "    .limit stack 2\n";
    std::cout << "    .limit locals " << maxLocals << "\n\n";

    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }

    this->visit(ctx->return_stmt());

    std::cout << ".end method\n";
    return 0;
}

antlrcpp::Any CodeGenJVM::visitDecl_stmt(ifccParser::Decl_stmtContext *ctx)
{
    // Visite chaque declarator (int x; ou int x = expr;)
    for (auto decl : ctx->declarator()) {
        if (decl->expr()) {
            // int x = expr;  →  évaluer expr puis istore slot
            std::string varName = decl->VAR()->getText();
            this->visit(decl->expr());
            std::cout << "    istore " << jvmSlot[varName] << "\n";
        }
        // int x;  →  slot réservé, rien à émettre
    }
    return 0;
}

antlrcpp::Any CodeGenJVM::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    // x = expr;  →  évaluer expr puis istore slot
    std::string lhs = ctx->VAR()->getText();
    this->visit(ctx->expr());
    std::cout << "    istore " << jvmSlot[lhs] << "\n";
    return 0;
}

antlrcpp::Any CodeGenJVM::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    // Évaluer l'expression, résultat au sommet de la pile
    this->visit(ctx->expr());
    // System.exit(valeur) → echo $? retourne la bonne valeur
    std::cout << "    invokestatic java/lang/System/exit(I)V\n";
    // return obligatoire pour Jasmin même si on n'y arrive jamais
    std::cout << "    return\n";
    return 0;
}

// ─── Expressions terminales ───────────────────────────────────────────────────

antlrcpp::Any CodeGenJVM::visitExprConst(ifccParser::ExprConstContext *ctx)
{
    pushInt(stoi(ctx->CONST()->getText()));
    return 0;
}

antlrcpp::Any CodeGenJVM::visitExprVar(ifccParser::ExprVarContext *ctx)
{
    std::string varName = ctx->VAR()->getText();
    std::cout << "    iload " << jvmSlot[varName] << "\n";
    return 0;
}

antlrcpp::Any CodeGenJVM::visitExprParen(ifccParser::ExprParenContext *ctx)
{
    this->visit(ctx->expr());
    return 0;
}
