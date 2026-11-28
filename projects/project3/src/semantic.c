#include "semantic.h"
#include "subc.h"

static struct ste *top = NULL;
static struct scope *scope_top = NULL;
struct decl *inttype = NULL;
struct decl *chartype = NULL;
struct decl *nulltype = NULL;

void push_scope(void) {
    
    struct scope *s = malloc(sizeof *s);
    if (s == NULL) fail("cannot allocate scope");

    s->saved_top = top;
    s->prev = scope_top;
    scope_top = s;
}

void pop_scope() {
    struct scope *s = scope_top;
    top = s->saved_top;
    scope_top = s->prev;
    free(s);
}

struct decl *lookup_current(const char *name) { // 현재 scope에서 name 찾기

    struct ste *start = top;
    
    while(1) {
        if(start == scope_top->saved_top) return NULL;
        if(strcmp(name, start->name) == 0) return start->decl;
        start = start->prev;
    }

}

struct decl *lookup(const char *name) { //전체 scope에서 name 찾기
    struct ste *start = top;
    
    while(1) {
        if(start == NULL) return NULL;
        if(strcmp(name, start->name) == 0) return start->decl;
        start = start->prev;
    }
}

int declare(const char *name, struct decl *d, int line) {

    /* 같은 스코프에 이미 선언됐는지 검사 */
    if (lookup_current(name) != NULL) {
        error_redeclaration(line);
        return 0;
    }

    struct ste *entry = malloc(sizeof *entry);
    if (entry == NULL) fail("cannot allocate symbol table entry");

    entry->name = name;
    entry->decl = d;
    entry->prev = top;
    top = entry;

    return 1;
}

struct decl *make_type(TypeClass kind) {

    struct decl *type = calloc(1, sizeof *type); //calloc은 0으로 초기화
    if (type == NULL) fail("cannot allocate type decl");

    type->declclass = DECL_TYPE;
    type->typeclass = kind;

    return type;
}

struct decl *make_var(struct decl *type) {

    struct decl *t = calloc(1, sizeof *t);
    if (t == NULL) fail("cannot allocate var decl");

    t->declclass = DECL_VAR;
    t->type = type;

    return t;
}

struct decl *make_ptr(struct decl *target) { // PTR의 TYPE

    struct decl *t = calloc(1, sizeof *t);
    if (t == NULL) fail("cannot allocate ptr decl");

    t->declclass = DECL_TYPE;
    t->typeclass = TYPE_PTR;
    t->ptrto = target;

    return t;
}

struct decl *make_func(struct decl *returntype) {

    struct decl *f = calloc(1, sizeof *f);
    if (f == NULL)
        fail("cannot allocate function decl");

    f->declclass = DECL_FUNC;
    f->returntype = returntype;

    return f;
}

struct decl *make_const(struct decl *type, int value) {

    struct decl *f = calloc(1, sizeof *f);
    if (f == NULL)
        fail("cannot allocate const decl");

    f->declclass = DECL_CONST;
    f->type = type;
    f->value = value;

    return f;
}

void semantic_init(void) {
    inttype = make_type(TYPE_INT);
    chartype = make_type(TYPE_CHAR);
    nulltype = make_type(TYPE_NULL);

    push_scope(); // 첫 saved_top = null, prev = null
}

int is_assignable(const struct decl *d) {
    return d != NULL &&
        d->declclass == DECL_VAR &&
        d->type != NULL &&
        d->type->typeclass != TYPE_ARRAY;
}

int same_type(const struct decl *a, const struct decl *b) {

    if (a == NULL || b == NULL ||
        a->declclass != DECL_TYPE ||
        b->declclass != DECL_TYPE)
        return 0;

    if (a == b)
        return 1;

     if (a->typeclass != b->typeclass)
        return 0;   
    
    switch (a->typeclass) {
    case TYPE_INT:
    case TYPE_CHAR:
    case TYPE_NULL:
        return 1;

    case TYPE_PTR:
        return same_type(a->ptrto, b->ptrto);

    case TYPE_ARRAY:
        return a->elementvar != NULL &&
               b->elementvar != NULL &&
               same_type(a->elementvar->type,
                         b->elementvar->type);

    case TYPE_STRUCT:
        /* 같은 구조체 객체인 경우는 위에서 처리됨 */
        return 0;
    }

    return 0;

}

struct decl *check_assignment(
    struct decl *left, struct decl *right, int line)
{
     /* 하위 표현식이 이미 잘못됐으면 연쇄 오류 억제 */
    if (left == NULL || right == NULL)
        return NULL;

    if (!is_assignable(left)) {
        error_assignable(line);
        return NULL;
    }

    struct decl *lt = left->type;
    struct decl *rt = right->type;

    if (rt != NULL && rt->typeclass == TYPE_NULL) {
        if (lt->typeclass != TYPE_PTR) {
            error_null(line);
            return NULL;
        }
    } else if (!same_type(lt, rt)) {
        error_incompatible(line);
        return NULL;
    }

    return make_const(lt, 0);
}

static int is_int_value(const struct decl *d) {
    return d != NULL &&
           (d->declclass == DECL_VAR ||
            d->declclass == DECL_CONST) &&
           d->type != NULL &&
           d->type->typeclass == TYPE_INT;
}

struct decl *check_int_binary(
    struct decl *left, struct decl *right, int line) 
{
    if (left == NULL || right == NULL) return NULL;

    if (!is_int_value(left) || !is_int_value(right)) {
        error_binary(line);
        return NULL;
    }

    // value가 0 인 건 값은 안 중요하고 int라는 것만 중요하기 떄문
    return make_const(inttype, 0); 
}

struct decl *check_int_unary(
    struct decl *operand, int line)
{
    if (operand == NULL)
        return NULL;

    if (!is_int_value(operand)) {
        error_unary(line);
        return NULL;
    }

    return make_const(inttype, 0);
}

struct decl *check_comparison(
    struct decl *left, struct decl *right,
    int is_equality, int line)
{
    if (left == NULL || right == NULL) return NULL;

    struct decl *lt = left->type;
    struct decl *rt = right->type;

    if (lt == NULL || rt == NULL) {
        error_comparable(line);
        return NULL;
    }

    int allowed =
        (lt->typeclass == TYPE_INT &&
         rt->typeclass == TYPE_INT) ||
        (lt->typeclass == TYPE_CHAR &&
         rt->typeclass == TYPE_CHAR);

    if (is_equality) {
        if (lt->typeclass == TYPE_PTR &&
            rt->typeclass == TYPE_PTR) {
            allowed = same_type(lt, rt);
        } else if (
            (lt->typeclass == TYPE_PTR &&
             rt->typeclass == TYPE_NULL) ||
            (lt->typeclass == TYPE_NULL &&
             rt->typeclass == TYPE_PTR)) {
            allowed = 1;
        }
    }

    if (!allowed) {
        error_comparable(line);
        return NULL;
    }

    return make_const(inttype, 0);
}

struct decl *check_incdec(struct decl *operand, int line) {
    if (operand == NULL) return NULL;

    struct decl *type = operand->type;

    if (type == NULL || (type->typeclass !=TYPE_INT && type->typeclass != TYPE_CHAR)) {
        error_unary(line);
        return NULL;
    }

    if (!is_assignable(operand)) {
        error_assignable(line);
        return NULL;
    }

    return make_const(type, 0);
}

struct decl *check_addressof(struct decl *operand, int line)
{ //& 는 lvalue -> rvalue return
    if(operand == NULL) return NULL;

    if(!is_assignable(operand)) {
        error_addressof(line);
        return NULL;
    }

    return make_const(make_ptr(operand->type), 0);
}

struct decl *check_indirection(struct decl *operand, int line)
{ // *는 pointer -> lvalue
    if(operand == NULL) return NULL;
    struct decl *type = operand->type;
    if(type == NULL ||
        type->typeclass != TYPE_PTR) {
            error_indirection(line);
            return NULL;
        }

    return make_var(type->ptrto);
}

struct decl *make_array(struct decl *element_type, int count) {
    struct decl *type = make_type(TYPE_ARRAY);

    type->elementvar = make_var(element_type); // type of elements
    type->num_index = count; // number of elements

    return type;
}

struct decl *check_subscript(
    struct decl *array, struct decl *index, int line)
{
    if (array == NULL || index == NULL) return NULL;

    struct decl *type = array->type;

    if (type == NULL || type->typeclass != TYPE_ARRAY) {
        error_array(line);
        return NULL;
    }

    if (!is_int_value(index)) {
        error_subscript(line);
        return NULL;
    }

    return type->elementvar;
}