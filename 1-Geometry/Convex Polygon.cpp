// O(log n), boundary counts as inside
// p clockwise without collinear points: take ConvexHull, but
// pop while the cross product is < EPS instead of < -EPS
bool PointInConvex(const vector<PT> &p, PT q) {
  int n = p.size();
  if (n < 3) return onSegment(q, LN(p[0], p.back()));
  if (((p[1] - p[0]) ^ (q - p[0])) > 0) return false;
  if (((p[n - 1] - p[0]) ^ (q - p[0])) < 0) return false;
  int l = 1, r = n - 1;
  while (r - l > 1) {
    int m = (l + r) / 2;
    if (((p[m] - p[0]) ^ (q - p[0])) <= 0) l = m;
    else r = m;
  }
  return ((p[r] - p[l]) ^ (q - p[l])) <= 0;
}

// part of convex p on the left of line h, O(n)
// half-plane intersection O(n^2): start from a huge square, cut by each
vector<PT> ConvexCut(const vector<PT> &p, LN h) {
  vector<PT> res;
  for (int i = 0; i < (int)p.size(); i++) {
    PT a = p[i], b = p[(i + 1) % p.size()];
    double x = h.ab ^ (a - h.a), y = h.ab ^ (b - h.a);
    if (x >= 0) res.push_back(a);
    if (x * y < 0) res.push_back(a + (b - a) * (x / (x - y)));
  }
  return res;
}

// intersection of left sides of all lines, O(n log n), ccw, {} if empty
vector<PT> HalfPlanes(vector<LN> h) {
  const double B = 1e6; // box, must contain the answer
  PT c[4] = {PT(-B, -B), PT(B, -B), PT(B, B), PT(-B, B)};
  for (int i = 0; i < 4; i++) h.push_back(LN(c[i], c[(i + 1) % 4]));
  sort(h.begin(), h.end(), [](LN x, LN y) { return angle(x.ab) < angle(y.ab); });
  auto out = [](LN x, PT q) { return (x.ab ^ (q - x.a)) < -EPS; };
  auto inter = [](LN x, LN y) { return ComputeLineIntersection(x.a, x.b(), y.a, y.b()); };
  deque<LN> d;
  for (LN x: h) {
    while (d.size() > 1 && out(x, inter(d[d.size() - 2], d.back()))) d.pop_back();
    while (d.size() > 1 && out(x, inter(d[0], d[1]))) d.pop_front();
    if (d.size() && fabs(d.back().ab ^ x.ab) < EPS) {
      if (d.back().ab * x.ab < 0) return {};
      if (!out(x, d.back().a)) continue;
      d.pop_back();
    }
    d.push_back(x);
  }
  while (d.size() > 2 && out(d[0], inter(d[d.size() - 2], d.back()))) d.pop_back();
  while (d.size() > 2 && out(d.back(), inter(d[0], d[1]))) d.pop_front();
  if (d.size() < 3) return {};
  vector<PT> res;
  for (int i = 0; i < (int)d.size(); i++) res.push_back(inter(d[i], d[(i + 1) % d.size()]));
  return res;
}
