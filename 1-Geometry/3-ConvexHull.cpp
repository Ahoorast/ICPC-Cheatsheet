sort(P.begin(), P.end());
P.erase(unique(P.begin(), P.end()), P.end());
vector<PT> cnv;
int sz = 0;
for (auto p: P) {
  while (sz > 1 && ((p - cnv[sz - 2]) ^ (cnv[sz - 1] - cnv[sz - 2])) < -EPS) {
    cnv.pop_back();
    sz--;
  }
  cnv.push_back(p);
  sz++;
}
if (sz < (int)P.size()) {
  reverse(P.begin(), P.end());
  int kaf = sz;
  for (int i = 1; i < (int)P.size(); i++) {
    auto p = P[i];
    while (sz > kaf && ((p - cnv[sz - 2]) ^ (cnv[sz - 1] - cnv[sz - 2])) < -EPS) {
      cnv.pop_back();
      sz--;
    }
    cnv.push_back(p);
    sz++;
  }
  cnv.pop_back();
  sz--;
}
