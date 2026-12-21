#include <iostream>
#include <fstream>
using namespace std;
// Hàm push: thêm x vào cuoi hàng doi
void push(int Q[], int &tail, int x) {
    Q[tail] = x;
    tail = tail + 1;
}
// Hàm pop: lay phan tu o dau hàng doi
int pop(int Q[], int &head) {
    int x = Q[head];
    head = head + 1;
    return x;
}
// Hàm empty: kiem tra hàng doi rong
bool empty(int head, int tail) {
    return head == tail;
}

int minSteps(int a, int b) {
    if (a >= b) return a - b;
    const int LIM = 2 * b + 5;
    
    int* dist = new int[LIM + 1];
    for (int i = 0; i <= LIM; ++i) dist[i] = -1;

    int* queue = new int[LIM + 1];
    int head = 0, tail = 0;

    dist[a] = 0;
    push(queue, tail, a);

    int result = -1;
    // Duyet BFS
    while (!empty(head, tail)) {
        int x = pop(queue, head);

        if (x == b) {
            result = dist[x];
            break;
        }

        int nxt[3] = { x * 2, x + 1, x - 1 };
        for (int i = 0; i < 3; ++i) {
            int y = nxt[i];
            if (y >= 0 && y <= LIM && dist[y] == -1) {
                dist[y] = dist[x] + 1;
                push(queue, tail, y);
            }
        }
    }
    
    delete[] dist;
    delete[] queue;

    return result;
}

int main() {
    
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    
    if (!fin.is_open()) {
        cout << "Khong the mo file input.txt!\n";
        return 1;
    }

    int a, b;
    
    if (fin >> a >> b) {
        fout << minSteps(a, b) << "\n";
    }


    fin.close();
    fout.close();
    
    return 0;
}
