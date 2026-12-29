// shorter, but 2.5x slower and less precise than faster FFT
#define base complex<double>  
const double PI = acos(-1);
void fft (vector<base> & a, bool invert){  
    int n = a.size();  
    if (n == 1) return;  
    vector <base> a0(n / 2), a1(n / 2);  
    for (int i = 0, j = 0; i < n; i += 2, ++j){  
        a0[j] = a[i];  
        a1[j] = a[i + 1];  
    }  
    fft (a0, invert);  
    fft (a1, invert);  
    double ang = 2 * PI / n * (invert ? -1 : 1);  
    base w(1), wn(cos(ang), sin(ang));  
    for (int i = 0; i < n / 2; i++) {  
        a[i] = a0[i] + w * a1[i];  
        a[i + n / 2] = a0[i] - w * a1[i];  
        if (invert)  
            a[i] /= 2, a[i + n / 2] /= 2;  
        w *= wn;  
    }  
}  
void multiply (const vector<int> &a, const vector<int> & b, vector<int> &res){  
    vector <base> fa(a.begin(), a.end()), fb(b.begin(), b.end());  
    int n = 1;  
    while (n < (int)max(a.size(), b.size())) n <<= 1;  
    n <<= 1;  
    fa.resize(n), fb.resize(n);  
    fft(fa, false), fft(fb, false);  
    for (int i = 0; i < n; i++)  
    fa[i] *= fb[i];  
    fft (fa, true);  
    res.resize (n);  
    for (int i = 0; i < n; i++)  
    res[i] = round(fa[i].real());  
}  