#include <iostream>
#include <stdio.h>
#include <stdlib.h>
using namespace std;
void PhatSinhMang(int a[], int N) {
 srand(time(0));
 for(int i = 0; i < N; i++) {
 a[i] = rand() % 100;
 }
}

// Sinh mang tang dan
void PhatSinhMangTang(int a[], int N) {
    srand(time(0));
    a[0] = rand() % 5; // Start with a small value
    for(int i = 1; i < N; i++) {
        a[i] = a[i-1] + rand() % 5 + 1; // Ensure strictly increasing
    }
}
void XuatMang(int a[], int N) {
 cout << "Mang: ";
 for(int i = 0; i < N; i++) {
 cout << a[i] << " ";
 }
 cout << endl;
}
// Kiểm tra mảng tăng dần
bool KiemTraTang(int a[], int N) {
 for(int i = 1; i < N; i++) {
 if(a[i] < a[i-1]) return false;
 }
 return true;
}
// Kiểm tra mảng giảm dần
bool KiemTraGiam(int a[], int N) {
 for(int i = 1; i < N; i++) {
 if(a[i] > a[i-1]) return false;
 }
 return true;
}
// Tìm kiếm nhị phân cho mảng tăng dần
int TimNhiPhan(int a[], int N, int X, int &ss) {
    int left = 0, right = N - 1;
    ss = 0;

    while(left <= right) {
        int mid = (left + right) / 2;
        ss++;

        if(a[mid] == X) return mid;
        else if(a[mid] < X) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// Tìm kiếm nhị phân cho mảng giảm dần
int TimNhiPhan2(int a[], int N, int X, int &ss) {
    int left = 0, right = N - 1;
 ss = 0;

 while(left <= right) {
 int mid = (left + right) / 2;
 ss++;

 if(a[mid] == X) return mid;
 else if(a[mid] > X) left = mid + 1; // Ngược với mảng tăng
 else right = mid - 1;
 }
 return -1;
}
// Hàm tìm kiếm tuyến tính
int TimTuyenTinh(int a[], int N, int X, int &ss) {
    ss = 0;
    for (int i = 0; i < N; i++) {
        ss++;
        if (a[i] == X) return i;
    }
    return -1;
}
// Hàm tìm kiếm thông minh
int TimKiemThongMinh(int a[], int N, int X, int &ss) {
 if(KiemTraTang(a, N)) {
 cout << "Mang tang dan -> Su dung tim nhi phan" << endl;
 return TimNhiPhan(a, N, X, ss);
 }
 else if(KiemTraGiam(a, N)) {
 cout << "Mang giam dan -> Su dung tim nhi phan (dieu chinh)" <<
endl;
 return TimNhiPhan2(a, N, X, ss);
 }
 else {
 cout << "Mang khong co thu tu -> Su dung tim tuyen tinh" << endl;
 return TimTuyenTinh(a, N, X, ss);
 }
}



int main() {
 const int N = 20;
 int a[N];
 int x;
 char choice;

 cout << "Chon loai mang:" << endl;
 cout << "1. Mang tang dan" << endl;
 cout << "2. Mang giam dan" << endl;
 cout << "3. Mang ngau nhien" << endl;
 cout << "Lua chon: ";
 cin >> choice;

 switch(choice) {
 case '1':
 PhatSinhMangTang(a, N);
 break;
 case '2':
 // Tạo mảng giảm dần
 PhatSinhMangTang(a, N);
 // Đảo ngược để thành giảm dần
 for(int i = 0; i < N/2; i++) {
 swap(a[i], a[N-1-i]);
 }
// Ham xuat mang
// (Duplicate definition removed)

 XuatMang(a, N);
 case '3':
 PhatSinhMang(a, N);
 break;
 default:
 cout << "Lua chon khong hop le!" << endl;
 return 1;
 }

 XuatMang(a, N);

 // Kiểm tra loại mảng
 if(KiemTraTang(a, N)) cout << "Mang tang dan" << endl;
 else if(KiemTraGiam(a, N)) cout << "Mang giam dan" << endl;
 else cout << "Mang khong co thu tu" << endl;

 cout << "Nhap gia tri can tim: ";
 cin >> x;

 int ss;
 int kq = TimKiemThongMinh(a, N, x, ss);

 if(kq != -1)
 cout << "Tim thay tai vi tri " << kq << " (So phep so sanh: " <<
ss << ")" << endl;
 else
 cout << "Khong tim thay (So phep so sanh: " << ss << ")" << endl;

 return 0;
}
