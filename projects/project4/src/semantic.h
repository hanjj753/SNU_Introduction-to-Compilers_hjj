#ifndef SEMANTIC_H
#define SEMANTIC_H
#include <stddef.h>

extern struct decl *inttype;
extern struct decl *chartype;
extern struct decl *nulltype;

typedef enum {
    DECL_VAR,
    DECL_CONST,
    DECL_FUNC,
    DECL_TYPE,
} DeclClass;

typedef enum {
    TYPE_INT,
    TYPE_CHAR,
    TYPE_PTR,
    TYPE_ARRAY,
    TYPE_STRUCT,
    TYPE_NULL
} TypeClass;

struct decl {

    DeclClass declclass;
    struct decl *type; // VAR, CONST
    int value;         // CONST

    struct ste *formals; //FUNC - formal argument list
    struct decl *returntype; //FUNC - return TYPE decl

    TypeClass typeclass;  //TYPE

    struct decl *elementvar; // TYPE(array) - element VAR decl
    int num_index;           // TYPE(array) - num of elements

    struct ste *fieldlist; // TYPE(struct)
    struct decl *ptrto;    // TYPE(ptr)

    struct decl *next;
};

struct ste {
    const char *name;
    struct decl *decl;
    struct ste *prev;
};

struct scope {
    struct ste *saved_top;  // 이 스코프에 들어오기 직전의 top -> pop scope 했을 때 여기로 돌아가야 함
    struct scope *prev;     // pop scope 했을 떄 돌아갈 바깥 scope
};

void push_scope(void);
void pop_scope(void);

struct decl *lookup_current(const char *name);
struct decl *lookup(const char *name);
int declare(const char *name, struct decl *d, int line);

struct decl *make_type(TypeClass kind);
struct decl *make_var(struct decl *type);
struct decl *make_ptr(struct decl *target);
struct decl *make_func(struct decl *returntype);
struct decl *make_const(struct decl *type, int value);

void semantic_init(void);

int is_assignable(const struct decl *d);

int same_type(const struct decl *a, const struct decl *b);

struct decl *check_assignment(
    struct decl *left, struct decl *right, int line);

struct decl *check_int_binary(
    struct decl *left, struct decl *right, int line);

struct decl *check_int_unary(
    struct decl *operand, int line);

struct decl *check_comparison(
    struct decl *left, struct decl *right,
    int is_equality, int line);

struct decl *check_incdec(struct decl *operand, int line);

struct decl *check_addressof(struct decl *operand, int line);
struct decl *check_indirection(struct decl *operand, int line);

struct decl *make_array(struct decl *element_type, int count);
struct decl *check_subscript(
    struct decl *array, struct decl *index, int line);

struct struct_context {
    struct ste *tag;
    int is_new;
};

struct struct_context *begin_struct(const char *name, int line);
struct decl *end_struct(struct struct_context *context);
struct decl *lookup_struct(const char *name, int line);

struct decl *check_member(
    struct decl *base, const char *name, int through_pointer, int line);

struct argument {
    struct decl *value;
    struct argument *next;
};

void begin_function(
    struct decl *base, int is_pointer, const char *name, int line);
void save_parameters(void);
void end_function(void);

struct argument *make_argument(
    struct decl *value, struct argument *next);

struct decl *check_call(
    struct decl *callee, struct argument *args, int line);

void check_return(struct decl *value, int line);

void enter_loop(void);
void leave_loop(void);
void check_break(int line);
void check_continue(int line);

void *semantic_alloc(size_t size);
void semantic_destroy(void);

#endif

