int main() {
    int buf[3];
    int *p;
    p = &buf[1];
    *p = 7;
    write_int(buf[1]);
    write_char('\n');
    return 0;
}
