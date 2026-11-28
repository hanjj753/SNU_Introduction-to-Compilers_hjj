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
#include "semantic.h"

static void declare_variable(struct decl *base, int is_pointer, 
                            const char *name, int line) 
{
    if (base == NULL) return;

    struct decl *type = is_pointer ? make_ptr(base) : base;
    struct decl *d = make_var(type);
    declare(name, d, line);

    // if (!declare(name, d, line)) {
    //     free(d);
    //     if (is_pointer) free(type);
    // }
}

static void declare_array(struct decl *base, int is_pointer,
                          const char *name, int count, int line)
{
  if (base == NULL) return;

    struct decl *element = is_pointer ? make_ptr(base) : base;
    struct decl *type = make_array(element, count);
    struct decl *d = make_const(type, 0);

    declare(name, d, line);

    // if (!declare(name, d, line)) {
    //     free(d);
    //     free(type->elementvar);
    //     free(type);

    //     if (is_pointer) free(element);
    // }
}

/* Reuse your completed Project 2 parser and precedence declarations.
 * Add your semantic data types, %type declarations, and actions.
 * No reduction trace is printed in Project 3. */
%}

/* Bison declarations section */
%code requires { //생성되는 subc.tab.h에서도 의미 분석 자료구조를 알 수 있게 해.
#include "semantic.h"
}

%initial-action { //yyparse()가 파싱을 시작할 때 초기화를 한 번 실행
  semantic_init();
}

/* yylval types */
%union { //%union — 문법 기호가 전달할 수 있는 값의 종류 - algebraic data type
  int   intVal;
  char  *stringVal;
  struct decl *declVal;
  struct struct_context *structVal;
  struct argument *argsVal;
}

//%type — 특정 문법 기호가 어느 선택지를 사용하는지 지정
%type<declVal> unary binary expr expr_e type_specifier struct_specifier;
%type<structVal> struct_head;
%type<intVal> pointers;
%type<argsVal> args;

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
  : ext_def_list            { semantic_destroy(); }
  ;

ext_def_list
  : ext_def_list ext_def                                  { }
  | %empty                                                { }
  ;

/* 전역변수 decl */
ext_def 
  : type_specifier pointers ID ';'                        {
        declare_variable($1, $2, $3, @3.first_line);
    }
  | type_specifier pointers ID '[' INTEGER_CONST ']' ';'  { 
    declare_array($1, $2, $3, $5, @3.first_line); }
  | struct_specifier ';'                                  { }
  | func_decl function_body                               { }
  ;

type_specifier
  : TYPE     {
    $$ = strcmp($1, "int") == 0 ? inttype : chartype;
  }
  | struct_specifier    {
    $$ = $1;
  }
  ;

struct_head
  : STRUCT ID '{'
    { $$ = begin_struct($2, @2.first_line); }
  ;

struct_specifier
  : struct_head def_list '}'
    { $$ = end_struct($1); }
  | STRUCT ID
    { $$ = lookup_struct($2, @2.first_line); }
  ;

scope_begin
  : %empty { push_scope(); }
  ;

loop_begin
  : %empty
    { enter_loop(); }
  ;

func_head 
  : type_specifier pointers ID '(' {
    begin_function($1, $2, $3, @3.first_line);
  }

func_decl
  : func_head ')'                    { save_parameters(); }
  | func_head param_list ')'         { save_parameters(); }
  ;

function_body
  : '{' def_list stmt_list '}'
    { end_function(); }
  ;

pointers
  : '*'      { $$ = 1;}
  | %empty   { $$ = 0;}
  ;

/* func param */
param_list
  : param_decl                                            { }
  | param_list ',' param_decl                             { }
  ;

/* 매개변수 decl */
param_decl
  : type_specifier pointers ID                            {
    declare_variable($1, $2, $3, @3.first_line);
   }
  | type_specifier pointers ID '[' INTEGER_CONST ']'      {
    declare_array($1, $2, $3, $5, @3.first_line);
   }
  ;

/* 함수 안에 지역 변수*/
def_list
  : def_list def                                          { }
  | %empty                                                { }
  ;

/* 지역변수 decl */
def
  : type_specifier pointers ID ';'                        { 
    declare_variable($1, $2, $3, @3.first_line); 
    }
  | type_specifier pointers ID '[' INTEGER_CONST ']' ';'  {
    declare_array($1, $2, $3, $5, @3.first_line);
   }
  ;

/* 함수 안에 지역 변수 할당 외 다른 부분, 코드, return 등 */
compound_stmt
  : '{' scope_begin def_list stmt_list '}'              {
    pop_scope();
   }
  ;

stmt_list
  : stmt_list stmt                                        { }
  | %empty                                                { }
  ;

stmt
  : expr ';'                                              { }
  | compound_stmt                                         { }
  | RETURN expr ';'    { check_return($2, @1.first_line);}
  | ';'                                                   { }
  | IF '(' expr ')' stmt  %prec IF_WITHOUT_ELSE           { }
  | IF '(' expr ')' stmt ELSE stmt                        { }
  | WHILE '(' expr ')' loop_begin stmt
    {
        leave_loop();
    }
  | FOR '(' expr_e ';' expr_e ';' expr_e ')' loop_begin stmt
    {
        leave_loop();
    }
  | BREAK ';'
    {
        check_break(@1.first_line);
    }
  | CONTINUE ';'
    {
        check_continue(@1.first_line);
    }
  ;

expr_e
  : expr        { $$ = $1;}
  | %empty      { $$ = NULL; }
  ;

/* 어떤 연산식은 NULL 값 */
expr
  : unary '=' expr    { $$ = check_assignment($1, $3, @2.first_line);}
  | binary            { $$ = $1; }
  ;

binary
  : binary RELOP binary       { $$ = check_comparison($1, $3, 0, @2.first_line); }
  | binary EQUOP binary       { $$ = check_comparison($1, $3, 1, @2.first_line); }
  | binary '+' binary         { $$ = check_int_binary($1, $3, @2.first_line); }
  | binary '-' binary         { $$ = check_int_binary($1, $3, @2.first_line); }
  | binary '*' binary         { $$ = check_int_binary($1, $3, @2.first_line); }
  | binary '/' binary         { $$ = check_int_binary($1, $3, @2.first_line); }
  | binary '%' binary         { $$ = check_int_binary($1, $3, @2.first_line); }
  | unary %prec '='           { $$ = $1; }
  | binary LOGICAL_AND binary { $$ = check_int_binary($1, $3, @2.first_line); }
  | binary LOGICAL_OR binary  { $$ = check_int_binary($1, $3, @2.first_line); }
  ;

unary
  : '(' expr ')'   { $$ = $2; }
  | INTEGER_CONST  { $$ = make_const(inttype, $1);}
  | CHAR_CONST     { $$ = make_const(chartype, 0);}
  | STRING         { $$ = make_const(make_ptr(chartype), 0);}
  | ID                                                    {
    $$ = lookup($1);
    if (lookup($1) == NULL) error_undeclared(@1.first_line);
  }
| '-' unary %prec '!'                 { $$ = check_int_unary($2, @1.first_line); }
  | '!' unary                           { $$ = check_int_unary($2, @1.first_line); }
  | unary INCOP %prec STRUCTOP          { $$ = check_incdec($1, @2.first_line); }
  | unary DECOP %prec STRUCTOP          { $$ = check_incdec($1, @2.first_line); }
  | INCOP unary %prec '!'                { $$ = check_incdec($2, @1.first_line); }
  | DECOP unary %prec '!'                { $$ = check_incdec($2, @1.first_line); }
  | '&' unary                           { $$ = check_addressof($2, @1.first_line); }
  | '*' unary %prec '!'                  { $$ = check_indirection($2, @1.first_line); }
  | unary '[' expr ']' %prec STRUCTOP   { $$ = check_subscript($1, $3, @2.first_line); }
  | unary '.' ID %prec STRUCTOP         { $$ = check_member($1, $3, 0, @2.first_line); }
  | unary STRUCTOP ID                   { $$ = check_member($1, $3, 1, @2.first_line); }
  | unary '(' args ')' %prec STRUCTOP   { $$ = check_call($1, $3, @2.first_line); }
  | unary '(' ')'                       { $$ = check_call($1, NULL, @2.first_line); }
  | SYM_NULL   {
     $$ = make_const(nulltype, 0);
    }
  ;


args
  : expr
    { $$ = make_argument($1, NULL); }
  | args ',' expr
    { $$ = make_argument($3, $1); }
  ;

%%
