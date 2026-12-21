#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

// ===== Ngan xep tu cai dat bang mang =====
const int MAXN = 100005;

struct Stack {
    char a[MAXN];
    int topIdx;                           // chi so phan tu tren cung
    Stack() { topIdx = -1; }
    bool empty() { return topIdx == -1; }
    void push(char c) { a[++topIdx] = c; }
    void pop() { topIdx--; }
    char top() { return a[topIdx]; }
};

int prec(char op) {                       // do uu tien cua toan tu
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;                             // '(' co uu tien thap nhat
}

bool rightAssoc(char op) { return op == '^'; }   // chi ^ ket hop phai

string infixToPostfix(const string& s) {
    Stack st;                             // ngan xep chua toan tu va '('
    string out;                           // chuoi hau to
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (isspace(c)) continue;         // bo qua khoang trang
        if (isalnum(c)) {                 // toan hang (so / ten bien)
            while (i < s.size() && isalnum(s[i])) out += s[i++];
            out += ' ';
            i--;
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.empty() && st.top() != '(') { // pop den '('
                out += st.top(); out += ' '; st.pop();
            }
            if (!st.empty()) st.pop();    // bo '('
        } else {                          // c la toan tu
            while (!st.empty() && st.top() != '(' &&
                   (prec(st.top()) > prec(c) ||
                   (prec(st.top()) == prec(c) &&
                    !rightAssoc(c)))) {
                out += st.top(); out += ' '; st.pop();
            }
            st.push(c);
        }
    }
    while (!st.empty()) {                 // dua not toan tu con lai
        out += st.top(); out += ' '; st.pop();
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    return out;
}

int main() {
    // Mo file input.txt de doc va output.txt de ghi
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        cout << "Khong the mo file input.txt!\n";
        return 1;
    }

    string s;
    // Doc tung dong trong file (ho tro nhieu test case)
    while (getline(fin, s)) {
        if (s.empty()) continue; // Bo qua dong trong
        fout << infixToPostfix(s) << "\n";
    }

    // Dong file
    fin.close();
    fout.close();
    return 0;
}
