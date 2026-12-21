#include <iostream>
#include <chrono>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;
using clk = chrono::steady_clock;


int *arr; // mảng động chứa các số được tạo sử dụng để chạy qua 4 thuật toán sắp xếp

// Các thuật toán sắp xếp

void Bubble_Sort( int arr[], int n ) {
    for(int i = 0;i < n-1; i++) {
       bool swapped = false;
       for( int j = 0;j < n - i -1 ;j++) 
           if( arr[j] > arr[j+1]) {
             swap(arr[j],arr[j+1]);
             swapped = true;
            }

       if(!swapped) break;
       
    }
}

void Selection_Sort( int arr[], int n ) {
    for(int i = 0;i < n-1; i++) {
       int min = i;
       for(int j = i + 1 ;j < n; j++) {
           if( arr[j] < arr[min])
               min = j;
        }
       swap(arr[i],arr[min]);
    }
}

void Insertion_Sort( int arr[], int n ) {
    for(int i = 1;i < n; i++) {
       int x = arr[i];
       int pos = i-1;
       while ( pos >= 0 && x < arr[pos]) {
             arr[pos +1] = arr[pos];
            --pos;
        }
       arr[pos+1] = x;
    }
}

int Partition (int arr[],int l,int r) {
     int pivot = arr[(l+r)/2];
     int i = l-1;
     int j= r+1;
     while(1){
        do
        {
            ++i;
        } while (arr[i] < pivot);
        do
        {
           --j;
        } while (arr[j] > pivot);
     
     if(i<j)
        swap( arr[i],arr[j]);
     else 
        return j;
    }
}


void Quick_Sort( int arr[], int l,int r ) {
     if( l < r){
        int p= Partition(arr,l,r);
        Quick_Sort(arr,l,p);
        Quick_Sort(arr,p+1,r);
    }
    
}

// Các hàm sinh ra dữ liệu test đo thời gian chạy ngẫu nhiên

int random_integer(int a,int b){
    return rand() % (b - a + 1) + a;
}

void generateArr(int n) {
    delete[] arr;
    arr = new int[n];
    for(int i = 0;i < n;i++)
       arr[i] = random_integer(0,RAND_MAX);
       
}

// Hàm sao chép mảng ban đầu sau khi chạy qua mỗi thuật toán sắp xếp


void copyArr(int temp[], int a[], int n) {
    for (int i = 0; i < n; i++)
        temp[i] = a[i];
}

// Hàm xuất mảng đã sắp xếp ra file text

void taoFile(string tenFile,int a[],int n){
    ofstream fout(tenFile);
   
    if (!fout.is_open()) {
        cout << "Khong mo duoc file!";
        return;
    }

    fout << n << "\n";
    for (int i = 0; i < n; i++) {
        if (i > 0) fout << ' '; 
        fout << a[i];
    }
    fout << "\n";
    cout << "Tao File chua cac so da sap xep thanh cong!\n";
}

// Hàm đo thời gian chạy với cùng một mảng sinh ngẫu nhiên,chạy qua 4 thuật toán sắp xếp

void timeSort(string tenFile,int n) {
    cout << "\nThoi gian chay cua cac thuat toan la:\n";
    int* tmp = new int[n];     // mảng tạm để sort

    // --- Bubble Sort ---
    copyArr(tmp, arr, n);      
    auto t0 = clk::now();
    Bubble_Sort(tmp, n);
    auto t1 = clk::now();
    cout << "Bubble Sort: " << chrono::duration<double, milli>(t1 - t0).count() << " ms\n";

    // --- Selection Sort ---
    copyArr(tmp, arr, n);     
    t0 = clk::now();
    Selection_Sort(tmp, n);
    t1 = clk::now();
    cout << "Selection Sort: " << chrono::duration<double, milli>(t1 - t0).count() << " ms\n";

    // --- Insertion Sort ---
    copyArr(tmp, arr, n);
    t0 = clk::now();
    Insertion_Sort(tmp, n);
    t1 = clk::now();
    cout << "Insertion Sort: " << chrono::duration<double, milli>(t1 - t0).count() << " ms\n";

    // --- Quick Sort ---
    copyArr(tmp, arr, n);
    t0 = clk::now();
    Quick_Sort(tmp, 0, n - 1);
    t1 = clk::now();
    cout << "Quick Sort: " << chrono::duration<double, milli>(t1 - t0).count() << " ms\n";
    taoFile(tenFile,tmp,n);

    delete[] tmp;              // giải phóng mảng tạm
}

// menu chương trình chính

void menuchuongtrinh(){
   while(1){
        cout << "-------------------------------------------------------------------------\n";
        cout << "Chuong trinh do thoi gian chay cua bon giai thuat sap xep! Moi nhap loai du lieu dau vao de do:\n";
        cout << "1. Ngau nhien\n";
        cout << "2. Tang dan theo thu tu\n";
        cout << "0. Thoat\n";
        cout << "--------------------------------------------------------------------------\n";
        cout << "Nhap lua chon chuc nang ban muon o day: ";
        int choice; cin >> choice;
        if(choice == 1){
            int soPhanTu;
            cout << "Nhap so luong phan tu can tao:";
            cin >> soPhanTu;
            generateArr(soPhanTu);
            string flieName;
            cout << "Nhap ten file chua cac phan tu sau khi sap xep thanh cong: ";
            cin.ignore();
            getline(cin,flieName);
            timeSort(flieName,soPhanTu);
           
        }
        else if(choice == 2) {
            int soPhanTu;
            cout << "Nhap so luong phan tu can tao:";
            cin >> soPhanTu;
            generateArr(soPhanTu);
            Quick_Sort(arr,0,soPhanTu-1);
            string fileName;
            cout << "Nhap ten file chua so phan tu vua tao: ";
            cin.ignore();
            getline(cin,fileName);
            timeSort(fileName,soPhanTu);
        }
        else if(choice == 0) 
             break;
          
    }
}

int main() {
    srand(time(NULL));
    menuchuongtrinh();
    delete[]arr;
	return 0;    
}
