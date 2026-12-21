#include <iostream>
using namespace std;

void thapHaNoi(int n, char A, char B, char C) {
   if (n == 0) {
        cout << " Khong thuc hien duoc " << endl;
        return;
     }
    if (n == 1) {
        cout << "Di chuyen dia 1 tu " << A << " sang " << C << endl;
        return; 
    }
    thapHaNoi(n - 1, A, C, B);
    cout << "Di chuyen dia " << n << " tu " << A << " sang " << C << endl;
    thapHaNoi(n - 1, B, A, C);
}

int main() {
    freopen("input1,1.txt", "r", stdin);
    freopen("output1,1.txt", "w", stdout);

    int n;
    while (cin >> n) {
        cout << "So dia: " << n << endl;      
        thapHaNoi(n, 'A', 'B', 'C');
        cout << endl;                          
    }
}