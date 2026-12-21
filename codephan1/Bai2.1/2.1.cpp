#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;                        // gia su a[i] la nho nhat
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[minIdx])              // tim min cua doan [i..n-1]
                minIdx = j;
        if (minIdx != i)
            swap(a[i], a[minIdx]);             // dua min ve vi tri i
    }
}

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        cout << "Khong the mo file input.txt!\n";
        return 1;
    }

    int n;
    if (!(fin >> n)) {
        fout << "Loi doc du lieu!\n";
        return 1;
    }

    vector<int> a(n);
    for (int &x : a) fin >> x;

    selectionSort(a);

    // In ket qua (cach nhau boi dau cach)
    for (int i = 0; i < n; i++) {
        if (i) fout << " ";
        fout << a[i];
    }
    fout << "\n";

    fin.close();
    fout.close();
    return 0;
}

