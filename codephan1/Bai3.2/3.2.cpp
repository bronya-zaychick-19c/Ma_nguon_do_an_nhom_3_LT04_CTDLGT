#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX = 1000;

// Cau truc ngan xep bang mang
struct Stack {
    int arr[MAX];
    int top;
};

// Khoi tao ngan xep rong
void init(Stack &s) {
    s.top = -1;
}

// Kiem tra ngan xep rong
bool isEmpty(Stack s) {
    return s.top == -1;
}

// Kiem tra ngan xep day
bool isFull(Stack s) {
    return s.top == MAX - 1;
}

// Them phan tu vao dinh
void push(Stack &s, int x) {
    if (isFull(s)) {
        return; // Bo qua neu ngan xep day
    }
    s.top++;
    s.arr[s.top] = x;
}

// Lay phan tu ra khoi dinh
int pop(Stack &s) {
    // Khong can kiem tra isEmpty o day nua vi ben ngoai da kiem tra roi
    int val = s.arr[s.top];
    s.top--;
    return val;
}

int main() {
    // Mo file input.txt de doc
    ifstream fin("input.txt");
    // Mo file output.txt de ghi
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        cout << "Khong the mo file input.txt" << endl;
        return 1;
    }
    
    Stack s;
    init(s);
    
    int N;
    fin >> N; // Doc so luong thao tac
    
    for (int i = 0; i < N; i++) {
        string command;
        fin >> command;
        
        if (command == "PUSH") {
            int x;
            fin >> x;
            push(s, x);
        } 
        else if (command == "POP") {
            // KIEM TRA RONG TRUOC KHI POP
            if (isEmpty(s)) {
                fout << "Empty\n";
            } else {
                int val = pop(s);
                fout << val << "\n";
            }
        }
    }
    
    // Dong file
    fin.close();
    fout.close();
    cout << "Da xu ly xong, kiem tra file output.txt" << endl;
    
    return 0;
}
