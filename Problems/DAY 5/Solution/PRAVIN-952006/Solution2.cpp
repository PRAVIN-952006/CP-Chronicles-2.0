/*
 * Problem: Codeforces 930B - Game with String
 * Link: https://codeforces.com/problemset/problem/930/B
 *
 * Approach:
 * Group all starting indices i in [0, n - 1] by their character s[i].
 * Once the first character c of the random cyclic shift is revealed, the
 * shift must start at some index in pos[c]. Vasya picks one offset d in
 * [1, n - 1] to reveal s[(i + d) % n]; he uniquely identifies the shift
 * for every starting index i in pos[c] whose revealed character appears
 * exactly once among all indices in pos[c] at offset d.
 * Taking the maximum count of uniquely identified indices over all offsets d
 * for each starting character c and dividing the sum by n gives the optimal
 * winning probability.
 *
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 */

#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) {
        return 0;
    }

    int n = static_cast<int>(s.size());
    array<vector<int>, 26> pos;
    for (int i = 0; i < n; ++i) {
        pos[s[i] - 'a'].push_back(i);
    }

    int totalWins = 0;
    for (int c = 0; c < 26; ++c) {
        if (pos[c].empty()) {
            continue;
        }
        if (pos[c].size() == 1) {
            totalWins += 1;
            continue;
        }

        int bestForChar = 0;
        for (int d = 1; d < n; ++d) {
            int freq[26] = {0};
            for (int idx : pos[c]) {
                int nextIdx = idx + d;
                if (nextIdx >= n) {
                    nextIdx -= n;
                }
                ++freq[s[nextIdx] - 'a'];
            }
            int uniqueCount = 0;
            for (int k = 0; k < 26; ++k) {
                if (freq[k] == 1) {
                    ++uniqueCount;
                }
            }
            bestForChar = max(bestForChar, uniqueCount);
        }
        totalWins += bestForChar;
    }

    long double ans = static_cast<long double>(totalWins) / static_cast<long double>(n);
    cout << fixed << setprecision(12) << ans << '\n';
    return 0;
}
