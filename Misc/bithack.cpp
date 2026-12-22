// Iterate over all submask != empty
for (int sub = mask; sub; sub = (sub - 1) & mask) {}
// include empty
for (int sub = mask; ; sub = (sub - 1) & mask) {
    // ....
    if (!sub) break;
}

// for all on bit
for (int x = mask; x; x -= x & -x) {
    int i = __builtin_ctzll(x);
}