#include "subc.h"

static unsigned char *reported;
static size_t capacity;

void semantic_error(int line, const char *message)
{
    if (line < 1)
        fail("invalid diagnostic line");
    size_t index = (size_t)line;
    if (index >= capacity) {
        size_t size = capacity ? capacity : 64;
        while (size <= index)
            size *= 2;
        unsigned char *grown = realloc(reported, size);
        if (!grown)
            fail("cannot allocate diagnostic state");
        memset(grown + capacity, 0, size - capacity);
        reported = grown;
        capacity = size;
    }
    if (reported[index])
        return;
    reported[index] = 1;
    if (fprintf(stderr, "%s:%d: error: %s\n", input_filename(), line, message) < 0)
        fail("cannot write diagnostic");
}

int diagnostics_failed(void)
{
    return reported != NULL;
}

void diagnostics_destroy(void)
{
    free(reported);
    reported = NULL;
    capacity = 0;
}

#define DIAGNOSTIC(name, message) \
    void name(int line) { semantic_error(line, message); }

DIAGNOSTIC(error_undeclared, "use of undeclared identifier")
DIAGNOSTIC(error_redeclaration, "redeclaration")
DIAGNOSTIC(error_assignable, "lvalue is not assignable")
DIAGNOSTIC(error_null, "cannot assign 'NULL' to non-pointer type")
DIAGNOSTIC(error_incompatible, "incompatible types for assignment operation")
DIAGNOSTIC(error_binary, "invalid operands to binary expression")
DIAGNOSTIC(error_unary, "invalid argument type to unary expression")
DIAGNOSTIC(error_comparable, "types are not comparable in binary expression")
DIAGNOSTIC(error_indirection, "indirection requires pointer operand")
DIAGNOSTIC(error_addressof, "cannot take the address of an rvalue")
DIAGNOSTIC(error_struct, "member reference base type is not a struct")
DIAGNOSTIC(error_structp, "member reference base type is not a struct pointer")
DIAGNOSTIC(error_member, "no such member in struct")
DIAGNOSTIC(error_array, "subscripted value is not an array")
DIAGNOSTIC(error_subscript, "array subscript is not an integer")
DIAGNOSTIC(error_incomplete, "incomplete type")
DIAGNOSTIC(error_return, "incompatible return types")
DIAGNOSTIC(error_function, "not a function")
DIAGNOSTIC(error_arguments, "incompatible arguments in function call")
DIAGNOSTIC(error_break, "break statement is not inside a loop")
DIAGNOSTIC(error_continue, "continue statement is not inside a loop")
