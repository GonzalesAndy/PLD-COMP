#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <memory>

#include "antlr4-runtime.h"
#include "generated/ifccLexer.h"
#include "generated/ifccParser.h"
#include "generated/ifccBaseVisitor.h"

#include "IRGenVisitor.h"
#include "CheckVisitor.h"
#ifdef __APPLE__
#include "backend/ARM/ARMBackend.h"
#else
#include "backend/x86_64/X86_64Backend.h"
#endif

using namespace antlr4;
using namespace std;

int main(int argn, const char **argv)
{
    stringstream in;
    if (argn == 2)
    {
        ifstream lecture(argv[1]);
        if (!lecture.good())
        {
            cerr << "error: cannot read file: " << argv[1] << endl;
            exit(1);
        }
        in << lecture.rdbuf();
    }
    else
    {
        cerr << "usage: ifcc path/to/file.c" << endl;
        exit(1);
    }

    ANTLRInputStream input(in.str());

    ifccLexer lexer(&input);
    CommonTokenStream tokens(&lexer);

    tokens.fill();

    ifccParser parser(&tokens);
    tree::ParseTree *tree = parser.axiom();

    if (parser.getNumberOfSyntaxErrors() != 0)
    {
        cerr << "error: syntax error during parsing" << endl;
        exit(1);
    }

    // Passe 1 : vérifications sémantiques
    CheckVisitor check;
    check.visit(tree);
    if (check.hasError())
    {
        exit(1);
    }

    // Passe 2 : génération de code via IR
    std::unique_ptr<Backend> backend;
#ifdef __APPLE__
    backend = std::make_unique<ARMBackend>();
#else
    backend = std::make_unique<X86_64Backend>();
#endif

    IRGenVisitor irGen(backend.get(), check);
    irGen.visit(tree);
    irGen.gen_asm_globals(std::cout);
    for (CFG *cfg : irGen.getCFGs())
    {
        cfg->gen_asm(std::cout);
    }

    return 0;
}
