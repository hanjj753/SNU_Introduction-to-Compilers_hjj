int main() {
    int i;
    int total;
    total = 0;
    for (i = 0; i < 4; i++) {
        if (i == 2)
            continue;
        total = total + i;
    }
    write_int(total);
    write_char('\n');
    return 0;
}
