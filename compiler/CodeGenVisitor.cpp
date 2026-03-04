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



antlrcpp::Any CodeGenVisitor::visitDecl(ifccParser::DeclContext *ctx)
{
    for (auto decl : ctx->declarator()) {
        if (decl->expr()) {
            std::string varName = decl->ID()->getText();
            this->visit(decl->expr());
            std::cout << "    movl %eax, " << symbolTable[varName] << "(%rbp)\n";
        }
    }
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitAssign_stmt(ifccParser::Assign_stmtContext *ctx)
{
    std::string lhs = ctx->ID()->getText();

    // Évaluer le RHS dans %eax via visitExpr*
    this->visit(ctx->expr());

    // Stocker %eax dans la variable lhs
    std::cout << "    movl %eax, " << symbolTable[lhs] << "(%rbp)\n";

    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprId(ifccParser::ExprIdContext *ctx)
{
    std::string varName = ctx->ID()->getText();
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

antlrcpp::Any CodeGenVisitor::visitExprNot(ifccParser::ExprNotContext *ctx)
{
    this->visit(ctx->expr());
    std::cout << "    cmpl $0, %eax\n";
    std::cout << "    sete %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprAddSub(ifccParser::ExprAddSubContext *ctx)
{
    std::string op = ctx->op->getText();
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    if (op == "+") {
        std::cout << "    addl %edx, %eax\n";
    } else {
        std::cout << "    subl %eax, %edx\n"; // edx = gauche - droite
        std::cout << "    movl %edx, %eax\n";
    }
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprMulDivMod(ifccParser::ExprMulDivModContext *ctx)
{
    std::string op = ctx->op->getText();
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    if (op == "*") {
        std::cout << "    movl " << tmp << "(%rbp), %edx\n";
        std::cout << "    imull %edx, %eax\n";
    } else {
        std::cout << "    movl %eax, %ecx\n";
        std::cout << "    movl " << tmp << "(%rbp), %eax\n";
        std::cout << "    cltd\n";
        std::cout << "    idivl %ecx\n";
        if (op == "%") {
            std::cout << "    movl %edx, %eax\n"; // reste
        }
    }
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprRelational(ifccParser::ExprRelationalContext *ctx)
{
    std::string op = ctx->op->getText();
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    if (op == "<")       std::cout << "    setl %al\n";
    else if (op == ">")  std::cout << "    setg %al\n";
    else if (op == "<=") std::cout << "    setle %al\n";
    else if (op == ">=") std::cout << "    setge %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprEquality(ifccParser::ExprEqualityContext *ctx)
{
    std::string op = ctx->op->getText();
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    cmpl %eax, %edx\n";
    if (op == "==") std::cout << "    sete %al\n";
    else            std::cout << "    setne %al\n";
    std::cout << "    movzbl %al, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprBitand(ifccParser::ExprBitandContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    andl %edx, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprBitxor(ifccParser::ExprBitxorContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    xorl %edx, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprBitor(ifccParser::ExprBitorContext *ctx)
{
    this->visit(ctx->expr(0));
    int tmp = allocTemp();
    std::cout << "    movl %eax, " << tmp << "(%rbp)\n";
    this->visit(ctx->expr(1));
    std::cout << "    movl " << tmp << "(%rbp), %edx\n";
    std::cout << "    orl %edx, %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitExprChar(ifccParser::ExprCharContext *ctx)
{
    std::string text = ctx->CHAR()->getText(); // e.g. 'a' or '\n'
    char c;
    if (text[1] == '\\') {
        switch (text[2]) {
            case 'n':  c = '\n'; break;
            case 't':  c = '\t'; break;
            case 'r':  c = '\r'; break;
            case '0':  c = '\0'; break;
            case '\\': c = '\\'; break;
            case '\'': c = '\''; break;
            default:   c = text[2]; break;
        }
    } else {
        c = text[1];
    }
    std::cout << "    movl $" << (int)c << ", %eax\n";
    return 0;
}

antlrcpp::Any CodeGenVisitor::visitReturn_stmt(ifccParser::Return_stmtContext *ctx)
{
    this->visit(ctx->expr());
    return 0;
}
