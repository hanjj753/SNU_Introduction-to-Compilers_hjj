int combine(int a, int b) {
    return a * 10 + b;
}

int main() {
    write_int(combine(1, combine(2, 3)));
    write_char('\n');
    return 0;
}
