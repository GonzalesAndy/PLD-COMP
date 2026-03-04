grammar ifcc;

axiom : prog EOF ;

prog : 'int' 'main' '(' ')' '{' stmt* return_stmt '}' ;

return_stmt: RETURN expr ';' ;
decl_stmt : 'int' declarator (',' declarator)* ';' ;
declarator : VAR | VAR '=' expr ;
assign_stmt : VAR '=' expr ';' ;

stmt : decl_stmt
     | assign_stmt
     ;

expr : '(' expr ')'          # exprParen
     | '-' expr              # exprUnaryMinus
     | '!' expr              # exprUnaryNot
     | expr '*' expr         # exprMult
     | expr '/' expr         # exprDiv
     | expr '%' expr         # exprMod
     | expr '+' expr         # exprAdd
     | expr '-' expr         # exprSub
     | expr '<' expr         # exprLt
     | expr '>' expr         # exprGt
     | expr '<=' expr        # exprLe
     | expr '>=' expr        # exprGe
     | expr '==' expr        # exprEq
     | expr '!=' expr        # exprNeq
     | VAR                   # exprVar
     | CONST                 # exprConst
     ;

RETURN : 'return' ;
CONST : [0-9]+ ;
COMMENT : '/*' .*? '*/' -> skip ;
DIRECTIVE : '#' .*? '\n' -> skip ;
WS    : [ \t\r\n] -> channel(HIDDEN);
VAR : [a-zA-Z_][a-zA-Z0-9_]* ;