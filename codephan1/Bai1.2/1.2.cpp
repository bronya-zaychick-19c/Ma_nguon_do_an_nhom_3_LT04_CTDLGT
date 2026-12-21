#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

vector<vector<long long> > memo;

long long C_naive(int n, int k) {
    if (k == 0 || k == n) return 1;
    return C_naive(n - 1, k - 1) + C_naive(n - 1, k);
}

long long C_memo(int n, int k) {
    if (k == 0 || k == n) return 1;
    if (memo[n][k] != -1) return memo[n][k];
    return memo[n][k] = C_memo(n - 1, k - 1)
                      + C_memo(n - 1, k);
}

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        cerr << "Khong mo duoc file input.txt!" << endl;
        return 1;
    }

    int n, k;
    while (fin >> n >> k) {
        memo.assign(n + 1, vector<long long>(k + 1, -1));

        fout << "n = " << n << ", k = " << k << endl;
        fout << "  C(" << n << "," << k << ") [memo]  = " << C_memo(n, k)  << endl;
        fout << "  C(" << n << "," << k << ") [naive] = " << C_naive(n, k) << endl;
        fout << endl;
    }

    fin.close();
    fout.close();
    return 0;
}
