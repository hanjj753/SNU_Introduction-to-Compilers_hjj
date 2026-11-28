/* Reject rvalue increments, then keep checking later expressions. */
int identity(int n) {
    return n;
}

int main() {
    int value;
    int values[3];
    char index;

    value = 1;
    index = 'a';

    ++1; /* integer rvalue */
    --'b'; /* character rvalue */
    identity(value)++; /* function result */
    (value = 2)--; /* assignment result */
    values[index] = 1; /* non-integer index */
    identity(index); /* incompatible argument */
    &(value++); /* address of an rvalue */

    value = identity(3);
    values[0] = value;
    return value;
}
