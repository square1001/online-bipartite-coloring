// function to calculate "potential_increase" for all state matrices in the input (for two potentials)

#include <array>
#include <string>
#include <vector>
#include <cassert>
#include <fstream>
#include <iostream>
#include <algorithm>
using namespace std;

string INPUT_FILE = "lb2-enumerate-result.txt";

const int INF = 1012345678;

// returns the first potential of a connected component
// scale: x24
int potential1(const vector<int>& C) {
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

// returns the second potential of a connected component
// scale: x24
int potential2(const vector<int>& C) {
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
	int result = x * 12 + (y + z) * 8;
	return result;
}

// function to merge two components in two ways (f = 0, 1)
constexpr array<int, 8> lookup = {0, 1, 2, 3, 0, 2, 1, 3};
vector<int> merge(const vector<int>& C0, const vector<int>& C1, int f) {
	assert(C0.size() == C1.size());
	int m = C0.size();
	vector<int> C2 = C0;
	for (int i = 0; i < m; i++) {
		C2[i] |= lookup[f * 4 + C1[i]];
	}
	return C2;
}

// returns the increase of the second potential when two components are merged
// corresponds to f(C0, C1)
// scale: x48
int potential2_f(const vector<int>& C0, const vector<int>& C1) {
	assert(C0.size() == C1.size());
	int base0 = potential2(C0);
	int base1 = potential2(C1);
	int potsum = 0;
	int m = C0.size();
	for (int i = 0; i < 2; i++) {
		vector<int> C2 = merge(C0, C1, i);
		int pot = potential2(C2);
		potsum += pot;
	}
	int result = potsum - (base0 + base1);
	return result;
}

// function to find all ways to color two extra vertices
vector<vector<int> > all_candidates(const vector<int>& C) {
	int m = C.size();
	bool f1 = (find(C.begin(), C.end(), 1) != C.end());
	bool f2 = (find(C.begin(), C.end(), 2) != C.end());
	vector<vector<int> > result;
	if (f1 && f2) {
		result.push_back(C);
	}
	if (!f1 && f2) {
		for (int i = 0; i < m; i++) {
			if (C[i] == 0) {
				result.push_back(C);
				result.back()[i] = 1;
			}
		}
		result.push_back(C);
		result.back().push_back(1);
	}
	if (f1 && !f2) {
		for (int i = 0; i < m; i++) {
			if (C[i] == 0) {
				result.push_back(C);
				result.back()[i] = 2;
			}
		}
		result.push_back(C);
		result.back().push_back(2);
	}
	if (!f1 && !f2) {
		for (int i = 0; i < m; i++) {
			for (int j = i + 1; j < m; j++) {
				if (C[i] == 0 && C[j] == 0) {
					result.push_back(C);
					result.back()[i] = 1;
					result.back()[j] = 2;
				}
			}
		}
		for (int i = 0; i < m; i++) {
			if (C[i] == 0) {
				result.push_back(C);
				result.back()[i] = 1;
				result.back().push_back(2);
			}
		}
		result.push_back(C);
		result.back().push_back(1);
		result.back().push_back(2);
	}
	return result;
}

// function to calculate "potential_increase"
// scale: x2304
int potential_increase(int m, const array<vector<int>, 4>& mat) {
	int base = 0;
	for (int i = 0; i < 4; i++) {
		base += potential1(mat[i]);
	}
	int x = 0; // scale: x2304
	for (int ways = 0; ways < 6; ways++) {
		array<vector<int>, 4> M;
		switch (ways) {
			case 0:
				M = {mat[0], mat[1], mat[2], mat[3]};
				break;
			case 1:
				M = {mat[0], mat[2], mat[1], mat[3]};
				break;
			case 2:
				M = {mat[0], mat[3], mat[1], mat[2]};
				break;
			case 3:
				M = {mat[1], mat[2], mat[0], mat[3]};
				break;
			case 4:
				M = {mat[1], mat[3], mat[0], mat[2]};
				break;
			case 5:
				M = {mat[2], mat[3], mat[0], mat[1]};
				break;
		}
		int a0 = 0; // scale: x384
		for (int f0 = 0; f0 < 2; f0++) {
			vector<int> C5X = merge(M[0], M[1], f0);
			vector<vector<int> > C5_cand = all_candidates(C5X);
			int pot5 = potential1(C5X);
			int b0 = INF; // scale: x192
			for (vector<int> C5 : C5_cand) {
				int a1 = 0; // scale: x192
				for (int f1 = 0; f1 < 2; f1++) {
					vector<int> C6X = merge(M[2], M[3], f1);
					C6X.resize(C5.size(), 0); // extra colors used in C5 must be considered
					vector<vector<int> > C6_cand = all_candidates(C6X);
					int pot6 = potential1(C6X);
					int delta1 = (pot5 + pot6) * 2 - base;
					int b1 = INF; // scale: x96
					for (vector<int> C6 : C6_cand) {
						vector<int> C5R = C5;
						C5R.resize(C6.size(), 0);
						int delta2 = potential2_f(C5R, C6);
						int a2 = delta1 + delta2 * 2; // scale: x96
						b1 = min(b1, a2);
					}
					a1 += b1;
				}
				b0 = min(b0, a1);
			}
			a0 += b0;
		}
		x += a0;
	}
	return x;
}

int main() {
	ifstream fin(INPUT_FILE);
	string m_str;
	while (fin >> m_str) {
		int m = stoi(m_str.substr(2));
		string delta_str;
		fin >> delta_str;
		array<vector<int>, 4> mat;
		for (int i = 0; i < 4; i++) {
			mat[i].resize(m);
			string row_str;
			fin >> row_str;
			for (int j = 0; j < m; j++) {
				mat[i][j] = int(row_str[j] - '0');
			}
		}
		int result = potential_increase(m, mat); // scale: x2304
		if (result <= 2184) {
			cout << "potential_increase=" << result << endl;
			cout << m_str << ' ' << delta_str << endl;
			for (int i = 0; i < 4; i++) {
				for (int j = 0; j < m; j++) {
					cout << mat[i][j];
				}
				cout << endl;
			}
		}
	}
	return 0;
}