struct Pair {
    int left[2];
    int right;
};

int main() {
    struct Pair value;
    struct Pair *p;
    p = &value;
    p->left[1] = 4;
    p->right = 9;
    write_int(value.left[1]);
    write_char(' ');
    write_int(value.right);
    write_char('\n');
    return 0;
}
