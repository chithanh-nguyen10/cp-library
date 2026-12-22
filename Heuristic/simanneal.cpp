/*
Author: Nguyen Chi Thanh - High School for the Gifted - VNU.HCM (i2528)
*/
#include <bits/stdc++.h>
using namespace std;

/* START OF TEMPALTE */

// #define int long long
#define ll long long
#define ull unsigned long long
#define ld long double
#define pii pair<int, int>
#define pll pair<ll, ll>
#define fi first
#define se second
#define popcount __builtin_popcountll
#define all(x) (x).begin(), (x).end()
#define BIT(x, i) (((x) >> (i)) & 1)
#define MASK(x) (1ll << (x))
#define SZ(a) ((int32_t)a.size())

#define debug(a, l, r) {for (int _i = (l); _i <= (r); ++_i) cout << (a)[_i] << ' '; cout << '\n';}

template<class X, class Y>
bool minimize(X &x, const Y &y) {
    if (x > y) {
        x = y;
        return true;
    } else return false;
}

template<class X, class Y>
bool maximize(X &x, const Y &y) {
    if (x < y) {
        x = y;
        return true;
    } else return false;
}

/* END OF TEMPALTE */

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int randInt(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

double randDouble(double l, double r) {
    return uniform_real_distribution<double>(l, r)(rng);
}

template<typename T, typename State>
struct SimulatedAnnealing {
    bool MINIMIZE = true;
    double MAX_TIME = 2.8;
    double INIT_PROB = 0.8;
    int CAL_ITERATION = 200;
    int UPDATE_GAP = 256;

    double START_TEMP = 1000.0;
    double END_TEMP = 0.01;
    double START_STEP = 40.0;
    double END_STEP = 1e-4;

    chrono::steady_clock::time_point startTime;

    double getTime() {
        return chrono::duration<double>(chrono::steady_clock::now() - startTime).count();
    }

    // Estimate initial temperature
    void cal_temp(const State &cur, T curScore) {
        double sum = 0;
        int cnt = 0;

        for (int test = 1; test <= CAL_ITERATION; ++test) {
            if (getTime() >= MAX_TIME) break;

            auto mv = cur.genMove(START_STEP);
            T scoreDelta = cur.delta(mv, curScore);
            double diff = (MINIMIZE ? (double)scoreDelta : -(double)scoreDelta);

            if (diff > 0) {
                sum += diff;
                ++cnt;
            }
        }

        if (cnt > 0) START_TEMP = -(sum / cnt) / log(INIT_PROB);
        START_TEMP = max(START_TEMP, END_TEMP);
    }

    // Return the best state and its score
    pair<State, T> run(State cur) {
        startTime = chrono::steady_clock::now();

        T prevScore = cur.cost();
        T bestScore = prevScore;
        State best = cur;

        cal_temp(cur, prevScore);

        double RATIO = END_TEMP / START_TEMP;
        double STEP_RATIO = END_STEP / START_STEP;

        double temp = START_TEMP;
        double step = START_STEP;

        int iter = 0;
        while (1) {
            if (iter++ % UPDATE_GAP == 0) {
                double elapsedTime = getTime();
                if (elapsedTime >= MAX_TIME) break;
                double elapsedFrac = elapsedTime / MAX_TIME;

                temp = START_TEMP * pow(RATIO, elapsedFrac);
                step = START_STEP * pow(STEP_RATIO, elapsedFrac);
            }

            auto mv = cur.genMove(step);
            T scoreDelta = cur.delta(mv, prevScore);
            T newScore = prevScore + scoreDelta;
            double diff = (MINIMIZE ? (double)scoreDelta : -(double)scoreDelta);

            if (diff <= 0 || exp(-diff / temp) >= randDouble(0.0, 1.0)) {
                cur.apply(mv);
                prevScore = newScore;

                if (MINIMIZE ? minimize(bestScore, prevScore) : maximize(bestScore, prevScore)) {
                    best = cur;
                }
            }
        }

        return make_pair(best, bestScore);
    }
};

using T = ll;

// Problem-specific variables

struct State {
    // State variables

    struct Move {
        // Move variables
    };

    // Initialize the state
    void init() {

    }

    // Calculate the current score
    T cost() const {

        return 0;
    }

    // Generate a random move
    Move genMove(double step) const {

        return Move{};
    }

    // Apply the move
    void apply(const Move &mv) {

    }

    // Calculate score difference after applying the move
    T delta(const Move &mv, T curScore) const {
        State nw = (*this);
        nw.apply(mv);
        return nw.cost() - curScore;
    }

    // Print the answer
    void print() const {

    }
};

void init() {

}

void solve() {
    State cur{};
    cur.init();

    SimulatedAnnealing<T, State> sa;

    sa.MINIMIZE = true;
    sa.MAX_TIME = 2.8;
    sa.INIT_PROB = 0.8;
    sa.CAL_ITERATION = 200;
    sa.UPDATE_GAP = 256;

    sa.START_TEMP = 1000.0;
    sa.END_TEMP = 0.01;
    sa.START_STEP = 40.0;
    sa.END_STEP = 1e-4;

    auto res = sa.run(cur);

    res.fi.print();
    cerr << "COST = " << res.se << '\n';
}

signed main() {
    #ifdef NCTHANH
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(nullptr);

    init();
    solve();

    return 0;
}