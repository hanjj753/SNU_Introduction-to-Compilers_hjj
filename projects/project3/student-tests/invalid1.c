/* Keep the first binding and continue after independent errors. */
int adjust(int limit) {
    int saved;
    char saved; /* redeclaration */
    saved = limit;

    while (saved > 0) {
        for (; saved > 1; --saved)
            if (saved == 2) break;
            else continue;
        --saved;
        continue;
    }

    break; /* no enclosing loop */
    return saved;
}

int main() {
    int count;
    count = 0;

    if (count == 0) {
        continue; /* an if is not a loop */
    }

    count = 'q'; /* incompatible assignment */
    unknown = count; /* undeclared name */
    count = count + 1;
    return count;
}
