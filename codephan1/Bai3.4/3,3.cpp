#include <iostream>
#include <string>
using namespace std;

class Stack {
private:
	int data[10000];
    int topIdx;
    
public:
   Stack() {
        topIdx = -1;}
    void push(int x) { data[++topIdx] = x; }
    int pop()        { return data[topIdx--]; }
    int top()        { return data[topIdx]; }
    bool empty()     { return topIdx == -1; }

    void print() {
        cout << "   Stack: [";
        for (int i = 0; i <= topIdx; i++) {
            cout << data[i];
            if (i < topIdx) cout << ", ";
        }
        cout << "]\n";
    }
};

int TinhGiaTriHauTo(string s) {
    Stack S;
    int step = 1;

    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (c == ' ') continue;

        if (c >= '0' && c <= '9') {
            int num = 0;
            while (i < (int)s.length() && s[i] >= '0' && s[i] <= '9') {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            i--;
            S.push(num);
            cout << "Buoc " << step++ << ": doc so " << num << " -> push\n";
            S.print();
        }
        else {
            int op2 = S.top(); S.pop();
            int op1 = S.top(); S.pop();
            int kq = 0;
            char dau = c;

            if (c == '+')      kq = op1 + op2;
            else if (c == '-') kq = op1 - op2;
            else if (c == '*') kq = op1 * op2;
            else if (c == '/') kq = op1 / op2;

            cout << "Buoc " << step++ << ": gap '" << dau << "' -> pop "
                 << op2 << " va " << op1
                 << ", tinh " << op1 << " " << dau << " " << op2
                 << " = " << kq << " -> push\n";
            S.push(kq);
            S.print();
        }
    }
    return S.top();
}

int main() {
    freopen("input3,3.txt", "r", stdin);
    freopen("output3,3.txt", "w", stdout);

    string s;
    while (getline(cin, s)) {
        if (s.empty()) continue;
        cout << "Bieu thuc hau to: " << s << "\n";
        int kq = TinhGiaTriHauTo(s);
        cout << "=> KET QUA = " << kq << "\n\n";
    }
    return 0;
}
