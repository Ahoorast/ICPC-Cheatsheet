struct Circle { PT c; double r; };
bool inCircle(Circle C, PT p) {
  return dist(C.c, p) <= C.r + max(EPS, C.r * 1e-11);
}
Circle circle2(PT a, PT b) {
  return {(a + b) / 2, dist(a, b) / 2};
}
Circle circle3(PT a, PT b, PT c) {
  Circle res = {{0, 0}, INF}, cur;
  PT q[3] = {a, b, c};
  for (int i = 0; i < 3; i++)
    if (inCircle(cur = circle2(q[i], q[(i + 1) % 3]), q[(i + 2) % 3]) && cur.r < res.r)
      res = cur;
  if (res.r < INF) return res;
  PT o = ComputeCircleCenter(a, b, c);
  return {o, dist(o, a)};
}
// expected O(n) thanks to the shuffle, O(n^3) without it
Circle minEnclosingCircle(vector<PT> p) {
  if (p.empty()) return {{0, 0}, 0};
  shuffle(p.begin(), p.end(), mt19937(712367821));
  Circle C = {p[0], 0};
  for (int i = 1; i < (int)p.size(); i++) if (!inCircle(C, p[i])) {
    C = {p[i], 0};
    for (int j = 0; j < i; j++) if (!inCircle(C, p[j])) {
      C = circle2(p[i], p[j]);
      for (int k = 0; k < j; k++) if (!inCircle(C, p[k]))
        C = circle3(p[i], p[j], p[k]);
    }
  }
  return C;
}
