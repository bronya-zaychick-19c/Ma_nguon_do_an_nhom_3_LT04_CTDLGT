#include <iostream>
#include <fstream>
using namespace std;

// ================== CAU TRUC FRAME ==================
struct Frame {
    int n;
    int phase;      // 0, 1, 2
    long long f1;
};

// ================== STACK TU CAI ==================
struct Stack {
    Frame* data;    // mang chua frame
    int    cap;     // suc chua toi da
    int    top;     // chi so phan tu dinh, -1 = rong

    // Cap phat
    void init(int cap) {
        data = new Frame[cap];
        top  = -1;
    }

    // Giai phong
    void destroy() {
        delete[] data;
        data = nullptr;
        cap  = 0;
        top  = -1;
    }
    
    bool empty() const { return top < 0; }

    // Day vao dinh
    void push(const Frame& f) {	
        data[++top] = f;
    }

    // Lay ra khoi dinh
    void pop() { --top; }
};

// ================== HAM KHU DE QUY ==================
// Nhan stack tu ben ngoai. Yeu cau: stack da duoc init va dang rong.
long long solveIterative(int n0, Stack& st) {
    st.push({ n0, 0, 0 });
    long long ans = 0;
    while (!st.empty()) {
        int idx = st.top;                    // dung chi so, tranh tham chieu bi hong
        Frame& f = st.data[idx];
        if (f.n <= 1) {
            // BASE CASE
            ans = f.n;
            st.pop();}
        else if (f.phase == 0) {
            f.phase = 1;
            int newN = f.n - 1;              // tinh truoc khi push
            st.push({ newN, 0, 0 });}
        else if (f.phase == 1) {
            f.f1    = ans;
            f.phase = 2;
            int newN = f.n - 2;
            st.push({ newN, 0, 0 });}
        else {
            ans = f.f1 + ans;
            st.pop();}}
    return ans;
}

// ================== MAIN ==================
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
        fin.close();
        fout.close();
        return 0;
    }

    // Xay stack MOT LAN o ngoai
    Stack st;
    st.init(2 * (n > 0 ? n : 1) + 10);

    // Goi ham, truyen stack vao
    long long result = solveIterative(n, st);

    fout << result << "\n";

    // Don dep
    st.destroy();

    fin.close();
    fout.close();
    return 0;
}
