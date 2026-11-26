/*
 * File Name    : subc.y
 * Description  : a skeleton bison input
 * 
 * Course       : Introduction to Compilers
 * Dept. of Electrical and Computer Engineering, Seoul National University
 */

%{
/* Prologue section */
#include "subc.h"

/* Reuse your completed Project 2 parser and precedence declarations.
 * Add your semantic data types, %type declarations, and actions.
 * No reduction trace is printed in Project 3. */
%}

/* Bison declarations section */

/* yylval types */
%union {
  int   intVal;
  char  *stringVal;
}

/* Tokens and Types */
%token            STRUCT RETURN SYM_NULL IF ELSE WHILE FOR BREAK CONTINUE LOGICAL_OR LOGICAL_AND RELOP EQUOP INCOP DECOP STRUCTOP
%token<stringVal> ID CHAR_CONST STRING TYPE
%token<intVal>    INTEGER_CONST

/* Precedences and Associativities 아래로 갈수록 높은 우선순위*/
%precedence IF_WITHOUT_ELSE
%precedence ELSE

%left ','
%right '='
%left LOGICAL_OR
%left LOGICAL_AND
%left EQUOP
%left RELOP
%left '+' '-'
%left '*' '/' '%'
%right '!' '&'
%left INCOP DECOP '(' '[' '.' STRUCTOP

%locations
%start program

%%

/* Add the remaining Project 2 productions and semantic actions.
 * Parameters and the outer function body share a scope. Check parameters in
 * source order, keeping the first binding after a redeclaration.
 * Manage block scopes and loop context at the appropriate parse boundaries.
 * Check both operand type and assignability for prefix/postfix ++ and --.
 * Midrule actions or helper nonterminals may manage context. Preserve the input
 * language, precedence/associativity, and order of checks within expressions.
 * Use token locations (e.g. @2.first_line) with the supplied error helpers.
 */
program
  : ext_def_list                                           { }
  ;

ext_def_list
  : ext_def_list ext_def                                  { }
  | %empty                                                { }
  ;

ext_def
  : type_specifier pointers ID ';'                        { }
  | type_specifier pointers ID '[' INTEGER_CONST ']' ';'  { }
  | struct_specifier ';'                                  { }
  | func_decl compound_stmt                               { }
  ;

type_specifier
  : TYPE                                                  { }
  | struct_specifier                                      { }
  ;

struct_specifier
  : STRUCT ID '{' def_list '}'                            { }
  | STRUCT ID                                             { }
  ;

func_decl
  : type_specifier pointers ID '(' ')'                    { }
  | type_specifier pointers ID '(' param_list ')'         { }
  ;

pointers
  : '*'                                                   { }
  | %empty                                                { }
  ;

/* func param */
param_list
  : param_decl                                            { }
  | param_list ',' param_decl                             { }
  ;

param_decl
  : type_specifier pointers ID                            { }
  | type_specifier pointers ID '[' INTEGER_CONST ']'      { }
  ;

/* 함수 안에 지역 변수*/
def_list
  : def_list def                                          { }
  | %empty                                                { }
  ;

def
  : type_specifier pointers ID ';'                        { }
  | type_specifier pointers ID '[' INTEGER_CONST ']' ';'  { }
  ;

/* 함수 안에 지역 변수 할당 외 다른 부분, 코드, return 등 */
compound_stmt
  : '{' def_list stmt_list '}'                            { }
  ;

stmt_list
  : stmt_list stmt                                        { }
  | %empty                                                { }
  ;

stmt
  : expr ';'                                              { }
  | compound_stmt                                         { }
  | RETURN expr ';'                                       { }
  | ';'                                                   { }
  | IF '(' expr ')' stmt  %prec IF_WITHOUT_ELSE           { }
  | IF '(' expr ')' stmt ELSE stmt                        { }
  | WHILE '(' expr ')' stmt                               { }
  | FOR '(' expr_e ';' expr_e ';' expr_e ')' stmt         { }
  | BREAK ';'                                             { }
  | CONTINUE ';'                                          { }
  ;

expr_e
  : expr                                                  { }
  | %empty                                                { }
  ;

expr
  : unary '=' expr                                       { }
  | binary                                                { }
  ;

binary
  : binary RELOP binary                                   { }
  | binary EQUOP binary                                   { }
  | binary '+' binary                                     { }
  | binary '-' binary                                     { }
  | binary '*' binary                                     { }
  | binary '/' binary                                     { }
  | binary '%' binary                                     { }
  | unary %prec '='                                       { }
  | binary LOGICAL_AND binary                             { }
  | binary LOGICAL_OR binary                              { }
  ;

unary
  : '(' expr ')'                                          { }
  | INTEGER_CONST                                         { }
  | CHAR_CONST                                            { }
  | STRING                                                { }
  | ID                                                    { }
  | '-' unary %prec '!'                                   { }
  | '!' unary                                             { }
  | unary INCOP %prec STRUCTOP                              { }
  | unary DECOP %prec STRUCTOP                           { }
  | INCOP unary %prec '!'                                 { }
  | DECOP unary %prec '!'                                 { }
  | '&' unary                                             { }
  | '*' unary %prec '!'                                   { }
  | unary '[' expr ']' %prec STRUCTOP                         { }
  | unary '.' ID %prec STRUCTOP                               { }
  | unary STRUCTOP ID                                     { }
  | unary '(' args ')' %prec STRUCTOP                         { }
  | unary '(' ')'                                         { }
  | SYM_NULL                                              { }
  ;


args
  : expr                                                  { }
  | args ',' expr                                         { }
  ;

%%
