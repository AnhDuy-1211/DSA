#include <iostream>
using namespace std;
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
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
	printf("Mang: ");
	for(int i = 0; i < N; i++) {
		printf("%d ", a[i]);
	}
	printf("\n");
}
int TimTuyenTinh(int a[], int N, int X) {
 for(int i = 0; i < N; i++) {
 if(a[i] == X) return i;
 }
 return -1; // Không tìm thấy
}
// Tìm kiếm nhị phân - O(log n) - yêu cầu mảng đã sắp xếp
int TimNhiPhan(int a[], int N, int X) {
 int left = 0, right = N - 1;

 while(left <= right) {
 int mid = (left + right) / 2;

 if(a[mid] == X) return mid;
 else if(a[mid] < X) left = mid + 1;
 else right = mid - 1;
 }
 return -1;
}
// Tìm kiếm nội suy - O(log log n) - hiệu quả với dữ liệu phân bố đều
int TimNoiSuy(int a[], int N, int X) {
 int left = 0, right = N - 1;

 while(left <= right && X >= a[left] && X <= a[right]) {
 if(left == right) {
 if(a[left] == X) return left;
 return -1;
 }

 // Công thức nội suy
 int pos = left + ((X - a[left]) * (right - left)) / (a[right] -
a[left]);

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

 // Phát sinh mảng
 PhatSinhMangTang(a, N);
 XuatMang(a, N);

 // Nhập giá trị cần tìm
// Nhập giá trị cần tìm
	printf("Nhap gia tri can tim: ");
	scanf("%d", &x);
 // Tìm kiếm bằng 3 phương pháp
	cout << "\n=== KET QUA TIM KIEM ===" << endl;
printf("\n=== KET QUA TIM KIEM ===\n");

int kq1 = TimTuyenTinh(a, N, x);
if(kq1 != -1)
	cout << "Tim tuyen tinh: Tim thay tai vi tri " << kq1 << endl;
else
	cout << "Tim tuyen tinh: Khong tim thay" << endl;

int kq2 = TimNhiPhan(a, N, x);
if(kq2 != -1)
	cout << "Tim nhi phan: Tim thay tai vi tri " << kq2 << endl;
else
	cout << "Tim nhi phan: Khong tim thay" << endl;

int kq3 = TimNoiSuy(a, N, x);
if(kq3 != -1)
	cout << "Tim noi suy: Tim thay tai vi tri " << kq3 << endl;
else
	cout << "Tim noi suy: Khong tim thay" << endl;
 return 0;
}
