struct Point { int x; };
struct Point copy(struct Point p) { return p; }
int main() {
  int i;
  int values[2];
  struct Point p;
  i = 0;
  { char i; i = 'a'; }
  while (i < 2) {
    values[i] = i;
    ++i;
    if (i == 1) continue;
    break;
  }
  p.x = values[0];
  p = copy(p);
  return p.x;
}
