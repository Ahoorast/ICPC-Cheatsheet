const pair<PT, PT> INF_P{{-1e9, -1e9}, {1e9, 1e9}};

long double dist(const pair<PT, PT> &a) {
  long double d1 = a.first.x - a.second.x;
  long double d2 = a.first.y - a.second.y;
  return sqrt(d1 * d1 + d2 * d2);
}

pair<PT, PT> get_closest_points(const pair<PT, PT> &a,
const pair<PT, PT> &b) {
  return dist(a) < dist(b) ? a : b;
}

/**
 * Brute force for points with near
 * the median point in the sorted array
 */
pair<PT, PT> strip_solve(vector<PT> &points) {
  pair<PT, PT> ans = INF_P;
  int pz = (int)(points.size());
  for (int i = 0; i < pz; i++) {
    for (int j = i + 1; j < pz && j - i < 9; j++) {
      ans = get_closest_points(ans, {points[i], points[j]});
    }
  }
  return ans;
}

/** Solve the problem for range [l, r] */
pair<PT, PT> solve(vector<PT> &points, int l, int r) {
  if (l + 1 == r) { return INF_P; }
  int mid = (l + r) / 2;

  pair<PT, PT> ans_left = solve(points, l, mid);
  pair<PT, PT> ans_right = solve(points, mid, r);
  pair<PT, PT> ans;

  ans = get_closest_points(ans_left, ans_right);
  long double delta = dist(ans);

  PT mid_point = points[mid];
  vector<PT> strip;
  for (int i = l; i < r; i++) {
    // becareful if you're gonna not sqrt delta to change this
    if (abs(points[i].x - mid_point.x) <= delta) { strip.push_back(points[i]); }
  }
  sort(strip.begin(), strip.end(),
       [](PT a, PT b) { return a.y < b.y || (a.y == b.y && a.x < b.x); });
  return get_closest_points(ans, strip_solve(strip));
}

sort(p.begin(), p.end());
int pz = (int)(p.size());
auto ans = solve(p, 0, pz);
