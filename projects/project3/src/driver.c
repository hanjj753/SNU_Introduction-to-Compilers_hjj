#include "subc.h"

/* Owned copies keep parser values independent of Flex buffers and table moves. */
typedef struct Text {
    struct Text *next;
    char bytes[];
} Text;

static Text *texts;
static const char *filename = "<stdin>";

const char *input_filename(void)
{
    return filename;
}

_Noreturn void fail(const char *message)
{
    fprintf(stderr, "subc: %s\n", message);
    exit(EXIT_FAILURE);
}

char *token_text(const char *text, size_t length)
{
    Text *copy = malloc(sizeof(*copy) + length + 1);
    if (!copy)
        fail("cannot allocate token text");
    copy->next = texts;
    texts = copy;
    memcpy(copy->bytes, text, length);
    copy->bytes[length] = '\0';
    return copy->bytes;
}

void yyerror(const char *message)
{
    fprintf(stderr, "%s:%d: %s near '%s'\n",
            filename, get_lineno(), message, yyget_text());
}

int main(int argc, char **argv)
{
    static const char *const keywords[] = {
        "break", "char", "continue", "else", "for", "if",
        "int", "return", "struct", "while", "NULL"
    };
    if (argc > 2) {
        fprintf(stderr, "usage: subc [input_file]\n");
        return EXIT_FAILURE;
    }
    if (argc == 2)
        filename = argv[1];
    yyin = argc == 2 ? fopen(filename, "rb") : stdin;
    if (!yyin) {
        perror("subc: cannot open input");
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (!enter(TOKEN_KEYWORD, keywords[i], strlen(keywords[i])))
            fail("enter() is not implemented or could not allocate an entry");
    }
    scanner_begin();
    int status = yyparse();
    if (ferror(yyin))
        fail("cannot read input");
    if (argc == 2 && fclose(yyin) != 0)
        fail("cannot close input");
    yylex_destroy();
    symbols_destroy();
    while (texts) {
        Text *next = texts->next;
        free(texts);
        texts = next;
    }
    diagnostics_destroy();
    if (fflush(stdout) != 0)
        fail("cannot write output");
    /* Semantic errors are successful analysis results, as in Project 3 (2025). */
    return status == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
