#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
// Phát sinh mảng ngẫu nhiên N phần tử có thứ tự tăng dần
void PhatSinhMangTang(int a[], int N) {
    srand(time(0));
    a[0] = rand() % 100; // Phần tử đầu tiên ngẫu nhiên
    for(int i = 1; i < N; i++) {
    // Đảm bảo mảng tăng dần
    a[i] = a[i-1] + rand() % 20 + 1;
    }
}
// In các phần tử của mảng ra màn hình
void XuatMang(int a[], int N) {
    cout << "Mang: ";
    for(int i = 0; i < N; i++) 
    {
        cout << a[i] << " ";
    }
    cout << endl;
}
// Tìm kiếm tuyến tính với đếm số phép so sánh
int TimTuyenTinh(int a[], int N, int X, int &ss) {
 ss = 0;
 for(int i = 0; i < N; i++) {
 ss++; // Đếm phép so sánh
 if(a[i] == X) return i;
 }
 return -1;
}
// Tìm kiếm nhị phân với đếm số phép so sánh
int TimNhiPhan(int a[], int N, int X, int &ss) {
 int left = 0, right = N - 1;
 ss = 0;

 while(left <= right) {
 int mid = (left + right) / 2;
 ss++; // So sánh a[mid] với X

 if(a[mid] == X) return mid;
 else if(a[mid] < X) left = mid + 1;
 else right = mid - 1;
 }
 return -1;
}
// Tìm kiếm nội suy với đếm số phép so sánh
int TimNoiSuy(int a[], int N, int X, int &ss) {
    int left = 0, right = N - 1;
    ss = 0;

   while(left <= right && X >= a[left] && X <= a[right]) {
        if(left == right) {
            ss++;
            if(a[left] == X) return left;
            return -1;
        }

        int pos = left + ((X - a[left]) * (right - left)) / (a[right] - a[left]);
    ss++; // So sánh a[pos] với X

    if(a[pos] == X) return pos;
    else if(a[pos] < X) left = pos + 1;
    else right = pos - 1;
 }
    return -1;
}
int main() {
    const int N = 20;
    int a[N];
    int x;

PhatSinhMangTang(a, N);
XuatMang(a, N);

 cout << "Nhap gia tri can tim: ";
 cin >> x;

 cout << "\n=== KET QUA TIM KIEM CHI TIET ===" << endl;

 int ss1, ss2, ss3;

 int kq1 = TimTuyenTinh(a, N, x, ss1);
 if(kq1 != -1)
 cout << "Tim tuyen tinh: Vi tri " << kq1 << " (So phep so sanh: "
<< ss1 << ")" << endl;
 else
 cout << "Tim tuyen tinh: Khong tim thay (So phep so sanh: " << ss1
<< ")" << endl;

 int kq2 = TimNhiPhan(a, N, x, ss2);
 if(kq2 != -1)
 cout << "Tim nhi phan: Vi tri " << kq2 << " (So phep so sanh: " <<
ss2 << ")" << endl;
 else
 cout << "Tim nhi phan: Khong tim thay (So phep so sanh: " << ss2
<< ")" << endl;

 int kq3 = TimNoiSuy(a, N, x, ss3);
 if(kq3 != -1)
 cout << "Tim noi suy: Vi tri " << kq3 << " (So phep so sanh: " <<
ss3 << ")" << endl;
 else
 cout << "Tim noi suy: Khong tim thay (So phep so sanh: " << ss3 <<
")" << endl;

 // So sánh hiệu năng
 cout << "\n=== SO SANH HIEU NANG ===" << endl;
 cout << "Tim tuyen tinh: " << ss1 << " phep so sanh" << endl;
 cout << "Tim nhi phan: " << ss2 << " phep so sanh" << endl;
 cout << "Tim noi suy: " << ss3 << " phep so sanh" << endl;
    return 0;   
}