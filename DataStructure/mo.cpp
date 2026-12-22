vector<array<int, 3>> queries; // {l, r, id}
sort(all(queries), [&] (auto x, auto y) {
    if (x[0] / B != y[0] / B)
        return x[0] / B < y[0] / B;
    return (x[0] / B & 1) ? x[1] > y[1] : x[1] < y[1];
});

for (auto q : queries) {
    while (L > q[0]) add(--L);
    while (R < q[1]) add(++R);
    while (L < q[0]) del(L++);
    while (R > q[1]) del(R--);
    ans[q[2]] = get();
}