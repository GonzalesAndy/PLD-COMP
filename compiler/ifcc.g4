grammar ifcc;

axiom : prog EOF ;

prog : (func_def | func_decl)+ ;

func_def : return_type ID '(' param_list? ')' '{' (stmt)* return_stmt? '}' ;

func_decl : return_type ID '(' param_list? ')' ';' ;

return_type : type | 'void' ;

param_list : param (',' param)* ;

param : type ID ;

block : '{' (stmt)* '}' ;

decl : type declarator (',' declarator)* ';' ;

declarator : '*'? ID ('=' expr)? ;

type : 'int' '*'?
     | 'char' '*'?
     | 'double' '*'?
     ;

stmt : assign_stmt
     | deref_assign_stmt
     | compound_assign_stmt 
     | incr_decr_stmt
     | decl 
     | condition_stmt
     | while_stmt
     | return_stmt
     | expr_stmt
     | block
     ;

deref_assign_stmt : '*' expr '=' expr ';' ;

while_stmt : 'while' '(' expr ')' block ;

condition_stmt : 'if' '(' expr ')' block ('else' block)? ;

compound_assign_stmt : ID op=('+=' | '-=' | '*=' | '/=' | '%=' | '&=' | '|=' | '^=') expr ';' ;

incr_decr_stmt : ('++' | '--') ID ';'     # preIncrDecrStmt
               | ID ('++' | '--') ';'     # postIncrDecrStmt
               ;

assign_stmt : ID '=' expr ';' ;

return_stmt: RETURN expr ';' ;

expr_stmt : expr ';' ;

expr : '&' ID                                   # exprAddressOf
     | '*' expr                                 # exprDereference
     | '!' expr                                 # exprNot
     | '-' expr                                 # exprUnaryMinus
     | expr op=('*' | '/' | '%') expr           # exprMulDivMod
     | expr op=('+' | '-')       expr           # exprAddSub
     | expr op=('<' | '>' | '<=' | '>=') expr   # exprRelational
     | expr op=('==' | '!=')     expr           # exprEquality
     | expr op='&'               expr           # exprBitand
     | expr op='^'               expr           # exprBitxor
     | expr op='|'               expr           # exprBitor
     | expr op='&&'              expr           # exprLogicalAnd
     | expr op='||'              expr           # exprLogicalOr
     | ID '(' (expr (',' expr)*)? ')'           # exprCall
     | '(' expr ')'                             # exprParen
     | ID                                       # exprId
     | CONST                                    # exprConst
     | CHAR                                     # exprChar
     | '++' ID                                  # exprPreIncr
     | '--' ID                                  # exprPreDecr
     | ID '++'                                  # exprPostIncr
     | ID '--'                                  # exprPostDecr
     ;


RETURN : 'return' ;
CONST  : [0-9]+ ;
CHAR   : '\'' (~['\\] | '\\' .) '\'' ;
ID     : [a-zA-Z_][a-zA-Z0-9_]* ;
COMMENT : '/*' .*? '*/' -> skip ;
LINE_COMMENT : '//' ~[\r\n]* -> skip ;
DIRECTIVE : '#' .*? '\n' -> skip ;
WS    : [ \t\r\n] -> channel(HIDDEN);