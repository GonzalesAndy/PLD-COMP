grammar ifcc;
axiom : prog EOF ;
prog : (decl | func_def | func_decl)+ ;
func_def : return_type ID '(' param_list? ')' '{' (stmt)* return_stmt? '}' ;
func_decl : return_type ID '(' param_list? ')' ';' ;

return_type : type | 'void' ;
param_list : param (',' param)* ;
param : type ID ('[' ']')? ;
block : '{' (stmt)* '}' ;
decl : type declarator (',' declarator)* ';' ;
declarator : '*'? ID ('=' expr)? ;

type : 'int' '*'?
     | 'char' '*'?
     | 'double' '*'?
     ;

stmt : deref_assign_stmt
     | compound_assign_stmt
     | array_assign_stmt
     | incr_decr_stmt
     | decl
     | array_decl
     | switch_stmt
     | condition_stmt
     | while_stmt
     | return_stmt
     | break_stmt
     | continue_stmt
     | expr_stmt
     | block
     | do_while_stmt
     | for_loop_stmt
     ;

array_decl : type ID '[' CONST? ']' ('=' '{' (expr (',' expr)*)? '}' )? ';' ;
array_assign_stmt : ID '[' expr ']' '=' expr ';' ;


deref_assign_stmt : '*' expr '=' expr ';' ;
while_stmt : 'while' '(' expr ')' stmt ;
do_while_stmt : 'do' stmt 'while' '(' expr ')' ';' ;
for_loop_stmt : 'for' '(' for_init ';' expr ';' expr ')' stmt ;
for_init : decl_for
         | expr
         ;
decl_for : type declarator (',' declarator)* ;
switch_stmt : 'switch' '(' expr ')' '{' switch_item* '}' ;
switch_item : case_label stmt* ;
case_label : 'case' expr ':'
           | 'default' ':'
           ;
break_stmt : 'break' ';' ;
continue_stmt : 'continue' ';' ;
condition_stmt : 'if' '(' expr ')' stmt ('else' stmt)? ;
compound_assign_stmt : ID op=('+=' | '-=' | '*=' | '/=' | '%=' | '&=' | '|=' | '^=') expr ';' ;
incr_decr_stmt : ('++' | '--') ID ';'     # preIncrDecrStmt
               | ID ('++' | '--') ';'     # postIncrDecrStmt
               ;
return_stmt: RETURN expr ';' ;
expr_stmt : expr ';' ;
expr : '&' ID ('[' expr ']')?                    # exprAddressOf
     | 'sizeof' '(' ID ('[' expr ']')? ')'       # exprSizeof
     | '*' expr                                  # exprDereference
     | '!' expr                                  # exprNot
     | '-' expr                                  # exprUnaryMinus
     | expr op=('*' | '/' | '%') expr            # exprMulDivMod
     | expr op=('+' | '-')       expr            # exprAddSub
     | expr op=('<' | '>' | '<=' | '>=') expr    # exprRelational
     | expr op=('==' | '!=')     expr            # exprEquality
     | expr op='&'               expr            # exprBitand
     | expr op='^'               expr            # exprBitxor
     | expr op='|'               expr            # exprBitor
     | expr op='&&'              expr            # exprLogicalAnd
     | expr op='||'              expr            # exprLogicalOr
     | ID '(' (expr (',' expr)*)? ')'            # exprCall
     | ID '[' expr ']'                           # exprArrayAccess
     | '(' expr ')'                              # exprParen
     | ID                                        # exprId
     | CONST                                     # exprConst
     | CHAR                                      # exprChar
     | '++' ID                                   # exprPreIncr
     | '--' ID                                   # exprPreDecr
     | ID '++'                                   # exprPostIncr
     | ID '--'                                   # exprPostDecr
     | <assoc=right> expr '=' expr               # exprAssign
     ;
RETURN : 'return' ;
CONST  : [0-9]+ '.' [0-9]+ ([eE][+-]?[0-9]+)? | [0-9]+ [eE][+-]?[0-9]+ | [0-9]+ ;
CHAR   : '\'' (~['\\] | '\\' .) '\'' ;
ID     : [a-zA-Z_][a-zA-Z0-9_]* ;
COMMENT : '/*' .*? '*/' -> skip ;
LINE_COMMENT : '//' ~[\r\n]* -> skip ;
DIRECTIVE : '#' .*? '\n' -> skip ;
WS    : [ \t\r\n] -> channel(HIDDEN);
