#include "subc.h"

#define BUCKET_COUNT 257

typedef struct Entry {
    Symbol symbol;
    struct Entry *next;
} Entry;

static Entry *buckets[BUCKET_COUNT];

static size_t hash(const char *name, size_t length)
{
    size_t value = 0;
    for (size_t i = 0; i < length; i++)
        value = (value * 31 + (unsigned char)name[i]) % BUCKET_COUNT;
    return value;
}

Symbol *enter(TokenKind kind, const char *name, size_t length)
{
    size_t bucket = hash(name, length);
    for (Entry *entry = buckets[bucket]; entry; entry = entry->next) {
        if (strlen(entry->symbol.name) == length &&
            memcmp(entry->symbol.name, name, length) == 0)
            return &entry->symbol;
    }
    Entry *entry = malloc(sizeof(*entry));
    if (!entry)
        return NULL;
    entry->symbol.name = malloc(length + 1);
    if (!entry->symbol.name) {
        free(entry);
        return NULL;
    }
    memcpy(entry->symbol.name, name, length);
    entry->symbol.name[length] = '\0';
    entry->symbol.kind = kind;
    entry->symbol.count = 0;
    entry->next = buckets[bucket];
    buckets[bucket] = entry;
    return &entry->symbol;
}

void symbols_destroy(void)
{
    for (size_t i = 0; i < BUCKET_COUNT; i++) {
        Entry *entry = buckets[i];
        while (entry) {
            Entry *next = entry->next;
            free(entry->symbol.name);
            free(entry);
            entry = next;
        }
        buckets[i] = NULL;
    }
}
