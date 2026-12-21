#include <iostream>
using namespace std;
void inMang(int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << "\n";
}

void InsertionSort(int a[], int n) {
    cout << "Mang ban dau: ";
    inMang(a, n);

    for (int i = 1; i < n; i++) {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
        cout << "Buoc " << i << " (chen " << x << "): ";
        inMang(a, n);
    }
}

int main() {
    freopen("input2,2.txt", "r", stdin);
    freopen("output2,2.txt", "w", stdout);
    int n;
    int a[10000]; 
    while (cin >> n) {                         
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }	
        cout << "So phan tu: " << n << endl;    
        InsertionSort(a, n);
        cout << endl;                  
    }
    return 0;
}
