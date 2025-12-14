sort(P.begin(), P.end());
vector<PT> cnv;
int sz = 0;
for (auto p: P) {
  while (sz > 1 && ((p - cnv[sz - 2]) ^ (cnv[sz - 1] - cnv[sz - 2])) < 0) {
    cnv.pop_back();
    sz--;
  }
  cnv.push_back(p);
  sz++;
}
reverse(P.begin(), P.end());
int kaf = sz;
for (auto p: P) {
  while (sz > kaf && ((p - cnv[sz - 2]) ^ (cnv[sz - 1] - cnv[sz - 2])) < 0) {
    cnv.pop_back();
    sz--;
  }
  cnv.push_back(p);
  sz++;
}
sort(cnv.begin(), cnv.end());
sz = unique(cnv.begin(), cnv.end()) - cnv.begin();
cnv.resize(sz);
