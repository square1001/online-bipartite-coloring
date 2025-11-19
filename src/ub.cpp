#include <cmath>
#include <vector>
#include <cassert>
#include <iostream>
#include <algorithm>
using namespace std;

using ll = long long;

constexpr int DBIT = 30;
constexpr ll D = (ll)(1) << DBIT; // = 2^30
constexpr ll D2 = (ll)(1) << (DBIT * 2); // = D^2 (= 2^60)

string real_parse(long double x) {
	ll d = ceil(x * 1.0e+12);
	string res = to_string(d);
	if (res.size() < 13) {
		res = string(13 - res.size(), '0') + res;
	}
	res.insert(res.end() - 12, '.');
	return res;
}

int main(int argc, char** argv) {
	assert(argc == 2);
	int grade = stoi(argv[1]);
	const int MAX_M = 2 * (1 << grade) + 1;

	// step #1. calculate p[m] = p'_{m, L+1} * D from p_prev[m] = p'_{m, L} * D
	vector<ll> p_prev(MAX_M + 1, D);
	for (int L = 1; L <= 11; L++) {
		vector<ll> p(MAX_M + 1);
		for (int m = 2; m <= MAX_M; m++) {
			for (int ml = 1; ml * 2 <= m; ml++) {
				int mr = m - ml;
				ll sub = (D2 << 1) - (D - p[ml]) * (D - p[mr]) * 2 + (p_prev[ml] - p[ml]) * (p_prev[mr] - p[mr]);
				sub = ((sub - 1) >> (DBIT + 1)) + 1; // round up
				p[m] = max(p[m], sub);
			}
			if (p[m] == D) {
				// if p[m] = 1, we can assume that p[i] = 1 for all i >= m
				for (int i = m + 1; i <= MAX_M; i++) {
					p[i] = D;
				}
				cerr << "L=" << L << ": reach=" << m << endl;
				break;
			}
		}
		// step #2. calculate b[m] = b'^{(L)}_m * D
		const int target_grade = min(L * 2 + 2, grade);
		const int MAX_B = (1 << target_grade) + 1;
		vector<ll> b(2 * MAX_B);
		b[1] = D;
		for (int m = 2; m <= 2 * MAX_B - 1; m++) {
			for (int ml = 1; ml * 2 <= m; ml++) {
				int mr = m - ml;
				ll sub = (b[ml] + b[mr] - D) + (((p[ml] * p[mr] - 1) >> DBIT) + 1); // round up
				b[m] = max(b[m], sub);
			}
		}
		// step #3. calculate \gamma'
		cout << "L=" << L << endl;
		for (int B = 2; B <= MAX_B; B = B * 2 - 1) {
			long double gamma = 0;
			for (int i = B; i <= 2 * B - 1; i++) {
				long double sub = ((long double)(b[i]) / i) / D;
				gamma = max(gamma, sub);
			}
			long double colors = 2 * L / log2(1.0L / gamma);
			cout << L << ' ' << B << ' ' << real_parse(gamma) << ' ' << real_parse(colors) << endl;
		}
		p_prev = p;
	}
	return 0;
}