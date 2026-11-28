/* Match array element types and pass and return a structure. */
struct Bucket {
    int amount;
    char tag;
};

struct Bucket update(struct Bucket old, int items[2], int *delta) {
    struct Bucket fresh;
    fresh = old;
    fresh.amount = items[0] + *delta;
    fresh.tag = 'b';
    return fresh;
}

int *select(int *candidate, int enabled) {
    if (enabled) return candidate;
    return NULL;
}

int main() {
    struct Bucket base;
    struct Bucket result;
    int entries[5];
    int addend;
    int *handle;

    base.amount = 1;
    base.tag = 'a';
    entries[0] = 4;
    addend = 2;
    handle = select(&addend, 1);
    result = update(base, entries, handle);
    ++result.amount;
    handle = select(NULL, 0);
    return result.amount;
}
