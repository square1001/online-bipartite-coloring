// program to find all candidate state matrices for the 91/96 lowerbound

#include <map>
#include <array>
#include <vector>
#include <cassert>
#include <iostream>
#include <algorithm>
using namespace std;

const int INF = 1012345678;

// returns potential of a connected component
// scale: x24
int potential(const vector<int>& C) {
	int x = 0, y = 0, z = 0;
	for (int i : C) {
		x += int(i == 3);
		y += int(i == 1);
		z += int(i == 2);
	}
	y = max(y, 1); // these procedures are needed for implicit calculation of the colors of "extra vertices"
	z = max(z, 1); // (reason similar as above)
	if (y < z) {
		swap(y, z);
	}
	int result = x * 12;
	if (y == 2 && z == 1) {
		result += 17;
	} else if (y == 3 && z == 1) {
		result += 20;
	} else {
		result += (y + z) * 6;
	}
	return result;
}

// returns the increase of potential when two components are merged
// corresponds to f(C0, C1)
// scale: x48
constexpr array<int, 8> lookup = {0, 1, 2, 3, 0, 2, 1, 3};
int potential_f(const vector<int>& C0, const vector<int>& C1) {
	assert(C0.size() == C1.size());
	int base0 = potential(C0);
	int base1 = potential(C1);
	int potsum = 0;
	int m = C0.size();
	for (int i = 0; i < 2; i++) {
		vector<int> C2 = C0;
		for (int j = 0; j < m; j++) {
			C2[j] |= lookup[i * 4 + C1[j]];
		}
		int pot = potential(C2);
		potsum += pot;
	}
	int result = potsum - (base0 + base1);
	return result;
}

// returns the lower bound of "potential_increase" when subsequent colors are added
// scale: x48
const array<array<int, 4>, 4> contributions = {
	array<int, 4>({ 0,  6,  6, 12}),
	array<int, 4>({ 6,  6,  6,  6}),
	array<int, 4>({ 6,  6,  6,  6}),
	array<int, 4>({12,  6,  6,  0})
};
map<vector<int>, pair<int, bool> > memo;
int lowerbound(vector<int> C0, vector<int> C1, int K, int beta) {
	// calculate d0
	int d0 = 0;
	for (int i = 0; i < K; i++) {
		d0 += contributions[C0[i]][C1[i]];
	}
	d0 -= 8;
	if (d0 >= beta) {
		return beta;
	}

	// is it already computed?
	vector<int> h(K);
	for (int i = 0; i < K; i++) {
		h[i] = C0[i] * 4 + C1[i];
	}
	sort(h.begin(), h.end());
	if (memo.find(h) != memo.end()) {
		auto [lb, flag] = memo[h];
		if (flag) {
			return min(lb, beta);
		} else if (lb >= beta) {
			return beta;
		}
	}
	int initial_beta = beta;

	// calculate potential increase for current (C0, C1)
	auto minimum_add = [&](const vector<int>& v) -> vector<int> {
		vector<int> res = v;
		if (find(v.begin(), v.end(), 1) == v.end()) {
			res.push_back(1);
		}
		if (find(v.begin(), v.end(), 2) == v.end()) {
			res.push_back(2);
		}
		return res;
	};
	vector<int> NC0 = minimum_add(C0);
	vector<int> NC1 = minimum_add(C1);
	int newM = max(NC0.size(), NC1.size());
	NC0.resize(newM, 0);
	NC1.resize(newM, 0);
	int current_bound = potential_f(NC0, NC1);
	beta = min(beta, current_bound);

	// brute force all next colors
	C0.push_back(-1);
	C1.push_back(-1);
	for (int s0 = 0; s0 < 4; s0++) {
		for (int s1 = 0; s1 < 4; s1++) {
			if (!(s0 + s1 == 0 || s0 + s1 == 6)) {
				C0[K] = s0;
				C1[K] = s1;
				int d = lowerbound(C0, C1, K + 1, beta);
				beta = min(beta, d);
			}
		}
	}

	// memoization
	memo[h] = make_pair(beta, beta < initial_beta);

	return beta;
}

// returns LB = 1/6 (g(C1, C2) + g(C1, C3) + ... + g(C3, C4))
// scale: x288
int get_lb(int m, const array<vector<int>, 4>& mat) {
	int lb = 0;
	for (int i = 0; i < 4; i++) {
		for (int j = i + 1; j < 4; j++) {
			int result = lowerbound(mat[i], mat[j], m, INF);
			lb += result;
		}
	}
	return lb;
}

// returns delta1 = 1/6 (f(C1, C2) + f(C1, C3) + ... + f(C3, C4))
// scale: x288
int get_delta1(int m, const array<vector<int>, 4>& mat) {
	int delta1 = 0;
	for (int i = 0; i < 4; i++) {
		for (int j = i + 1; j < 4; j++) {
			int result = potential_f(mat[i], mat[j]);
			delta1 += result;
		}
	}
	return delta1;
}

// function to check if the matrix is in standard form
bool is_overtaken(int m, const array<vector<int>, 4>& mat, const array<vector<int>, 4>& mat_base) {
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < 4; j++) {
			if (mat[j][i] != mat_base[j][i]) {
				return mat[j][i] < mat_base[j][i];
			}
		}
	}
	return false;
}
bool is_standard(int m, const array<vector<int>, 4>& mat) {
	vector<int> p = {0, 1, 2, 3};
	do {
		for (int i = 0; i < 16; i++) {
			vector<int> h(m);
			for (int j = 0; j < 4; j++) {
				int f = (i >> (3 - j)) & 1;
				for (int k = 0; k < m; k++) {
					int z = lookup[f * 4 + mat[p[j]][k]]; // = nmat[j][k]
					h[k] += z << ((3 - j) * 2);
				}
			}
			sort(h.begin(), h.end());
			array<vector<int>, 4> nmat;
			for (int j = 0; j < 4; j++) {
				nmat[j].resize(m);
				for (int k = 0; k < m; k++) {
					nmat[j][k] = (h[k] >> ((3 - j) * 2)) & 3;
				}
			}
			if (is_overtaken(m, nmat, mat)) {
				return false;
			}
		}
	} while (next_permutation(p.begin(), p.end()));
	return true;
}

// brute force all state matrices that delta1 <= X/288
// where delta1 = 1/6 (f(C1, C2) + f(C1, C3) + ... + f(C3, C4))
void bruteforce(int X) {
	int64_t state1 = 0;
	int64_t state2 = 0;
	int64_t state3 = 0;

	auto dfs = [&](auto& self, int m, array<vector<int>, 4> mat) -> void {
		// calculate delta1
		state1++;
		bool valid = true;
		for (int i = 0; i < 4; i++) {
			if (find(mat[i].begin(), mat[i].end(), 1) == mat[i].end()) {
				valid = false; // 1 must appear in every row
				break;
			}
			if (find(mat[i].begin(), mat[i].end(), 2) == mat[i].end()) {
				valid = false; // 2 must appear in every row
				break;
			}
		}
		if (valid) {
			state2++;
			int delta1 = get_delta1(m, mat);
			if (delta1 <= X) {
				// valid state matrix found!
				state3++;
				cout << "m=" << m << " delta1=" << delta1 << endl;
				for (int i = 0; i < 4; i++) {
					for (int j = 0; j < m; j++) {
						cout << mat[i][j];
					}
					cout << endl;
				}
			}
		}

		// add a subsequent color
		for (int i = 0; i < 4; i++) {
			mat[i].push_back(-1);
		}
		for (int i = 1; i <= 254; i++) {
			for (int j = 0; j < 4; j++) {
				mat[j][m] = ((i >> ((3 - j) * 2)) & 3);
			}
			if (is_standard(m + 1, mat)) {
				int lb = get_lb(m + 1, mat);
				if (lb <= X) {
					self(self, m + 1, mat);
				}
			}
		}
	};

	// run the DFS
	dfs(dfs, 0, array<vector<int>, 4>());

	cerr << state1 << ' ' << state2 << ' ' << state3 << endl;
	cerr << "memo.size() = " << memo.size() << endl;
}

int main() {
	// the following result must be 17 as the minimum potential increase in one depth is 17/48
	// int result = lowerbound(vector<int>(), vector<int>(), 0, INF);
	// cout << result << endl;
	bruteforce(176); // 59/96 * 288 = 177
	return 0;
}