const int MAXN = (int)1e6 + 5;
bool isprime[MAXN];
int spf[MAXN], phi[MAXN], mu[MAXN];
vector<int> primes;

void sieve() {
    spf[1] = 1;
    for (int i = 1; i < MAXN; ++i) {
        phi[i] = i;
        mu[i] = 1;
    }

    for (int i = 2; i < MAXN; ++i) {
        if (spf[i]) continue;
        isprime[i] = 1;
        primes.push_back(i);

        for (int j = i; j < MAXN; j += i) {
            if (!spf[j]) spf[j] = i;
            phi[j] -= phi[j] / i;
            mu[j] = -mu[j];
        }

        for (ll j = 1ll * i * i; j < MAXN; j += 1ll * i * i)
            mu[j] = 0;
    }
}