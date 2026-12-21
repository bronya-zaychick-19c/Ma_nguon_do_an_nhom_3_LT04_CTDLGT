#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int n;
int *arr, *X, *d;
ofstream fout;

void docFile(string tenFile) {
    ifstream fin(tenFile);

    if (!fin.is_open()) {
        cout << "Khong mo duoc file!";
        return;
    }

    fin >> n;

    arr = new int[n + 1];

    for (int i = 1; i <= n; i++) {
        fin >> arr[i];
    }

    cout << "Du lieu doc duoc:\n";
    cout << "n = " << n << '\n';

    for (int i = 1; i <= n; i++)
        cout << arr[i] << " ";
    cout << endl;

    fout << "n = " << n << '\n';
    for (int i = 1; i <= n; i++)
        fout << arr[i] << " ";
    fout << endl;

    fin.close();
}

void HoanVi(int k) {
    for (int i = 1; i <= n; i++)
        if (d[i] == 0) {
            X[k] = arr[i];
            d[i] = 1;

            if (k == n) {
                for (int j = 1; j <= n; j++) {
                    cout << X[j] << " ";
                    fout << X[j] << " ";
                }
                cout << endl;
                fout << endl;
            }
            else
                HoanVi(k + 1);

            d[i] = 0;
        }
}

int main() {
    fout.open("output.txt");

    docFile("input.txt");

    X = new int[n + 1];
    d = new int[n + 1];
    for (int i = 1; i <= n; i++)
        d[i] = 0;

    cout << "Cac hoan vi tao duoc la :" << endl;
    fout << "Cac hoan vi tao duoc la :" << endl;
    HoanVi(1);

    delete[] arr;
    delete[] X;
    delete[] d;
    fout.close();
    return 0;
}
