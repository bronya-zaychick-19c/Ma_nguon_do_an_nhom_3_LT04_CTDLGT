#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// Phan hoach kieu Lomuto, tra ve vi tri cuoi cung cua chot
int partitionLomuto(vector<int>& a, int l, int r) {
    int pivot = a[r];                  // chon phan tu cuoi lam chot
    int i = l - 1;                     // i: bien phai vung <= chot
    for (int j = l; j < r; j++) {
        if (a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);          // dua a[j] vao vung <= chot
        }
    }
    swap(a[i + 1], a[r]);              // dat chot vao dung vi tri
    return i + 1;
}

void quickSort(vector<int>& a, int l, int r) {
    if (l >= r) return;                // doan rong/1 phan tu: xong
    int p = partitionLomuto(a, l, r);  // chia doan quanh chot
    quickSort(a, l, p - 1);            // sap xep nua trai
    quickSort(a, p + 1, r);            // sap xep nua phai
}

int main() {
    // Mo file de doc va ghi du lieu
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        cout << "Khong the mo file input.txt!\n";
        return 1;
    }

    int n;
    // Doc so luong phan tu
    if (!(fin >> n)) {
        fout << "Loi doc du lieu!\n";
        return 1;
    }

    vector<int> a(n);
    // Doc cac phan tu
    for (int &x : a) {
        fin >> x;
    }

    // Goi ham sap xep
    quickSort(a, 0, n - 1);

    // Ghi ket qua ra file (cach nhau boi dau cach)
    for (int i = 0; i < n; i++) {
        if (i) fout << " ";
        fout << a[i];
    }
    fout << "\n";

    fin.close();
    fout.close();
    return 0;
}

