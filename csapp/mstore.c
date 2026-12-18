long mult2(long, long);

void multstore(long a, long b, long *dest) {
  long t = mult2(a, b);
  *dest = t;
}
