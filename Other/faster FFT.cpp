const double PI = acos(-1);
typedef complex<double> base;

void fft(vector<base> &a, bool invert) { // size is a power of 2
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j)
            swap(a[i], a[j]);
    }
    // w *= wlen would lose precision
    vector<base> w(n / 2);
    for (int i = 0; i < n / 2; i++)
        w[i] = polar(1.0, 2 * PI * i / n * (invert ? -1 : 1));
    for (int len = 2; len <= n; len <<= 1)
        for (int i = 0; i < n; i += len)
            for (int j = 0; j < len / 2; j++) {
                base u = a[i + j], v = a[i + j + len / 2] * w[n / len * j];
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
            }
    if (invert)
        for (base &x : a)
            x /= n;
}

// exact while n * max(a) * max(b) is below about 1e15
vector<ll> multiply(const vector<int> &a, const vector<int> &b) {
    vector<base> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < (int)(a.size() + b.size()))
        n <<= 1;
    fa.resize(n), fb.resize(n);
    fft(fa, false), fft(fb, false);
    for (int i = 0; i < n; i++)
        fa[i] *= fb[i];
    fft(fa, true);
    vector<ll> res(n);
    for (int i = 0; i < n; i++)
        res[i] = llround(fa[i].real());
    return res;
}
