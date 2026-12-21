#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct node{
    int data;
    node *next;
};


node *makeNode(int x){
    node *newNode = new node();
    newNode->data = x;
    newNode->next = NULL;
    return newNode;
}

void push(node **top, int x){
    node *newNode = makeNode(x);
    newNode->next = *top;
    *top = newNode;
}

void pop(node **top){
    if((*top) != NULL){
        node *tmp = *top;
        (*top) = tmp->next;
        delete tmp;
    }
}

int Top(node *top){
    if(top != NULL)
        return top->data;
    return -1;
}

int size(node *top){
    int ans = 0;
    while(top != NULL){
        ++ans;
        top = top->next;
    }
    return ans;
}

bool docFile(node **top, const string &tenFile){
    ifstream fin(tenFile.c_str());
    if(!fin.is_open()){
        cout << "Khong mo duoc file: " << tenFile << endl;
        return false;
    }
    int x, dem = 0;
    while(fin >> x){
        push(top, x);
        ++dem;
    }
    fin.close();
    cout << "Da doc " << dem << " phan tu tu file " << tenFile << endl;
    return true;
}

int main(){
    node *st = NULL;
    while(1){
        cout << "-------------------------------\n";
        cout << "1. push\n";
        cout << "2. pop\n";
        cout << "3. top\n";
        cout << "4. size\n";
        cout << "5. Doc du lieu tu file\n";
        cout << "0. Thoat\n";
        cout << "-------------------------------\n";
        int lc; cin >> lc;
        if(lc == 1){
            int x; cout << "Nhap x :" ; cin >> x;
            push(&st, x);
            cout<<"Push thành công!"<<endl;
        }
        else if(lc == 2){
            pop(&st);
            cout<<"Pop thành công!"<<endl;
        }
        else if(lc == 3){
            if(st == NULL) cout << "EMPTY\n";
            else
                cout <<"top="<< Top(st) << endl;
        }
        else if(lc == 4){
            cout <<"size="<< size(st) << endl;
        }
        else if(lc == 5){
            string tenFile;
            cout << "Nhap ten file (vi du: data.txt): ";
            cin >> tenFile;
            docFile(&st, tenFile);
        }
        else{
            break;
        }
    }
}

