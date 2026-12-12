#include "semantic.h"
#include "subc.h"

static struct ste *top = NULL;
static struct scope *scope_top = NULL;
static struct ste *struct_tags = NULL; // struct 이름들만 모음
static struct decl *current_function = NULL;
// static int current_function_registered = 0;
static int loop_depth = 0;
static struct allocation *allocations = NULL;
struct decl *inttype = NULL;
struct decl *chartype = NULL;
struct decl *nulltype = NULL;

void push_scope(void) {
    
    struct scope *s = semantic_alloc(sizeof *s);
    if (s == NULL) fail("cannot allocate scope");

    s->saved_top = top;
    s->prev = scope_top;
    scope_top = s;
}

void pop_scope() {
    struct scope *s = scope_top;
    top = s->saved_top;
    scope_top = s->prev;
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

    struct ste *entry = semantic_alloc(sizeof *entry);
    if (entry == NULL) fail("cannot allocate symbol table entry");

    entry->name = name;
    entry->decl = d;
    entry->prev = top;
    top = entry;

    return 1;
}

struct decl *make_type(TypeClass kind) {

    struct decl *type = semantic_alloc(sizeof *type); //calloc은 0으로 초기화
    if (type == NULL) fail("cannot allocate type decl");

    type->declclass = DECL_TYPE;
    type->typeclass = kind;

    return type;
}

struct decl *make_var(struct decl *type) {

    struct decl *t = semantic_alloc(sizeof *t);
    if (t == NULL) fail("cannot allocate var decl");

    t->declclass = DECL_VAR;
    t->type = type;

    return t;
}

struct decl *make_ptr(struct decl *target) { // PTR의 TYPE

    struct decl *t = semantic_alloc(sizeof *t);
    if (t == NULL) fail("cannot allocate ptr decl");

    t->declclass = DECL_TYPE;
    t->typeclass = TYPE_PTR;
    t->ptrto = target;

    return t;
}

struct decl *make_func(struct decl *returntype) {

    struct decl *f = semantic_alloc(sizeof *f);
    if (f == NULL)
        fail("cannot allocate function decl");

    f->declclass = DECL_FUNC;
    f->returntype = returntype;

    return f;
}

struct decl *make_const(struct decl *type, int value) {

    struct decl *f = semantic_alloc(sizeof *f);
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

static struct ste *find_struct_tag(const char *name)
{ // struct 자체를 찾는 함수
    for (struct ste *p = struct_tags; p != NULL; p = p->prev) {
        if (strcmp(p->name, name) == 0)
            return p;
    }
    return NULL;
}

struct decl *lookup_struct(const char *name, int line) {

    struct ste *tag = find_struct_tag(name);
    if (tag == NULL || tag->decl == NULL) {
        error_incomplete(line);
        return NULL;
    }

    return tag->decl;
}

struct struct_context *begin_struct(const char *name, int line) {
    
    struct struct_context *context = semantic_alloc(sizeof *context);
    if (context == NULL) fail("cannot allocate struct context");

    context->tag = find_struct_tag(name);
    context->is_new = context->tag == NULL;

    if (context->is_new) {

        struct ste *tag = semantic_alloc(sizeof *tag);
        if (tag == NULL) fail("cannot allocate struct tag");

        tag->name = name;
        tag->decl = NULL; //뒤에 struct 들어가서 field 추가할 예정
        tag->prev = struct_tags; // struct_tags에 struct 저장
        struct_tags = tag;

        context->tag = tag;
    } else {
        error_redeclaration(line);
    }

    push_scope();
    return context;
}

static struct ste *pop_member_scope(void) {
    // struct를 나갈 때 field의 ste만 꺼내는 용도

    struct ste *fields = top;
    struct ste *boundary = scope_top->saved_top; // 현재scope의 시작 지점

    if (fields == boundary) fields = NULL;
    else {
        struct ste *last = fields;
        while (last->prev != boundary) last = last->prev;
        last->prev = NULL;
    }

    pop_scope();
    return fields;
}

// static void discard_fields(struct ste *fields) {
    
//     while (fields != NULL) {
//         struct ste *next = fields->prev;
//         struct decl *d = fields->decl;
//         struct decl *type = d->type;

//         if (type->typeclass == TYPE_ARRAY) {
//             struct decl *element = type->elementvar->type;
//             free(type->elementvar);
//             free(type);
//             type = element; // 뒤에서 type가 ptr인지 확인
//         }

//         if (type->typeclass == TYPE_PTR)
//             free(type);

//         free(d);
//         free(fields);
//         fields = next;
//     }
// }

struct decl *end_struct(struct struct_context *context) {

    struct ste *fields = pop_member_scope();
    struct decl *type = context->tag->decl;

    if (context->is_new) {
        type = make_type(TYPE_STRUCT);
        type->fieldlist = fields;
        context->tag->decl = type;
    } 
    // else {
    //     discard_fields(fields);
    // }

    return type;
}

struct decl *check_member(
    struct decl *base, const char *name, int through_pointer, int line)
{
    if (base == NULL) return NULL;

    struct decl *type = base->type;

    if(through_pointer) {
        if (type == NULL || type->typeclass != TYPE_PTR || 
            type->ptrto == NULL || type->ptrto->typeclass != TYPE_STRUCT) {
            error_structp(line);
            return NULL;
        }

        type = type->ptrto;
    } else if (type == NULL || type->typeclass != TYPE_STRUCT) {
        error_struct(line);
        return NULL;
    }

    for (struct ste *p = type->fieldlist; p != NULL; p=p->prev) {
        if(strcmp(p->name, name) == 0) {
            if ( through_pointer || is_assignable(base)) 
                return p->decl; // 위에껀 struct 안의 TYPE_VAR
            
            return make_const(p->decl->type, 0); // 얘는 unassignable 이기에 const
        }
    }

    error_member(line);
    return NULL;
}

void begin_function(
    struct decl *base, int is_pointer, const char *name, int line)
{
    loop_depth = 0;

    struct decl *type = NULL;
    if (base != NULL) type = is_pointer ? make_ptr(base) : base;

    current_function = make_func(type);
    // current_function_registered =
    //     type != NULL && declare(name, current_function, line);
    //declare 에서 알아서 error redeclaration 처리
    if(type != NULL) declare(name, current_function, line);

    push_scope();
}

void save_parameters(void) {

    struct ste *last = NULL;

    // parameter에 있는 것들 꺼내서 formals에 저장
    for (struct ste *p = top; p != scope_top->saved_top; p = p->prev) {
        struct ste *entry = semantic_alloc(sizeof *entry);
        if (entry == NULL) fail("cannot allocate formal parameter");
    
        entry->name = p->name;
        entry->decl = p->decl;
        entry->prev = NULL;
        if (last == NULL) current_function->formals=entry;
        else last->prev = entry;

        last = entry;
    }
}

void end_function(void) {

    pop_scope();

    // if (!current_function_registered) { // 등록할 떄 오류난 함수 정리
    //     struct ste *p = current_function->formals;

    //     while(p != NULL) {
    //         struct ste *next = p->prev;
    //         free(p);
    //         p = next;
    //     }
        
    //     struct decl *type = current_function->returntype;
    //     if (type != NULL && type->typeclass == TYPE_PTR)
    //         free(type);

    //     free(current_function);
    // } // 오류 안 난 함수들은 쓰는 함수들이니깐 프로그램 끝날 때 정리

    current_function = NULL;
    // current_function_registered = 0;
    loop_depth = 0;
}

static int accepts_value(
    const struct decl *target, const struct decl *value)
{ //target은 TYPE
    if(target == NULL || value == NULL || value->type == NULL) return 0;

    if(target->typeclass == TYPE_PTR && 
        value->type->typeclass == TYPE_NULL) return 1; //null ptr

    return same_type(target, value->type);
}

struct argument *make_argument(
    struct decl *value, struct argument *next) {
    
    struct argument *arg = semantic_alloc(sizeof *arg);
    if(arg == NULL) fail("cannot allocate argument");

    arg->value = value;
    arg->next = next;
    return arg;
}

static int arguments_match( // function을 사용할 떄 arg랑 등록된거랑 같은지 확인
    const struct decl *function, const struct argument *args) {

    const struct ste *formal = function->formals;
    
    while(formal != NULL && args != NULL) {
        if(!accepts_value(formal->decl->type, args->value)) return 0;

        formal = formal->prev;
        args = args->next;
    }

    return formal == NULL && args == NULL;
}

struct decl *check_call(
    struct decl *callee, struct argument *args, int line)
{
    int invalid = callee == NULL; //callee나 args 중 null이면 invalid
    for (struct argument *p = args; p != NULL; p = p->next) {
        if (p->value == NULL)
            invalid = 1;
    }

    struct decl *result = NULL;

    if(!invalid) { //정상이면
        if (callee->declclass != DECL_FUNC) {
            error_function(line);
        } else if (!arguments_match(callee, args)) {
            error_arguments(line);
        } else {
            result = make_const(callee->returntype, 0);
        }
    }

    // while(args != NULL) {
    //     struct argument *next = args->next;
    //     free(args);
    //     args = next;
    // }

    return result;
}

void check_return(struct decl *value, int line) {

    if(value == NULL || current_function == NULL ||
        current_function->returntype == NULL)
        return;
    
    if(!accepts_value(current_function->returntype, value)) 
        error_return(line);
}

void enter_loop(void) {
    ++loop_depth;
}

void leave_loop(void) {
    --loop_depth;
}

void check_break(int line) {
    if (loop_depth == 0)
        error_break(line);
}

void check_continue(int line) {
    if (loop_depth == 0)
        error_continue(line);
}

struct allocation {
    void *ptr;
    struct allocation *next;
};

void *semantic_alloc(size_t size) {
    void *ptr = calloc(1, size);
    if (ptr == NULL) fail("cannot allocate semantic object");

    struct allocation *entry = malloc(sizeof *entry);
    if (entry == NULL) {
        free(ptr);
        fail("cannot track semantic allocation");
    }

    entry->ptr = ptr;
    entry->next = allocations;
    allocations = entry;

    return ptr;
}

void semantic_destroy(void) {
    
    while (allocations != NULL) {
        struct allocation *entry = allocations;
        allocations = entry->next;

        free(entry->ptr);
        free(entry);
    }

    top = NULL;
    scope_top = NULL;
    struct_tags = NULL;
    current_function = NULL;
    loop_depth = 0;
    inttype = chartype = nulltype = NULL;
}