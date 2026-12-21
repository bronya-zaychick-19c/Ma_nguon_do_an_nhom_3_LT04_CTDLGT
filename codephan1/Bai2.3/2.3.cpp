#include <iostream>
#include <fstream>

using namespace std;

// Ham sap xep noi bot su dung mang tinh
void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false; 
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                // Tu doi cho khong dung thu vien algorithm
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break; // Thoat som neu mang da sap xep
    }
}

int main() {
    // Doc du lieu tu file input.txt
    ifstream cin("input.txt");
    // Ghi du lieu ra file output.txt
    ofstream cout("output.txt");

    if (!cin) {
        return 1; // Loi khong mo duoc file
    }

    int n;
    if (!(cin >> n)) return 0; // Xu ly test bien rong

    // Khai bao mang tinh voi kich thuoc toi da theo rang buoc
    int a[1005];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    bubbleSort(a, n);

    for (int i = 0; i < n; i++) {
        cout << a[i] << (i == n - 1 ? "" : " ");
    }
    cout << endl;

    cin.close();
    cout.close();

    return 0;
}
