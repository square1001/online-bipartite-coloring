// performance of RandomizedLST for complete binary tree

#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
	// dp[i][j] = (the probability that the level of the root equals j when T is a complete binary tree of height i)
	const int N = 10000;
	vector<vector<long double> > dp(N + 1);
	dp[0] = {0.0, 1.0};
	cout.precision(15);
	cout << fixed;
	for (int i = 1; i <= N; i++) {
		dp[i].resize(i + 2);
		long double s = 0.0;
		for (int j = 1; j <= i + 1; j++) {
			dp[i][j] += dp[i - 1][j - 1] * dp[i - 1][j - 1] / 2;
			if (j != i + 1) {
				dp[i][j] += dp[i - 1][j] * s * 2;
				dp[i][j] += dp[i - 1][j] * dp[i - 1][j] / 2;
				s += dp[i - 1][j];
			}
		}
		for (int j = 0; j <= i + 1; j++) {
			dp[i][j] /= s; // s is supposed to be 1 but may cause some error, so we mitigate it
		}
		long double e = 0.0;
		for (int j = 0; j <= i + 1; j++) {
			e += j * dp[i][j];
		}
		cout << "h=" << i << " level=" << e << endl;
	}
	return 0;
}