namespace fft{
    const long double PI = acosl(-1);
    void fft(vector<complex<long double>> &a, bool invert){
        int n = a.size();
        for(int i = 1, j = 0; i < n; i++){
            int bit = n >> 1;
            while(j & bit) j ^= bit, bit >>= 1;
            j ^= bit;
            if(i < j) swap(a[i], a[j]);
        }
        for(int len = 2; len <= n; len <<= 1){
            long double ang = 2 * PI / len * (invert ? -1 : 1);
            complex<long double> wn(cos(ang), sin(ang));
            for(int i = 0; i < n; i += len){
                complex<long double> w(1);
                for(int j = 0; j < len / 2; j++){
                    complex<long double> u = a[i + j], v = a[i + j + len / 2] * w;
                    a[i + j] = u + v;
                    a[i + j + len / 2] = u - v;
                    w *= wn;
                }
            }
        }
        if(invert) for(auto &x : a) x /= n;
    }
 
    template<class T, class U>
    vector<long long> multiply(const vector<T> &a, const vector<U> &b){
        if(a.empty() || b.empty()) return {};
        int sz = a.size() + b.size() - 1, n = 1;
        while(n < sz) n <<= 1;
        vector<complex<long double>> fa(a.begin(), a.end()), fb(b.begin(), b.end());
        fa.resize(n); fb.resize(n);
        fft(fa, 0); fft(fb, 0);
        for(int i = 0; i < n; i++) fa[i] *= fb[i];
        fft(fa, 1);
        vector<long long> res(sz);
        for(int i = 0; i < sz; i++) res[i] = llround(fa[i].real());
        return res;
    }
}