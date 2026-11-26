int number() { return 1; }
int main() {
  int i;
  int *p;
  ++i;
  p = &i;
  (*p)--;
  ++number();
  (i + 1)++;
  p++;
  &(i++);
  return i;
}
