grammar ifcc;

axiom : prog EOF ;

prog : 'int' 'main' '(' ')' '{' (stmt)* return_stmt '}' ;

block : '{' (stmt)* '}' ;

decl : 'int' declarator (',' declarator)* ';' ;

declarator : ID ('=' expr)? ;

stmt : assign_stmt 
     | compound_assign_stmt 
     | incr_decr_stmt
     | decl 
     | condition_stmt
     ;

condition_stmt : 'if' '(' expr ')' block ('else' block)? ;

compound_assign_stmt : ID op=('+=' | '-=' | '*=' | '/=' | '%=' | '&=' | '|=' | '^=') expr ';' ;

incr_decr_stmt : ('++' | '--') ID ';'     # preIncrDecrStmt
               | ID ('++' | '--') ';'     # postIncrDecrStmt
               ;

assign_stmt : ID '=' expr ';' ;

return_stmt: RETURN expr ';' ;

expr : '!' expr                        # exprNot
     |'-' expr                         # exprUnaryMinus
     |expr op=('*' | '/' | '%') expr   # exprMulDivMod
     | expr op=('+' | '-')       expr  # exprAddSub
     | expr op=('<' | '>')       expr  # exprRelational
     | expr op=('==' | '!=')     expr  # exprEquality
     | expr op='&'               expr  # exprBitand
     | expr op='^'               expr  # exprBitxor
     | expr op='|'               expr  # exprBitor
     | expr op='&&'              expr  # exprLogicalAnd
     | expr op='||'              expr  # exprLogicalOr
     | '(' expr ')'                    # exprParen
     | ID                              # exprId
     | CONST                           # exprConst
     | CHAR                            # exprChar
     | '++' ID                             # exprPreIncr
     | '--' ID                             # exprPreDecr
     | ID '++'                             # exprPostIncr
     | ID '--'                             # exprPostDecr
     ;


RETURN : 'return' ;
CONST  : [0-9]+ ;
CHAR   : '\'' (~['\\] | '\\' .) '\'' ;
ID     : [a-zA-Z_][a-zA-Z0-9_]* ;
COMMENT : '/*' .*? '*/' -> skip ;
LINE_COMMENT : '//' ~[\r\n]* -> skip ;
DIRECTIVE : '#' .*? '\n' -> skip ;
WS    : [ \t\r\n] -> channel(HIDDEN);