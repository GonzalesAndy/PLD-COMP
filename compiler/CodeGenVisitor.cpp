#include "CodeGenVisitor.h"

antlrcpp::Any CodeGenVisitor::visitProg(ifccParser::ProgContext *ctx) 
{
    #ifdef __APPLE__
    std::cout<< ".globl _main\n" ;
    std::cout<< " _main: \n" ;
    #else
    std::cout<< ".globl main\n" ;
    std::cout<< " main: \n" ;
    #endif

    std::cout<< "    pushq %rbp\n" ;
    std::cout<< "    movq %rsp, %rbp\n" ;

    for (auto stmt : ctx->stmt()) {
        this->visit(stmt);
    }

    this->visit( ctx->return_stmt() );

    std::cout << "    popq %rbp\n" ;
    std::cout << "    ret\n";

    return 0;
}



antlrcpp::Any CodeGenVisitor::visitDecl_stmt(ifccParser::Decl_stmtContext *ctx)
{
    for (auto decl : ctx->declarator()) {
        if (decl->expr()) {
            std::string varName = decl->VAR()->getText();
            this->visit(decl->expr());
            std::cout << "    movl %eax, " << symbolTable[varName] << "(%rbp)\n";
        }
    }
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    std::string lhs = ctx->VAR()->getText();

    // Évaluer le RHS dans %eax via visitExpr*
    this->visit(ctx->expr());

    // Stocker %eax dans la variable lhs
    std::cout << "    movl %eax, " << symbolTable[lhs] << "(%rbp)\n";

    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprVar(ifccParser::ExprVarContext *ctx)
{
    std::string varName = ctx->VAR()->getText();
    std::cout << "    movl " << symbolTable[varName] << "(%rbp), %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprConst(ifccParser::ExprConstContext *ctx)
{
    int value = stoi(ctx->CONST()->getText());
    std::cout << "    movl $" << value << ", %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprParen(ifccParser::ExprParenContext *ctx)
{
    this->visit(ctx->expr());
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprUnaryMinus(ifccParser::ExprUnaryMinusContext *ctx)
{
    this->visit(ctx->expr());
    std::cout << "    negl %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprUnaryNot(ifccParser::ExprUnaryNotContext *ctx)
{
    this->visit(ctx->expr());
    std::cout << "    cmpl $0, %eax\n";
    std::cout << "    sete %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprAdd(ifccParser::ExprAddContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    addl %edx, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprSub(ifccParser::ExprSubContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    subl %eax, %edx\n"; // edx = gauche - droit
    std::cout << "    movl %edx, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprMult(ifccParser::ExprMultContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    imull %edx, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprDiv(ifccParser::ExprDivContext *ctx)
{
    this->visit(ctx->expr(0));           // dividende -> %eax
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));           // diviseur -> %eax
    std::cout << "    movl %eax, %ecx\n"; // diviseur dans %ecx
    std::cout << "    movl " << tmp << "(%rbp), %eax\n"; // dividende dans %eax
    std::cout << "    cltd\n";
    std::cout << "    idivl %ecx\n";      // %eax = quotient
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprMod(ifccParser::ExprModContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl %eax, %ecx\n";
    std::cout << "    movl " << tmp << "(%rbp), %eax\n";
    std::cout << "    cltd\n";
    std::cout << "    idivl %ecx\n";
    std::cout << "    movl %edx, %eax\n"; // reste dans %edx -> %eax
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprLt(ifccParser::ExprLtContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    std::cout << "    setl %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprGt(ifccParser::ExprGtContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    std::cout << "    setg %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprLe(ifccParser::ExprLeContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    std::cout << "    setle %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprGe(ifccParser::ExprGeContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    std::cout << "    setge %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprEq(ifccParser::ExprEqContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    std::cout << "    sete %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprNeq(ifccParser::ExprNeqContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    std::cout << "    setne %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    this->visit(ctx->expr());
    return 0;
}
