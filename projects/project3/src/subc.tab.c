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

#line 116 "subc.tab.c"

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
  YYSYMBOL_struct_head = 47,               /* struct_head  */
  YYSYMBOL_struct_specifier = 48,          /* struct_specifier  */
  YYSYMBOL_scope_begin = 49,               /* scope_begin  */
  YYSYMBOL_loop_begin = 50,                /* loop_begin  */
  YYSYMBOL_func_head = 51,                 /* func_head  */
  YYSYMBOL_func_decl = 52,                 /* func_decl  */
  YYSYMBOL_function_body = 53,             /* function_body  */
  YYSYMBOL_pointers = 54,                  /* pointers  */
  YYSYMBOL_param_list = 55,                /* param_list  */
  YYSYMBOL_param_decl = 56,                /* param_decl  */
  YYSYMBOL_def_list = 57,                  /* def_list  */
  YYSYMBOL_def = 58,                       /* def  */
  YYSYMBOL_compound_stmt = 59,             /* compound_stmt  */
  YYSYMBOL_stmt_list = 60,                 /* stmt_list  */
  YYSYMBOL_stmt = 61,                      /* stmt  */
  YYSYMBOL_expr_e = 62,                    /* expr_e  */
  YYSYMBOL_expr = 63,                      /* expr  */
  YYSYMBOL_binary = 64,                    /* binary  */
  YYSYMBOL_unary = 65,                     /* unary  */
  YYSYMBOL_args = 66                       /* args  */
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
#define YYLAST   267

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  42
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  77
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  153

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
       0,   113,   113,   117,   118,   123,   126,   128,   129,   133,
     136,   142,   147,   149,   154,   158,   163,   168,   169,   173,
     178,   179,   184,   185,   190,   193,   200,   201,   206,   209,
     216,   222,   223,   227,   228,   229,   230,   231,   232,   233,
     237,   241,   245,   252,   253,   258,   259,   263,   264,   265,
     266,   267,   268,   269,   270,   271,   272,   276,   277,   278,
     279,   280,   284,   285,   286,   287,   288,   289,   290,   291,
     292,   293,   294,   295,   296,   297,   304,   306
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
  "struct_head", "struct_specifier", "scope_begin", "loop_begin",
  "func_head", "func_decl", "function_body", "pointers", "param_list",
  "param_decl", "def_list", "def", "compound_stmt", "stmt_list", "stmt",
  "expr_e", "expr", "binary", "unary", "args", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-126)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -126,    13,    16,  -126,     6,  -126,  -126,     1,  -126,    17,
      12,    11,    34,  -126,    37,    15,  -126,  -126,     1,  -126,
     -13,  -126,  -126,  -126,  -126,    29,  -126,     1,  -126,    62,
      16,  -126,    16,  -126,    61,  -126,    73,    67,  -126,    66,
      58,    53,    74,   187,  -126,    76,    81,    82,    64,    80,
     187,   187,  -126,  -126,  -126,  -126,   187,   187,   187,   187,
     187,  -126,  -126,  -126,  -126,  -126,    84,   199,   -12,    88,
      95,  -126,    89,    91,   187,   187,   187,  -126,  -126,    44,
      44,    44,    44,    44,    44,    93,  -126,  -126,   187,   187,
     187,   187,   187,   187,   187,   187,   187,  -126,  -126,   110,
     187,   128,   187,   111,  -126,   100,  -126,  -126,    98,   105,
     104,  -126,  -126,    16,   209,    44,   217,   222,   227,    38,
      38,  -126,  -126,  -126,  -126,  -126,  -126,  -126,    10,   112,
    -126,   115,   162,  -126,   187,   103,   187,  -126,  -126,  -126,
     146,   162,   117,  -126,  -126,   162,  -126,   187,  -126,   114,
    -126,   162,  -126
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,     0,     2,     1,     0,     9,     3,    21,    27,    10,
       0,     0,    13,    20,     0,     0,     7,    17,    21,    10,
       0,    22,    27,     8,    11,     0,    12,    21,    26,     0,
       0,    18,    32,    16,     0,     5,     0,    24,    23,     0,
       0,     0,     0,     0,    75,     0,     0,     0,     0,     0,
       0,     0,    61,    59,    60,    58,     0,     0,     0,     0,
       0,    36,    14,    19,    34,    31,     0,    46,    54,     0,
       0,    28,     0,     0,     0,     0,    44,    41,    42,    66,
      67,    62,    69,    63,    68,     0,    27,    33,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    64,    65,     0,
       0,     0,     0,     0,     6,     0,    25,    35,     0,     0,
       0,    43,    57,    32,    56,    54,    55,    47,    48,    49,
      50,    51,    52,    53,    72,    45,    74,    76,     0,     0,
      71,     0,     0,    15,    44,     0,     0,    73,    70,    29,
      37,     0,     0,    30,    77,     0,    39,    44,    38,     0,
      15,     0,    40
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -126,  -126,  -126,  -126,    19,  -126,   156,  -126,    14,  -126,
    -126,  -126,     9,  -126,   129,   -21,  -126,  -126,    50,  -125,
     -95,   -43,   171,   -48,  -126
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     6,    27,     8,    19,    86,   141,    10,
      11,    23,    14,    20,    21,    15,    28,    64,    39,    65,
     110,    66,    67,    68,   128
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      73,    32,    79,    80,    97,    98,    99,   140,    81,    82,
      83,    84,    30,     3,   100,     4,   146,    85,     4,     4,
     148,     7,   101,   102,   103,    12,   152,    29,    31,    18,
      13,   108,   109,   111,     5,   136,    36,     5,     5,   142,
     115,   115,   115,   115,   115,   115,   115,   115,   115,    18,
      22,   137,   149,    17,    16,    26,    25,   125,   127,   129,
      97,    98,    99,    33,    34,   113,    35,    94,    95,    96,
      43,    44,    45,    24,    46,    47,    48,    49,   101,   102,
     103,    37,    50,    51,    40,    52,    53,    54,    70,    55,
      71,   111,    41,   144,    56,    57,    69,    72,    58,    59,
      60,    77,    42,    61,   111,    62,    63,    43,    44,    45,
      74,    46,    47,    48,    49,    75,    76,    78,   105,    50,
      51,    87,    52,    53,    54,   104,    55,   106,   107,   124,
     130,    56,    57,    44,   112,    58,    59,    60,   131,   132,
      61,   134,    62,   143,    50,    51,   133,    52,    53,    54,
     138,    55,   139,   145,   147,   150,    56,    57,     9,    38,
      58,    59,    60,   135,   151,     0,    43,    44,    45,   126,
      46,    47,    48,    49,     0,     0,     0,     0,    50,    51,
       0,    52,    53,    54,     0,    55,     0,     0,     0,     0,
      56,    57,    44,     0,    58,    59,    60,     0,     0,    61,
       0,    62,     0,    50,    51,     0,    52,    53,    54,     0,
      55,    88,    89,    90,    91,    56,    57,     0,     0,    58,
      59,    60,    89,    90,    91,     0,    92,    93,    94,    95,
      96,    90,    91,     0,     0,     0,    92,    93,    94,    95,
      96,    90,     0,     0,    92,    93,    94,    95,    96,    92,
      93,    94,    95,    96,    92,    93,    94,    95,    96,   114,
     116,   117,   118,   119,   120,   121,   122,   123
};

static const yytype_int16 yycheck[] =
{
      43,    22,    50,    51,    16,    17,    18,   132,    56,    57,
      58,    59,    25,     0,    26,     3,   141,    60,     3,     3,
     145,     2,    34,    35,    36,    19,   151,    18,    41,    10,
      29,    74,    75,    76,    22,    25,    27,    22,    22,   134,
      88,    89,    90,    91,    92,    93,    94,    95,    96,    30,
      39,    41,   147,    41,    37,    40,    19,   100,   101,   102,
      16,    17,    18,    34,    35,    86,    37,    29,    30,    31,
       4,     5,     6,    39,     8,     9,    10,    11,    34,    35,
      36,    19,    16,    17,    23,    19,    20,    21,    35,    23,
      37,   134,    19,   136,    28,    29,    38,    23,    32,    33,
      34,    37,    35,    37,   147,    39,    40,     4,     5,     6,
      34,     8,     9,    10,    11,    34,    34,    37,    23,    16,
      17,    37,    19,    20,    21,    37,    23,    38,    37,    19,
      19,    28,    29,     5,    41,    32,    33,    34,    38,    41,
      37,    37,    39,    40,    16,    17,    41,    19,    20,    21,
      38,    23,    37,     7,    37,    41,    28,    29,     2,    30,
      32,    33,    34,   113,   150,    -1,     4,     5,     6,    41,
       8,     9,    10,    11,    -1,    -1,    -1,    -1,    16,    17,
      -1,    19,    20,    21,    -1,    23,    -1,    -1,    -1,    -1,
      28,    29,     5,    -1,    32,    33,    34,    -1,    -1,    37,
      -1,    39,    -1,    16,    17,    -1,    19,    20,    21,    -1,
      23,    12,    13,    14,    15,    28,    29,    -1,    -1,    32,
      33,    34,    13,    14,    15,    -1,    27,    28,    29,    30,
      31,    14,    15,    -1,    -1,    -1,    27,    28,    29,    30,
      31,    14,    -1,    -1,    27,    28,    29,    30,    31,    27,
      28,    29,    30,    31,    27,    28,    29,    30,    31,    88,
      89,    90,    91,    92,    93,    94,    95,    96
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    43,    44,     0,     3,    22,    45,    46,    47,    48,
      51,    52,    19,    29,    54,    57,    37,    41,    46,    48,
      55,    56,    39,    53,    39,    19,    40,    46,    58,    54,
      25,    41,    57,    34,    35,    37,    54,    19,    56,    60,
      23,    19,    35,     4,     5,     6,     8,     9,    10,    11,
      16,    17,    19,    20,    21,    23,    28,    29,    32,    33,
      34,    37,    39,    40,    59,    61,    63,    64,    65,    38,
      35,    37,    23,    63,    34,    34,    34,    37,    37,    65,
      65,    65,    65,    65,    65,    63,    49,    37,    12,    13,
      14,    15,    27,    28,    29,    30,    31,    16,    17,    18,
      26,    34,    35,    36,    37,    23,    38,    37,    63,    63,
      62,    63,    41,    57,    64,    65,    64,    64,    64,    64,
      64,    64,    64,    64,    19,    63,    41,    63,    66,    63,
      19,    38,    41,    41,    37,    60,    25,    41,    38,    37,
      61,    50,    62,    40,    63,     7,    61,    37,    61,    62,
      41,    50,    61
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    42,    43,    44,    44,    45,    45,    45,    45,    46,
      46,    47,    48,    48,    49,    50,    51,    52,    52,    53,
      54,    54,    55,    55,    56,    56,    57,    57,    58,    58,
      59,    60,    60,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    62,    62,    63,    63,    64,    64,    64,
      64,    64,    64,    64,    64,    64,    64,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    66,    66
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     4,     7,     2,     2,     1,
       1,     3,     3,     2,     0,     0,     4,     2,     3,     4,
       1,     0,     1,     3,     3,     6,     2,     0,     4,     7,
       5,     2,     0,     2,     1,     3,     1,     5,     7,     6,
      10,     2,     2,     1,     0,     3,     1,     3,     3,     3,
       3,     3,     3,     3,     1,     3,     3,     3,     1,     1,
       1,     1,     2,     2,     2,     2,     2,     2,     2,     2,
       4,     3,     3,     4,     3,     1,     1,     3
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
#line 59 "subc.y"
{ //yyparse()가 파싱을 시작할 때 초기화를 한 번 실행
  semantic_init();
}

#line 1200 "subc.tab.c"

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
#line 113 "subc.y"
                            { semantic_destroy(); }
#line 1413 "subc.tab.c"
    break;

  case 3: /* ext_def_list: ext_def_list ext_def  */
#line 117 "subc.y"
                                                          { }
#line 1419 "subc.tab.c"
    break;

  case 4: /* ext_def_list: %empty  */
#line 118 "subc.y"
                                                          { }
#line 1425 "subc.tab.c"
    break;

  case 5: /* ext_def: type_specifier pointers ID ';'  */
#line 123 "subc.y"
                                                          {
        declare_variable((yyvsp[-3].declVal), (yyvsp[-2].intVal), (yyvsp[-1].stringVal), (yylsp[-1]).first_line);
    }
#line 1433 "subc.tab.c"
    break;

  case 6: /* ext_def: type_specifier pointers ID '[' INTEGER_CONST ']' ';'  */
#line 126 "subc.y"
                                                          { 
    declare_array((yyvsp[-6].declVal), (yyvsp[-5].intVal), (yyvsp[-4].stringVal), (yyvsp[-2].intVal), (yylsp[-4]).first_line); }
#line 1440 "subc.tab.c"
    break;

  case 7: /* ext_def: struct_specifier ';'  */
#line 128 "subc.y"
                                                          { }
#line 1446 "subc.tab.c"
    break;

  case 8: /* ext_def: func_decl function_body  */
#line 129 "subc.y"
                                                          { }
#line 1452 "subc.tab.c"
    break;

  case 9: /* type_specifier: TYPE  */
#line 133 "subc.y"
             {
    (yyval.declVal) = strcmp((yyvsp[0].stringVal), "int") == 0 ? inttype : chartype;
  }
#line 1460 "subc.tab.c"
    break;

  case 10: /* type_specifier: struct_specifier  */
#line 136 "subc.y"
                        {
    (yyval.declVal) = (yyvsp[0].declVal);
  }
#line 1468 "subc.tab.c"
    break;

  case 11: /* struct_head: STRUCT ID '{'  */
#line 143 "subc.y"
    { (yyval.structVal) = begin_struct((yyvsp[-1].stringVal), (yylsp[-1]).first_line); }
#line 1474 "subc.tab.c"
    break;

  case 12: /* struct_specifier: struct_head def_list '}'  */
#line 148 "subc.y"
    { (yyval.declVal) = end_struct((yyvsp[-2].structVal)); }
#line 1480 "subc.tab.c"
    break;

  case 13: /* struct_specifier: STRUCT ID  */
#line 150 "subc.y"
    { (yyval.declVal) = lookup_struct((yyvsp[0].stringVal), (yylsp[0]).first_line); }
#line 1486 "subc.tab.c"
    break;

  case 14: /* scope_begin: %empty  */
#line 154 "subc.y"
           { push_scope(); }
#line 1492 "subc.tab.c"
    break;

  case 15: /* loop_begin: %empty  */
#line 159 "subc.y"
    { enter_loop(); }
#line 1498 "subc.tab.c"
    break;

  case 16: /* func_head: type_specifier pointers ID '('  */
#line 163 "subc.y"
                                   {
    begin_function((yyvsp[-3].declVal), (yyvsp[-2].intVal), (yyvsp[-1].stringVal), (yylsp[-1]).first_line);
  }
#line 1506 "subc.tab.c"
    break;

  case 17: /* func_decl: func_head ')'  */
#line 168 "subc.y"
                                     { save_parameters(); }
#line 1512 "subc.tab.c"
    break;

  case 18: /* func_decl: func_head param_list ')'  */
#line 169 "subc.y"
                                     { save_parameters(); }
#line 1518 "subc.tab.c"
    break;

  case 19: /* function_body: '{' def_list stmt_list '}'  */
#line 174 "subc.y"
    { end_function(); }
#line 1524 "subc.tab.c"
    break;

  case 20: /* pointers: '*'  */
#line 178 "subc.y"
             { (yyval.intVal) = 1;}
#line 1530 "subc.tab.c"
    break;

  case 21: /* pointers: %empty  */
#line 179 "subc.y"
             { (yyval.intVal) = 0;}
#line 1536 "subc.tab.c"
    break;

  case 22: /* param_list: param_decl  */
#line 184 "subc.y"
                                                          { }
#line 1542 "subc.tab.c"
    break;

  case 23: /* param_list: param_list ',' param_decl  */
#line 185 "subc.y"
                                                          { }
#line 1548 "subc.tab.c"
    break;

  case 24: /* param_decl: type_specifier pointers ID  */
#line 190 "subc.y"
                                                          {
    declare_variable((yyvsp[-2].declVal), (yyvsp[-1].intVal), (yyvsp[0].stringVal), (yylsp[0]).first_line);
   }
#line 1556 "subc.tab.c"
    break;

  case 25: /* param_decl: type_specifier pointers ID '[' INTEGER_CONST ']'  */
#line 193 "subc.y"
                                                          {
    declare_array((yyvsp[-5].declVal), (yyvsp[-4].intVal), (yyvsp[-3].stringVal), (yyvsp[-1].intVal), (yylsp[-3]).first_line);
   }
#line 1564 "subc.tab.c"
    break;

  case 26: /* def_list: def_list def  */
#line 200 "subc.y"
                                                          { }
#line 1570 "subc.tab.c"
    break;

  case 27: /* def_list: %empty  */
#line 201 "subc.y"
                                                          { }
#line 1576 "subc.tab.c"
    break;

  case 28: /* def: type_specifier pointers ID ';'  */
#line 206 "subc.y"
                                                          { 
    declare_variable((yyvsp[-3].declVal), (yyvsp[-2].intVal), (yyvsp[-1].stringVal), (yylsp[-1]).first_line); 
    }
#line 1584 "subc.tab.c"
    break;

  case 29: /* def: type_specifier pointers ID '[' INTEGER_CONST ']' ';'  */
#line 209 "subc.y"
                                                          {
    declare_array((yyvsp[-6].declVal), (yyvsp[-5].intVal), (yyvsp[-4].stringVal), (yyvsp[-2].intVal), (yylsp[-4]).first_line);
   }
#line 1592 "subc.tab.c"
    break;

  case 30: /* compound_stmt: '{' scope_begin def_list stmt_list '}'  */
#line 216 "subc.y"
                                                        {
    pop_scope();
   }
#line 1600 "subc.tab.c"
    break;

  case 31: /* stmt_list: stmt_list stmt  */
#line 222 "subc.y"
                                                          { }
#line 1606 "subc.tab.c"
    break;

  case 32: /* stmt_list: %empty  */
#line 223 "subc.y"
                                                          { }
#line 1612 "subc.tab.c"
    break;

  case 33: /* stmt: expr ';'  */
#line 227 "subc.y"
                                                          { }
#line 1618 "subc.tab.c"
    break;

  case 34: /* stmt: compound_stmt  */
#line 228 "subc.y"
                                                          { }
#line 1624 "subc.tab.c"
    break;

  case 35: /* stmt: RETURN expr ';'  */
#line 229 "subc.y"
                       { check_return((yyvsp[-1].declVal), (yylsp[-2]).first_line);}
#line 1630 "subc.tab.c"
    break;

  case 36: /* stmt: ';'  */
#line 230 "subc.y"
                                                          { }
#line 1636 "subc.tab.c"
    break;

  case 37: /* stmt: IF '(' expr ')' stmt  */
#line 231 "subc.y"
                                                          { }
#line 1642 "subc.tab.c"
    break;

  case 38: /* stmt: IF '(' expr ')' stmt ELSE stmt  */
#line 232 "subc.y"
                                                          { }
#line 1648 "subc.tab.c"
    break;

  case 39: /* stmt: WHILE '(' expr ')' loop_begin stmt  */
#line 234 "subc.y"
    {
        leave_loop();
    }
#line 1656 "subc.tab.c"
    break;

  case 40: /* stmt: FOR '(' expr_e ';' expr_e ';' expr_e ')' loop_begin stmt  */
#line 238 "subc.y"
    {
        leave_loop();
    }
#line 1664 "subc.tab.c"
    break;

  case 41: /* stmt: BREAK ';'  */
#line 242 "subc.y"
    {
        check_break((yylsp[-1]).first_line);
    }
#line 1672 "subc.tab.c"
    break;

  case 42: /* stmt: CONTINUE ';'  */
#line 246 "subc.y"
    {
        check_continue((yylsp[-1]).first_line);
    }
#line 1680 "subc.tab.c"
    break;

  case 43: /* expr_e: expr  */
#line 252 "subc.y"
                { (yyval.declVal) = (yyvsp[0].declVal);}
#line 1686 "subc.tab.c"
    break;

  case 44: /* expr_e: %empty  */
#line 253 "subc.y"
                { (yyval.declVal) = NULL; }
#line 1692 "subc.tab.c"
    break;

  case 45: /* expr: unary '=' expr  */
#line 258 "subc.y"
                      { (yyval.declVal) = check_assignment((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line);}
#line 1698 "subc.tab.c"
    break;

  case 46: /* expr: binary  */
#line 259 "subc.y"
                      { (yyval.declVal) = (yyvsp[0].declVal); }
#line 1704 "subc.tab.c"
    break;

  case 47: /* binary: binary RELOP binary  */
#line 263 "subc.y"
                              { (yyval.declVal) = check_comparison((yyvsp[-2].declVal), (yyvsp[0].declVal), 0, (yylsp[-1]).first_line); }
#line 1710 "subc.tab.c"
    break;

  case 48: /* binary: binary EQUOP binary  */
#line 264 "subc.y"
                              { (yyval.declVal) = check_comparison((yyvsp[-2].declVal), (yyvsp[0].declVal), 1, (yylsp[-1]).first_line); }
#line 1716 "subc.tab.c"
    break;

  case 49: /* binary: binary '+' binary  */
#line 265 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1722 "subc.tab.c"
    break;

  case 50: /* binary: binary '-' binary  */
#line 266 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1728 "subc.tab.c"
    break;

  case 51: /* binary: binary '*' binary  */
#line 267 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1734 "subc.tab.c"
    break;

  case 52: /* binary: binary '/' binary  */
#line 268 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1740 "subc.tab.c"
    break;

  case 53: /* binary: binary '%' binary  */
#line 269 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1746 "subc.tab.c"
    break;

  case 54: /* binary: unary  */
#line 270 "subc.y"
                              { (yyval.declVal) = (yyvsp[0].declVal); }
#line 1752 "subc.tab.c"
    break;

  case 55: /* binary: binary LOGICAL_AND binary  */
#line 271 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1758 "subc.tab.c"
    break;

  case 56: /* binary: binary LOGICAL_OR binary  */
#line 272 "subc.y"
                              { (yyval.declVal) = check_int_binary((yyvsp[-2].declVal), (yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1764 "subc.tab.c"
    break;

  case 57: /* unary: '(' expr ')'  */
#line 276 "subc.y"
                   { (yyval.declVal) = (yyvsp[-1].declVal); }
#line 1770 "subc.tab.c"
    break;

  case 58: /* unary: INTEGER_CONST  */
#line 277 "subc.y"
                   { (yyval.declVal) = make_const(inttype, (yyvsp[0].intVal));}
#line 1776 "subc.tab.c"
    break;

  case 59: /* unary: CHAR_CONST  */
#line 278 "subc.y"
                   { (yyval.declVal) = make_const(chartype, 0);}
#line 1782 "subc.tab.c"
    break;

  case 60: /* unary: STRING  */
#line 279 "subc.y"
                   { (yyval.declVal) = make_const(make_ptr(chartype), 0);}
#line 1788 "subc.tab.c"
    break;

  case 61: /* unary: ID  */
#line 280 "subc.y"
                                                          {
    (yyval.declVal) = lookup((yyvsp[0].stringVal));
    if (lookup((yyvsp[0].stringVal)) == NULL) error_undeclared((yylsp[0]).first_line);
  }
#line 1797 "subc.tab.c"
    break;

  case 62: /* unary: '-' unary  */
#line 284 "subc.y"
                                      { (yyval.declVal) = check_int_unary((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1803 "subc.tab.c"
    break;

  case 63: /* unary: '!' unary  */
#line 285 "subc.y"
                                        { (yyval.declVal) = check_int_unary((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1809 "subc.tab.c"
    break;

  case 64: /* unary: unary INCOP  */
#line 286 "subc.y"
                                        { (yyval.declVal) = check_incdec((yyvsp[-1].declVal), (yylsp[0]).first_line); }
#line 1815 "subc.tab.c"
    break;

  case 65: /* unary: unary DECOP  */
#line 287 "subc.y"
                                        { (yyval.declVal) = check_incdec((yyvsp[-1].declVal), (yylsp[0]).first_line); }
#line 1821 "subc.tab.c"
    break;

  case 66: /* unary: INCOP unary  */
#line 288 "subc.y"
                                         { (yyval.declVal) = check_incdec((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1827 "subc.tab.c"
    break;

  case 67: /* unary: DECOP unary  */
#line 289 "subc.y"
                                         { (yyval.declVal) = check_incdec((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1833 "subc.tab.c"
    break;

  case 68: /* unary: '&' unary  */
#line 290 "subc.y"
                                        { (yyval.declVal) = check_addressof((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1839 "subc.tab.c"
    break;

  case 69: /* unary: '*' unary  */
#line 291 "subc.y"
                                         { (yyval.declVal) = check_indirection((yyvsp[0].declVal), (yylsp[-1]).first_line); }
#line 1845 "subc.tab.c"
    break;

  case 70: /* unary: unary '[' expr ']'  */
#line 292 "subc.y"
                                        { (yyval.declVal) = check_subscript((yyvsp[-3].declVal), (yyvsp[-1].declVal), (yylsp[-2]).first_line); }
#line 1851 "subc.tab.c"
    break;

  case 71: /* unary: unary '.' ID  */
#line 293 "subc.y"
                                        { (yyval.declVal) = check_member((yyvsp[-2].declVal), (yyvsp[0].stringVal), 0, (yylsp[-1]).first_line); }
#line 1857 "subc.tab.c"
    break;

  case 72: /* unary: unary STRUCTOP ID  */
#line 294 "subc.y"
                                        { (yyval.declVal) = check_member((yyvsp[-2].declVal), (yyvsp[0].stringVal), 1, (yylsp[-1]).first_line); }
#line 1863 "subc.tab.c"
    break;

  case 73: /* unary: unary '(' args ')'  */
#line 295 "subc.y"
                                        { (yyval.declVal) = check_call((yyvsp[-3].declVal), (yyvsp[-1].argsVal), (yylsp[-2]).first_line); }
#line 1869 "subc.tab.c"
    break;

  case 74: /* unary: unary '(' ')'  */
#line 296 "subc.y"
                                        { (yyval.declVal) = check_call((yyvsp[-2].declVal), NULL, (yylsp[-1]).first_line); }
#line 1875 "subc.tab.c"
    break;

  case 75: /* unary: SYM_NULL  */
#line 297 "subc.y"
               {
     (yyval.declVal) = make_const(nulltype, 0);
    }
#line 1883 "subc.tab.c"
    break;

  case 76: /* args: expr  */
#line 305 "subc.y"
    { (yyval.argsVal) = make_argument((yyvsp[0].declVal), NULL); }
#line 1889 "subc.tab.c"
    break;

  case 77: /* args: args ',' expr  */
#line 307 "subc.y"
    { (yyval.argsVal) = make_argument((yyvsp[0].declVal), (yyvsp[-2].argsVal)); }
#line 1895 "subc.tab.c"
    break;


#line 1899 "subc.tab.c"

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

#line 310 "subc.y"

