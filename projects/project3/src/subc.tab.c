/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 9 "subc.y"

/* Prologue section */
#include "subc.h"
#include "semantic.h"

static void declare_variable(struct decl *base, int is_pointer, 
                            const char *name, int line) 
{
    if (base == NULL) return;

    struct decl *type = is_pointer ? make_ptr(base) : base;
    struct decl *d = make_var(type);

    if (!declare(name, d, line)) {
        free(d);
        if (is_pointer) free(type);
    }
}

static void declare_array(struct decl *base, int is_pointer,
                          const char *name, int count, int line)
{
  if (base == NULL) return;

    struct decl *element = is_pointer ? make_ptr(base) : base;
    struct decl *type = make_array(element, count);
    struct decl *d = make_const(type, 0);

    if (!declare(name, d, line)) {
        free(d);
        free(type->elementvar);
        free(type);

        if (is_pointer) free(element);
    }
}

/* Reuse your completed Project 2 parser and precedence declarations.
 * Add your semantic data types, %type declarations, and actions.
 * No reduction trace is printed in Project 3. */

#line 113 "subc.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "subc.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_STRUCT = 3,                     /* STRUCT  */
  YYSYMBOL_RETURN = 4,                     /* RETURN  */
  YYSYMBOL_SYM_NULL = 5,                   /* SYM_NULL  */
  YYSYMBOL_IF = 6,                         /* IF  */
  YYSYMBOL_ELSE = 7,                       /* ELSE  */
  YYSYMBOL_WHILE = 8,                      /* WHILE  */
  YYSYMBOL_FOR = 9,                        /* FOR  */
  YYSYMBOL_BREAK = 10,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 11,                  /* CONTINUE  */
  YYSYMBOL_LOGICAL_OR = 12,                /* LOGICAL_OR  */
  YYSYMBOL_LOGICAL_AND = 13,               /* LOGICAL_AND  */
  YYSYMBOL_RELOP = 14,                     /* RELOP  */
  YYSYMBOL_EQUOP = 15,                     /* EQUOP  */
  YYSYMBOL_INCOP = 16,                     /* INCOP  */
  YYSYMBOL_DECOP = 17,                     /* DECOP  */
  YYSYMBOL_STRUCTOP = 18,                  /* STRUCTOP  */
  YYSYMBOL_ID = 19,                        /* ID  */
  YYSYMBOL_CHAR_CONST = 20,                /* CHAR_CONST  */
  YYSYMBOL_STRING = 21,                    /* STRING  */
  YYSYMBOL_TYPE = 22,                      /* TYPE  */
  YYSYMBOL_INTEGER_CONST = 23,             /* INTEGER_CONST  */
  YYSYMBOL_IF_WITHOUT_ELSE = 24,           /* IF_WITHOUT_ELSE  */
  YYSYMBOL_25_ = 25,                       /* ','  */
  YYSYMBOL_26_ = 26,                       /* '='  */
  YYSYMBOL_27_ = 27,                       /* '+'  */
  YYSYMBOL_28_ = 28,                       /* '-'  */
  YYSYMBOL_29_ = 29,                       /* '*'  */
  YYSYMBOL_30_ = 30,                       /* '/'  */
  YYSYMBOL_31_ = 31,                       /* '%'  */
  YYSYMBOL_32_ = 32,                       /* '!'  */
  YYSYMBOL_33_ = 33,                       /* '&'  */
  YYSYMBOL_34_ = 34,                       /* '('  */
  YYSYMBOL_35_ = 35,                       /* '['  */
  YYSYMBOL_36_ = 36,                       /* '.'  */
  YYSYMBOL_37_ = 37,                       /* ';'  */
  YYSYMBOL_38_ = 38,                       /* ']'  */
  YYSYMBOL_39_ = 39,                       /* '{'  */
  YYSYMBOL_40_ = 40,                       /* '}'  */
  YYSYMBOL_41_ = 41,                       /* ')'  */
  YYSYMBOL_YYACCEPT = 42,                  /* $accept  */
  YYSYMBOL_program = 43,                   /* program  */
  YYSYMBOL_ext_def_list = 44,              /* ext_def_list  */
  YYSYMBOL_ext_def = 45,                   /* ext_def  */
  YYSYMBOL_type_specifier = 46,            /* type_specifier  */
  YYSYMBOL_struct_specifier = 47,          /* struct_specifier  */
  YYSYMBOL_scope_begin = 48,               /* scope_begin  */
  YYSYMBOL_func_head = 49,                 /* func_head  */
  YYSYMBOL_func_decl = 50,                 /* func_decl  */
  YYSYMBOL_function_body = 51,             /* function_body  */
  YYSYMBOL_pointers = 52,                  /* pointers  */
  YYSYMBOL_param_list = 53,                /* param_list  */
  YYSYMBOL_param_decl = 54,                /* param_decl  */
  YYSYMBOL_def_list = 55,                  /* def_list  */
  YYSYMBOL_def = 56,                       /* def  */
  YYSYMBOL_compound_stmt = 57,             /* compound_stmt  */
  YYSYMBOL_stmt_list = 58,                 /* stmt_list  */
  YYSYMBOL_stmt = 59,                      /* stmt  */
  YYSYMBOL_expr_e = 60,                    /* expr_e  */
  YYSYMBOL_expr = 61,                      /* expr  */
  YYSYMBOL_binary = 62,                    /* binary  */
  YYSYMBOL_unary = 63,                     /* unary  */
  YYSYMBOL_args = 64                       /* args  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   284

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  42
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  23
/* YYNRULES -- Number of rules.  */
#define YYNRULES  75
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  151

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   279


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    32,     2,     2,     2,    31,    33,     2,
      34,    41,    29,    27,    25,    28,    36,    30,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    37,
       2,    26,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    35,     2,    38,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    39,     2,    40,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   106,   106,   110,   111,   116,   119,   121,   122,   126,
     129,   135,   137,   142,   146,   162,   163,   167,   172,   173,
     178,   179,   184,   187,   194,   195,   200,   203,   210,   216,
     217,   221,   222,   223,   224,   225,   226,   227,   228,   229,
     230,   234,   235,   240,   241,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   258,   259,   260,   261,   262,
     266,   267,   268,   269,   270,   271,   272,   273,   274,   275,
     276,   277,   278,   279,   286,   287
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "STRUCT", "RETURN",
  "SYM_NULL", "IF", "ELSE", "WHILE", "FOR", "BREAK", "CONTINUE",
  "LOGICAL_OR", "LOGICAL_AND", "RELOP", "EQUOP", "INCOP", "DECOP",
  "STRUCTOP", "ID", "CHAR_CONST", "STRING", "TYPE", "INTEGER_CONST",
  "IF_WITHOUT_ELSE", "','", "'='", "'+'", "'-'", "'*'", "'/'", "'%'",
  "'!'", "'&'", "'('", "'['", "'.'", "';'", "']'", "'{'", "'}'", "')'",
  "$accept", "program", "ext_def_list", "ext_def", "type_specifier",
  "struct_specifier", "scope_begin", "func_head", "func_decl",
  "function_body", "pointers", "param_list", "param_decl", "def_list",
  "def", "compound_stmt", "stmt_list", "stmt", "expr_e", "expr", "binary",
  "unary", "args", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-120)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -120,    16,     0,  -120,     6,  -120,  -120,    -3,    -2,     8,
       9,    22,  -120,    43,  -120,  -120,    -3,  -120,   -12,  -120,
    -120,  -120,  -120,    45,    44,     0,  -120,     0,  -120,  -120,
      42,  -120,    31,  -120,    -3,  -120,    67,    12,    29,    47,
      55,   188,  -120,    51,    57,    59,    52,    60,   188,   188,
    -120,  -120,  -120,  -120,   188,   188,   188,   188,   188,  -120,
    -120,  -120,  -120,  -120,    61,   212,   197,  -120,    65,    73,
     -14,    66,   188,   188,   188,  -120,  -120,     2,     2,     2,
       2,     2,     2,    40,  -120,  -120,   188,   188,   188,   188,
     188,   188,   188,   188,   188,  -120,  -120,    97,   188,   129,
     188,    98,  -120,  -120,    95,  -120,  -120,    78,    81,    89,
    -120,  -120,     0,   221,     2,   230,   253,   239,    25,    25,
    -120,  -120,  -120,  -120,  -120,  -120,  -120,    28,    90,  -120,
      91,   163,   163,   188,   104,   188,  -120,  -120,    93,   124,
    -120,   102,  -120,  -120,  -120,   163,   188,  -120,    94,   163,
    -120
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,     0,     2,     1,     0,     9,     3,    19,    10,     0,
       0,    12,    18,     0,     7,    15,    19,    10,     0,    20,
      25,     8,    13,     0,     0,     0,    16,    30,    25,    14,
       0,     5,    22,    21,    19,    24,     0,     0,     0,     0,
       0,     0,    73,     0,     0,     0,     0,     0,     0,     0,
      59,    57,    58,    56,     0,     0,     0,     0,     0,    34,
      13,    17,    32,    29,     0,    44,    52,    11,     0,     0,
       0,     0,     0,     0,    42,    39,    40,    64,    65,    60,
      67,    61,    66,     0,    25,    31,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    62,    63,     0,     0,     0,
       0,     0,     6,    23,     0,    26,    33,     0,     0,     0,
      41,    55,    30,    54,    52,    53,    45,    46,    47,    48,
      49,    50,    51,    70,    43,    72,    74,     0,     0,    69,
       0,     0,     0,    42,     0,     0,    71,    68,     0,    35,
      37,     0,    28,    75,    27,     0,    42,    36,     0,     0,
      38
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -120,  -120,  -120,  -120,     3,   138,    82,  -120,  -120,  -120,
     -10,  -120,   122,   -24,  -120,  -120,    39,   -81,  -119,   -41,
     185,   -47,  -120
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,     6,    34,    17,    28,     9,    10,    21,
      13,    18,    19,    27,    35,    62,    36,    63,   109,    64,
      65,    66,   127
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      71,    77,    78,     4,    37,     7,    24,    79,    80,    81,
      82,     4,    16,    25,   141,     4,     3,    83,    95,    96,
      97,   104,     5,   105,    40,    11,    12,   148,    16,    26,
       5,   107,   108,   110,     5,    14,    99,   100,   101,   114,
     114,   114,   114,   114,   114,   114,   114,   114,    20,    15,
     139,   140,    67,   135,    92,    93,    94,   124,   126,   128,
     112,    22,    23,    32,   147,    38,    39,    68,   150,   136,
      69,    41,    42,    43,    70,    44,    45,    46,    47,    29,
      30,   111,    31,    48,    49,    72,    50,    51,    52,    75,
      53,    73,   110,    74,   143,    54,    55,    76,    85,    56,
      57,    58,   102,   106,    59,   110,    60,    61,    41,    42,
      43,   103,    44,    45,    46,    47,   123,   129,   130,   131,
      48,    49,   132,    50,    51,    52,   133,    53,   137,   138,
     144,   145,    54,    55,    42,   149,    56,    57,    58,   146,
       8,    59,    84,    60,   142,    48,    49,    33,    50,    51,
      52,   134,    53,     0,     0,     0,     0,    54,    55,     0,
       0,    56,    57,    58,     0,     0,     0,    41,    42,    43,
     125,    44,    45,    46,    47,     0,     0,     0,     0,    48,
      49,     0,    50,    51,    52,     0,    53,     0,     0,     0,
       0,    54,    55,    42,     0,    56,    57,    58,     0,     0,
      59,     0,    60,     0,    48,    49,     0,    50,    51,    52,
       0,    53,     0,    95,    96,    97,    54,    55,     0,     0,
      56,    57,    58,    98,    86,    87,    88,    89,     0,     0,
       0,    99,   100,   101,    87,    88,    89,     0,     0,    90,
      91,    92,    93,    94,    88,    89,     0,     0,    90,    91,
      92,    93,    94,    88,     0,     0,     0,    90,    91,    92,
      93,    94,     0,     0,     0,     0,    90,    91,    92,    93,
      94,   113,   115,   116,   117,   118,   119,   120,   121,   122,
      90,    91,    92,    93,    94
};

static const yytype_int16 yycheck[] =
{
      41,    48,    49,     3,    28,     2,    16,    54,    55,    56,
      57,     3,     9,    25,   133,     3,     0,    58,    16,    17,
      18,    35,    22,    37,    34,    19,    29,   146,    25,    41,
      22,    72,    73,    74,    22,    37,    34,    35,    36,    86,
      87,    88,    89,    90,    91,    92,    93,    94,    39,    41,
     131,   132,    40,    25,    29,    30,    31,    98,    99,   100,
      84,    39,    19,    19,   145,    23,    35,    38,   149,    41,
      23,     4,     5,     6,    19,     8,     9,    10,    11,    34,
      35,    41,    37,    16,    17,    34,    19,    20,    21,    37,
      23,    34,   133,    34,   135,    28,    29,    37,    37,    32,
      33,    34,    37,    37,    37,   146,    39,    40,     4,     5,
       6,    38,     8,     9,    10,    11,    19,    19,    23,    41,
      16,    17,    41,    19,    20,    21,    37,    23,    38,    38,
      37,     7,    28,    29,     5,    41,    32,    33,    34,    37,
       2,    37,    60,    39,    40,    16,    17,    25,    19,    20,
      21,   112,    23,    -1,    -1,    -1,    -1,    28,    29,    -1,
      -1,    32,    33,    34,    -1,    -1,    -1,     4,     5,     6,
      41,     8,     9,    10,    11,    -1,    -1,    -1,    -1,    16,
      17,    -1,    19,    20,    21,    -1,    23,    -1,    -1,    -1,
      -1,    28,    29,     5,    -1,    32,    33,    34,    -1,    -1,
      37,    -1,    39,    -1,    16,    17,    -1,    19,    20,    21,
      -1,    23,    -1,    16,    17,    18,    28,    29,    -1,    -1,
      32,    33,    34,    26,    12,    13,    14,    15,    -1,    -1,
      -1,    34,    35,    36,    13,    14,    15,    -1,    -1,    27,
      28,    29,    30,    31,    14,    15,    -1,    -1,    27,    28,
      29,    30,    31,    14,    -1,    -1,    -1,    27,    28,    29,
      30,    31,    -1,    -1,    -1,    -1,    27,    28,    29,    30,
      31,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      27,    28,    29,    30,    31
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    43,    44,     0,     3,    22,    45,    46,    47,    49,
      50,    19,    29,    52,    37,    41,    46,    47,    53,    54,
      39,    51,    39,    19,    52,    25,    41,    55,    48,    34,
      35,    37,    19,    54,    46,    56,    58,    55,    23,    35,
      52,     4,     5,     6,     8,     9,    10,    11,    16,    17,
      19,    20,    21,    23,    28,    29,    32,    33,    34,    37,
      39,    40,    57,    59,    61,    62,    63,    40,    38,    23,
      19,    61,    34,    34,    34,    37,    37,    63,    63,    63,
      63,    63,    63,    61,    48,    37,    12,    13,    14,    15,
      27,    28,    29,    30,    31,    16,    17,    18,    26,    34,
      35,    36,    37,    38,    35,    37,    37,    61,    61,    60,
      61,    41,    55,    62,    63,    62,    62,    62,    62,    62,
      62,    62,    62,    19,    61,    41,    61,    64,    61,    19,
      23,    41,    41,    37,    58,    25,    41,    38,    38,    59,
      59,    60,    40,    61,    37,     7,    37,    59,    60,    41,
      59
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    42,    43,    44,    44,    45,    45,    45,    45,    46,
      46,    47,    47,    48,    49,    50,    50,    51,    52,    52,
      53,    53,    54,    54,    55,    55,    56,    56,    57,    58,
      58,    59,    59,    59,    59,    59,    59,    59,    59,    59,
      59,    60,    60,    61,    61,    62,    62,    62,    62,    62,
      62,    62,    62,    62,    62,    63,    63,    63,    63,    63,
      63,    63,    63,    63,    63,    63,    63,    63,    63,    63,
      63,    63,    63,    63,    64,    64
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     4,     7,     2,     2,     1,
       1,     6,     2,     0,     4,     2,     3,     4,     1,     0,
       1,     3,     3,     6,     2,     0,     4,     7,     5,     2,
       0,     2,     1,     3,     1,     5,     7,     5,     9,     2,
       2,     1,     0,     3,     1,     3,     3,     3,     3,     3,
       3,     3,     1,     3,     3,     3,     1,     1,     1,     1,
       2,     2,     2,     2,     2,     2,     2,     2,     4,     3,
       3,     4,     3,     1,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */


/* User initialization code.  */
#line 56 "subc.y"
{ //yyparse()가 파싱을 시작할 때 초기화를 한 번 실행
  semantic_init();
}

#line 1199 "subc.tab.c"

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: ext_def_list  */
#line 106 "subc.y"
                                                           { }
#line 1412 "subc.tab.c"
    break;

  case 3: /* ext_def_list: ext_def_list ext_def  */
#line 110 "subc.y"
                                                          { }
#line 1418 "subc.tab.c"
    break;

  case 4: /* ext_def_list: %empty  */
#line 111 "subc.y"
                                                          { }
#line 1424 "subc.tab.c"
    break;

  case 5: /* ext_def: type_specifier pointers ID ';'  */
#line 116 "subc.y"
                                                          {
        declare_variable((yyvsp[-3].declVal), (yyvsp[-2].intVal), (yyvsp[-1].stringVal), (yylsp[-1]).first_line);
    }
#line 1432 "subc.tab.c"
    break;

  case 6: /* ext_def: type_specifier pointers ID '[' INTEGER_CONST ']' ';'  */
#line 119 "subc.y"
                                                          { 
    declare_array((yyvsp[-6].declVal), (yyvsp[-5].intVal), (yyvsp[-4].stringVal), (yyvsp[-2].intVal), (yylsp[-4]).first_line); }
#line 1439 "subc.tab.c"
    break;

  case 7: /* ext_def: struct_specifier ';'  */
#line 121 "subc.y"
                                                          { }
#line 1445 "subc.tab.c"
    break;

  case 8: /* ext_def: func_decl function_body  */
#line 122 "subc.y"
                                                          { }
#line 1451 "subc.tab.c"
    break;

  case 9: /* type_specifier: TYPE  */
#line 126 "subc.y"
             {
    (yyval.declVal) = strcmp((yyvsp[0].stringVal), "int") == 0 ? inttype : chartype;
  }
#line 1459 "subc.tab.c"
    break;

  case 10: /* type_specifier: struct_specifier  */
#line 129 "subc.y"
                        {
    (yyval.declVal) = NULL;
  }
#line 1467 "subc.tab.c"
    break;

  case 11: /* struct_specifier: STRUCT ID '{' scope_begin def_list '}'  */
#line 136 "subc.y"
    { pop_scope(); }
#line 1473 "subc.tab.c"
    break;

  case 12: /* struct_specifier: STRUCT ID  */
#line 138 "subc.y"
    { }
#line 1479 "subc.tab.c"
    break;

  case 13: /* scope_begin: %empty  */
#line 142 "subc.y"
           { push_scope(); }
#line 1485 "subc.tab.c"
    break;

  case 14: /* func_head: type_specifier pointers ID '('  */
#line 146 "subc.y"
                                   {

    if ((yyvsp[-3].declVal) != NULL) {
      struct decl *ret = (yyvsp[-2].intVal) ? make_ptr((yyvsp[-3].declVal)) : (yyvsp[-3].declVal);
      struct decl *f = make_func(ret);

      if (!declare((yyvsp[-1].stringVal), f, (yylsp[-1]).first_line)) {
        free(f);
        if ((yyvsp[-2].intVal)) free(ret);
      }
    }

    push_scope();
  }
#line 1504 "subc.tab.c"
    break;

  case 15: /* func_decl: func_head ')'  */
#line 162 "subc.y"
                                     { }
#line 1510 "subc.tab.c"
    break;

  case 16: /* func_decl: func_head param_list ')'  */
#line 163 "subc.y"
                                     { }
#line 1516 "subc.tab.c"
    break;

  case 17: /* function_body: '{' def_list stmt_list '}'  */
#line 168 "subc.y"
    { pop_scope(); }
#line 1522 "subc.tab.c"
    break;

  case 18: /* pointers: '*'  */
#line 172 "subc.y"
             { (yyval.intVal) = 1;}
#line 1528 "subc.tab.c"
    break;

  case 19: /* pointers: %empty  */
#line 173 "subc.y"
             { (yyval.intVal) = 0;}
#line 1534 "subc.tab.c"
    break;

  case 20: /* param_list: param_decl  */
#line 178 "subc.y"
                                                          { }
#line 1540 "subc.tab.c"
    break;

  case 21: /* param_list: param_list ',' param_decl  */
#line 179 "subc.y"
                                                          { }
#line 1546 "subc.tab.c"
    break;

  case 22: /* param_decl: type_specifier pointers ID  */
#line 184 "subc.y"
                                                          {
    declare_variable((yyvsp[-2].declVal), (yyvsp[-1].intVal), (yyvsp[0].stringVal), (yylsp[0]).first_line);
   }
#line 1554 "subc.tab.c"
    break;

  case 23: /* param_decl: type_specifier pointers ID '[' INTEGER_CONST ']'  */
#line 187 "subc.y"
                                                          {
    declare_array((yyvsp[-5].declVal), (yyvsp[-4].intVal), (yyvsp[-3].stringVal), (yyvsp[-1].intVal), (yylsp[-3]).first_line);
   }
#line 1562 "subc.tab.c"
    break;

  case 24: /* def_list: def_list def  */
#line 194 "subc.y"
                                                          { }
#line 1568 "subc.tab.c"
    break;

  case 25: /* def_list: %empty  */
#line 195 "subc.y"
                                                          { }
#line 1574 "subc.tab.c"
    break;

  case 26: /* def: type_specifier pointers ID ';'  */
#line 200 "subc.y"
                                                          { 
    declare_variable((yyvsp[-3].declVal), (yyvsp[-2].intVal), (yyvsp[-1].stringVal), (yylsp[-1]).first_line); 
    }
#line 1582 "subc.tab.c"
    break;

  case 27: /* def: type_specifier pointers ID '[' INTEGER_CONST ']' ';'  */
#line 203 "subc.y"
                                                          {
    declare_array((yyvsp[-6].declVal), (yyvsp[-5].intVal), (yyvsp[-4].stringVal), (yyvsp[-2].intVal), (yylsp[-4]).first_line);
   }
#line 1590 "subc.tab.c"
    break;

  case 28: /* compound_stmt: '{' scope_begin def_list stmt_list '}'  */
#line 210 "subc.y"
                                                        {
    pop_scope();
   }
#line 1598 "subc.tab.c"
    break;

  case 29: /* stmt_list: stmt_list stmt  */
#line 216 "subc.y"
                                                          { }
#line 1604 "subc.tab.c"
    break;

  case 30: /* stmt_list: %empty  */
#line 217 "subc.y"
                                                          { }
#line 1610 "subc.tab.c"
    break;

  case 31: /* stmt: expr ';'  */
#line 221 "subc.y"
                                                          { }
#line 1616 "subc.tab.c"
    break;

  case 32: /* stmt: compound_stmt  */
#line 222 "subc.y"
                                                          { }
#line 1622 "subc.tab.c"
    break;

  case 33: /* stmt: RETURN expr ';'  */
#line 223 "subc.y"
                                                          { }
#line 1628 "subc.tab.c"
    break;

  case 34: /* stmt: ';'  */
#line 224 "subc.y"
                                                          { }
#line 1634 "subc.tab.c"
    break;

  case 35: /* stmt: IF '(' expr ')' stmt  */
#line 225 "subc.y"
                                                          { }
#line 1640 "subc.tab.c"
    break;

  case 36: /* stmt: IF '(' expr ')' stmt ELSE stmt  */
#line 226 "subc.y"
                                                          { }
#line 1646 "subc.tab.c"
    break;

  case 37: /* stmt: WHILE '(' expr ')' stmt  */
#line 227 "subc.y"
                                                          { }
#line 1652 "subc.tab.c"
    break;

  case 38: /* stmt: FOR '(' expr_e ';' expr_e ';' expr_e ')' stmt  */
#line 228 "subc.y"
                                                          { }
#line 1658 "subc.tab.c"
    break;

  case 39: /* stmt: BREAK ';'  */
#line 229 "subc.y"
                                                          { }
#line 1664 "subc.tab.c"
    break;

  case 40: /* stmt: CONTINUE ';'  */
#line 230 "subc.y"
                                                          { }
#line 1670 "subc.tab.c"
    break;

  case 41: /* expr_e: expr  */
#line 234 "subc.y"
                { (yyval.declVal) = (yyvsp[0].declVal);}
#line 1676 "subc.tab.c"
    break;

  case 42: /* expr_e: %empty  */
#line 235 "subc.y"
                { (yyval.declVal) = NULL; }
#line 1682 "subc.tab.c"
    break;

  case 43: /* expr: unary '=' expr  */
#line 240 "subc.y"
                      { (yyval.declVal) = check_assignment((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line);}
#line 1688 "subc.tab.c"
    break;

  case 44: /* expr: binary  */
#line 241 "subc.y"
                      { (yyval.declVal) = (yyvsp[0].declVal); }
#line 1694 "subc.tab.c"
    break;

  case 45: /* binary: binary RELOP binary  */
#line 245 "subc.y"
                              { (yyval.declVal) = check_comparison((yyvsp[-2].declVal), (yyvsp[0].declVal), 0, (yylsp[-1]).first_line); }
#line 1700 "subc.tab.c"
    break;

  case 46: /* binary: binary EQUOP binary  */
#line 246 "subc.y"
                              { (yyval.declVal) = check_comparison((yyvsp[-2].declVal), (yyvsp[0].declVal), 1, (yylsp[-1]).first_line); }
#line 1706 "subc.tab.c"
    break;

  case 47: /* binary: binary '+' binary  */
#line 247 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1712 "subc.tab.c"
    break;

  case 48: /* binary: binary '-' binary  */
#line 248 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1718 "subc.tab.c"
    break;

  case 49: /* binary: binary '*' binary  */
#line 249 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1724 "subc.tab.c"
    break;

  case 50: /* binary: binary '/' binary  */
#line 250 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1730 "subc.tab.c"
    break;

  case 51: /* binary: binary '%' binary  */
#line 251 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1736 "subc.tab.c"
    break;

  case 52: /* binary: unary  */
#line 252 "subc.y"
                              { (yyval.declVal) = (yyvsp[0].declVal); }
#line 1742 "subc.tab.c"
    break;

  case 53: /* binary: binary LOGICAL_AND binary  */
#line 253 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1748 "subc.tab.c"
    break;

  case 54: /* binary: binary LOGICAL_OR binary  */
#line 254 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1754 "subc.tab.c"
    break;

  case 55: /* unary: '(' expr ')'  */
#line 258 "subc.y"
                   { (yyval.declVal) = (yyvsp[-1].declVal); }
#line 1760 "subc.tab.c"
    break;

  case 56: /* unary: INTEGER_CONST  */
#line 259 "subc.y"
                   { (yyval.declVal) = make_const(inttype, (yyvsp[0].intVal));}
#line 1766 "subc.tab.c"
    break;

  case 57: /* unary: CHAR_CONST  */
#line 260 "subc.y"
                   { (yyval.declVal) = make_const(chartype, 0);}
#line 1772 "subc.tab.c"
    break;

  case 58: /* unary: STRING  */
#line 261 "subc.y"
                   { (yyval.declVal) = make_const(make_ptr(chartype), 0);}
#line 1778 "subc.tab.c"
    break;

  case 59: /* unary: ID  */
#line 262 "subc.y"
                                                          {
    (yyval.declVal) = lookup((yyvsp[0].stringVal));
    if (lookup((yyvsp[0].stringVal)) == NULL) error_undeclared((yylsp[0]).first_line);
  }
#line 1787 "subc.tab.c"
    break;

  case 60: /* unary: '-' unary  */
#line 266 "subc.y"
                                      { (yyval.declVal) = check_int_unary((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1793 "subc.tab.c"
    break;

  case 61: /* unary: '!' unary  */
#line 267 "subc.y"
                                        { (yyval.declVal) = check_int_unary((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1799 "subc.tab.c"
    break;

  case 62: /* unary: unary INCOP  */
#line 268 "subc.y"
                                        { (yyval.declVal) = check_incdec((yyvsp[-1].declVal), (yylsp[0]).first_line); }
#line 1805 "subc.tab.c"
    break;

  case 63: /* unary: unary DECOP  */
#line 269 "subc.y"
                                        { (yyval.declVal) = check_incdec((yyvsp[-1].declVal), (yylsp[0]).first_line); }
#line 1811 "subc.tab.c"
    break;

  case 64: /* unary: INCOP unary  */
#line 270 "subc.y"
                                         { (yyval.declVal) = check_incdec((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1817 "subc.tab.c"
    break;

  case 65: /* unary: DECOP unary  */
#line 271 "subc.y"
                                         { (yyval.declVal) = check_incdec((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1823 "subc.tab.c"
    break;

  case 66: /* unary: '&' unary  */
#line 272 "subc.y"
                                        { (yyval.declVal) = check_addressof((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1829 "subc.tab.c"
    break;

  case 67: /* unary: '*' unary  */
#line 273 "subc.y"
                                         { (yyval.declVal) = check_indirection((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1835 "subc.tab.c"
    break;

  case 68: /* unary: unary '[' expr ']'  */
#line 274 "subc.y"
                                        { (yyval.declVal) = check_subscript((yyvsp[-3].declVal), (yyvsp[-1].declVal), (yylsp[-2]).first_line); }
#line 1841 "subc.tab.c"
    break;

  case 69: /* unary: unary '.' ID  */
#line 275 "subc.y"
                                        { (yyval.declVal) = NULL; }
#line 1847 "subc.tab.c"
    break;

  case 70: /* unary: unary STRUCTOP ID  */
#line 276 "subc.y"
                                        { (yyval.declVal) = NULL; }
#line 1853 "subc.tab.c"
    break;

  case 71: /* unary: unary '(' args ')'  */
#line 277 "subc.y"
                                        { (yyval.declVal) = NULL; }
#line 1859 "subc.tab.c"
    break;

  case 72: /* unary: unary '(' ')'  */
#line 278 "subc.y"
                                        { (yyval.declVal) = NULL; }
#line 1865 "subc.tab.c"
    break;

  case 73: /* unary: SYM_NULL  */
#line 279 "subc.y"
               {
     (yyval.declVal) = make_const(nulltype, 0);
    }
#line 1873 "subc.tab.c"
    break;

  case 74: /* args: expr  */
#line 286 "subc.y"
                                                          { }
#line 1879 "subc.tab.c"
    break;

  case 75: /* args: args ',' expr  */
#line 287 "subc.y"
                                                          { }
#line 1885 "subc.tab.c"
    break;


#line 1889 "subc.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 290 "subc.y"

