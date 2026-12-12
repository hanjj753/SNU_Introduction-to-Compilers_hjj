#include "subc.h"

/* Owned copies keep parser values independent of Flex buffers and table moves. */
typedef struct Text {
    struct Text *next;
    char bytes[];
} Text;

static Text *texts;
static const char *filename;
static FILE *assembly;

FILE *assembly_output(void)
{
    return assembly;
}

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

static void write_output(const char *path)
{
    char buffer[8192];
    if (fflush(assembly) != 0 || fseek(assembly, 0, SEEK_SET) != 0)
        fail("cannot prepare generated assembly for writing");
    FILE *output = fopen(path, "wb");
    if (!output)
        fail("cannot open output");
    size_t length;
    while ((length = fread(buffer, 1, sizeof(buffer), assembly)) != 0)
        if (fwrite(buffer, 1, length, output) != length)
            fail("cannot write output");
    if (ferror(assembly))
        fail("cannot read generated assembly");
    if (fclose(output) != 0)
        fail("cannot close output");
}

int main(int argc, char **argv)
{
    static const char *const keywords[] = {
        "break", "char", "continue", "else", "for", "if",
        "int", "return", "struct", "while", "NULL"
    };
    if (argc != 3)
        fail("usage: subc input.c output.s");
    filename = argv[1];
    yyin = fopen(filename, "rb");
    if (!yyin)
        fail("cannot open input");
    assembly = tmpfile();
    if (!assembly)
        fail("cannot open temporary assembly stream");
    for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (!enter(TOKEN_KEYWORD, keywords[i], strlen(keywords[i])))
            fail("enter() is not implemented or could not allocate an entry");
    }
    scanner_begin();
    int status = yyparse();
    if (ferror(yyin))
        fail("cannot read input");
    if (fclose(yyin) != 0)
        fail("cannot close input");
    yylex_destroy();
    symbols_destroy();
    while (texts) {
        Text *next = texts->next;
        free(texts);
        texts = next;
    }
    diagnostics_destroy();
    if (status == 0)
        write_output(argv[2]);
    if (fclose(assembly) != 0)
        fail("cannot close temporary assembly stream");
    return status == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
