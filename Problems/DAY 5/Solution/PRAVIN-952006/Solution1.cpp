/*
 * Problem: Codeforces 312B - Archer
 * Link: https://codeforces.com/problemset/problem/312/B
 *
 * Approach:
 * SmallR hits on a single turn with probability p1 = a / b, and Zanoes hits
 * with probability p2 = c / d. On each round (SmallR shoots, then Zanoes
 * shoots if SmallR missed):
 *   - SmallR wins immediately with probability p1.
 *   - Both miss with probability q = (1 - p1) * (1 - p2), returning to the
 *     exact same state.
 * Thus P = p1 + q * P => P = p1 / (1 - (1 - p1) * (1 - p2))
 *                          = (a * d) / (a * d + b * c - a * c).
 *
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */

#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long double a, b, c, d;
    if (!(cin >> a >> b >> c >> d)) {
        return 0;
    }

    long double ans = (a * d) / (a * d + b * c - a * c);
    cout << fixed << setprecision(12) << ans << '\n';
    return 0;
}
