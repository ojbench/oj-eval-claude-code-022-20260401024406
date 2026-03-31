#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

std::vector<long long> A;
int n, Taskid, Maxscore;
int query_count = 0;

int query(int x, int y, int z) {
    query_count++;
    if (x < 1 || x > n || y < 1 || y > n || z < 1 || z > n || x == y || y == z || x == z) {
        std::cerr << "Invalid query: " << x << " " << y << " " << z << std::endl;
        exit(1);
    }
    int maxVal = std::max({A[x], A[y], A[z]});
    int minVal = std::min({A[x], A[y], A[z]});
    return maxVal + minVal;
}

#include "source.h"

int main() {
    int T;
    std::cin >> T >> Taskid >> Maxscore;

    for (int test = 1; test <= T; test++) {
        std::cin >> n;
        A.resize(n + 1);
        for (int i = 1; i <= n; i++) {
            std::cin >> A[i];
        }

        query_count = 0;
        long long result = guess(n, Taskid);

        // Calculate expected result
        long long expected = 0;
        long long power = 1;
        const long long MOD = 998244353;
        for (int i = 1; i <= n; i++) {
            power = (power * 233) % MOD;
            expected = (expected + (A[i] % MOD) * power) % MOD;
        }

        if (result != expected) {
            std::cout << "wa " << test << std::endl;
            std::cerr << "Test " << test << " failed: expected " << expected << " got " << result << std::endl;
            std::cerr << "Queries used: " << query_count << std::endl;
            return 1;
        }

        // Calculate score based on query count
        int P = std::min(n + 35, 2 * n);
        double score = Maxscore;

        if (query_count > P) {
            double ratio = (double)(query_count - P) / P;
            if (query_count <= 1.5 * P) {
                score = Maxscore * (0.9 - 0.6 * ratio);
            } else if (query_count <= 3 * P) {
                score = Maxscore * (0.7 - 0.2 * ratio);
            } else {
                score = Maxscore * std::max(0.1, 0.34 - 0.02 * ratio);
            }
        }

        std::cerr << "Test " << test << ": queries=" << query_count << " P=" << P << " score=" << score << std::endl;
    }

    std::cout << "ok " << Maxscore << std::endl;
    return 0;
}
