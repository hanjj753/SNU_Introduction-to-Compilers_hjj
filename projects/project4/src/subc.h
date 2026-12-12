#ifndef SUBC_H
#define SUBC_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Project 1/2 name table: spellings, not scoped declarations. */
typedef enum { TOKEN_KEYWORD, TOKEN_IDENTIFIER } TokenKind;
typedef struct Symbol {
    TokenKind kind;
    char *name;
    size_t count;
} Symbol;

/* Reuse your completed Project 1/2 hash.c and helpers.
 * Copy length bytes (1..4096, not necessarily NUL-terminated), then append NUL.
 * Existing entries retain kind/count; new entries start at count 0.
 * Return NULL on allocation failure, preserving existing entries.
 * The returned entry/name belong to the table and are valid until the next
 * enter() or symbols_destroy(). Pointer stability across insertions is NOT
 * required. The supplied scanner copies names before the next insertion.
 */
Symbol *enter(TokenKind kind, const char *name, size_t length);
void symbols_destroy(void);

/* Supplied driver: token copies remain valid throughout yyparse().
 * Do not free them or store borrowed yytext/Symbol pointers in semantic tables.
 * Release your own semantic allocations after generating assembly.
 */
const char *input_filename(void);
char *token_text(const char *text, size_t length);
_Noreturn void fail(const char *message);
void yyerror(const char *message);

/* The driver owns this temporary stream. Use it during yyparse().
 * The driver publishes it to the output path only after parsing succeeds.
 */
FILE *assembly_output(void);

/* Supplied diagnostics. Pass a Bison location, e.g. @2.first_line.
 * The first report for a physical line is printed; later reports are ignored.
 * Call these when a semantic check fails, not for every grammar reduction.
 */
void semantic_error(int line, const char *message);
void error_undeclared(int line);
void error_redeclaration(int line);
void error_assignable(int line);
void error_incompatible(int line);
void error_null(int line);
void error_binary(int line);
void error_unary(int line);
void error_comparable(int line);
void error_indirection(int line);
void error_addressof(int line);
void error_struct(int line);
void error_structp(int line);
void error_member(int line);
void error_array(int line);
void error_subscript(int line);
void error_incomplete(int line);
void error_return(int line);
void error_function(int line);
void error_arguments(int line);
void error_break(int line);
void error_continue(int line);
int diagnostics_failed(void);
void diagnostics_destroy(void);

/* Supplied scanner and generated interfaces. */
void scanner_begin(void);
int get_lineno(void);
int yyparse(void);
int yylex(void);
int yylex_destroy(void);
char *yyget_text(void);
extern FILE *yyin;

#endif
