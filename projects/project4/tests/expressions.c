int g;

int main() {
    int x;
    int y;
    x = 4;
    g = x++ + 2 * 3;
    y = ++x;
    write_int(g);
    write_char(' ');
    write_int(y);
    write_char('\n');
    return 0;
}
