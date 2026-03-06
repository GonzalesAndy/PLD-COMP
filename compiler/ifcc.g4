grammar ifcc;

axiom : prog EOF ;

prog : 'int' 'main' '(' ')' '{' (stmt)* return_stmt '}' ;

decl : 'int' declarator (',' declarator)* ';' ;

declarator : ID ('=' expr)? ;

stmt : assign_stmt | decl ;

assign_stmt : ID '=' expr ';' ;

return_stmt: RETURN expr ';' ;

expr : expr op=('*' | '/' | '%') expr  # exprMulDivMod
     | expr op=('+' | '-')       expr  # exprAddSub
     | expr op=('<' | '>')       expr  # exprRelational
     | expr op=('==' | '!=')     expr  # exprEquality
     | expr op='&'               expr  # exprBitand
     | expr op='^'               expr  # exprBitxor
     | expr op='|'               expr  # exprBitor
     | expr op='&&'              expr  # exprLogicalAnd
     | expr op='||'              expr  # exprLogicalOr
     | '!' expr                        # exprNot
     | '-' expr                        # exprUnaryMinus
     | '(' expr ')'                    # exprParen
     | ID                              # exprId
     | CONST                           # exprConst
     | CHAR                            # exprChar
     ;

RETURN : 'return' ;
CONST  : [0-9]+ ;
CHAR   : '\'' (~['\\] | '\\' .) '\'' ;
ID     : [a-zA-Z_][a-zA-Z0-9_]* ;
COMMENT : '/*' .*? '*/' -> skip ;
LINE_COMMENT : '//' ~[\r\n]* -> skip ;
DIRECTIVE : '#' .*? '\n' -> skip ;
WS    : [ \t\r\n] -> channel(HIDDEN);