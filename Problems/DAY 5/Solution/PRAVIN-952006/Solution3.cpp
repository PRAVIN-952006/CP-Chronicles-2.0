/*
 * Problem: Codeforces 2125D - Segments Covering
 * Link: https://codeforces.com/contest/2125/problem/D
 *
 * Approach:
 * Each segment i covers [l_i, r_i] independently with probability p_i / q_i
 * (1 <= p_i < q_i < MOD). Let P_none = prod_{i=1..n} (q_i - p_i) / q_i be
 * the probability that no segment exists.
 * For any exact partition S of [1, m] into disjoint segments covering every
 * cell exactly once:
 *   Pr(only S exists) = P_none * prod_{i in S} (p_i / (q_i - p_i)).
 * Since p_i < q_i < MOD, (q_i - p_i) is always invertible modulo 998244353.
 * Assigning each segment weight w_i = p_i * inv(q_i - p_i) mod MOD and
 * grouping segments by right endpoint r_i:
 *   dp[0] = 1
 *   dp[r] = sum_{(l, w) ending at r} dp[l - 1] * w (mod MOD).
 * The answer is P_none * dp[m] mod MOD.
 *
 * Time Complexity: O(n log MOD + m)
 * Space Complexity: O(n + m)
 */

#include <iostream>
#include <utility>
#include <vector>
using namespace std;

static constexpr long long MOD = 998244353;

long long modPow(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) {
            res = (res * base) % MOD;
        }
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

long long modInv(long long x) {
    return modPow(x, MOD - 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }

    vector<vector<pair<int, long long>>> byRight(m + 1);
    long long pNone = 1;

    for (int i = 0; i < n; ++i) {
        int l, r;
        long long p, q;
        cin >> l >> r >> p >> q;

        long long notExist = ((q - p) % MOD + MOD) % MOD;
        pNone = (pNone * notExist) % MOD;
        pNone = (pNone * modInv(q)) % MOD;

        long long weight = (p % MOD) * modInv(notExist) % MOD;
        byRight[r].push_back({l, weight});
    }

    vector<long long> dp(m + 1, 0);
    dp[0] = 1;
    for (int r = 1; r <= m; ++r) {
        long long ways = 0;
        for (const auto& [l, w] : byRight[r]) {
            ways = (ways + dp[l - 1] * w) % MOD;
        }
        dp[r] = ways;
    }

    long long ans = (pNone * dp[m]) % MOD;
    cout << ans << '\n';
    return 0;
}
