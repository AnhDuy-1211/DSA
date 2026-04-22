#include <time.h>
#include <stdio.h>
#include <stdlib.h>

void PhatSinhMangTang(int a[], int N) {
    srand(time(0));
    a[0] = rand() % 100; // Phần tử đầu tiên ngẫu nhiên

    for(int i = 1; i < N; i++) {
        // Đảm bảo mảng tăng dần
        a[i] = a[i-1] + rand() % 20 + 1;
    }
}
void XuatMang(int a[], int N) {
    printf("Mang: ");
    for(int i = 0; i < N; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}// Tìm kiếm tuyến tính(tuần tự) - O(n) 
int TimTuyenTinh(int a[], int N, int X, int *ss1) {
    *ss1 = 0;
    for(int i = 0; i < N; i++) 
    {
        (*ss1)++;
        if(a[i] == X) return i;
    }
    return -1; // Không tìm thấy
}
int TimNhiPhan(int a[], int N, int X, int *ss2) {

    int left = 0, right = N - 1;
        *ss2 = 0;   
    while(left <= right) 
    {
        int mid = (left + right) / 2;
                (*ss2)++;
        if(a[mid] == X) 
            return mid;
        else if(a[mid] < X) 
            left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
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
    int N = 10; // Kích thước mảng, bạn có thể thay đổi giá trị này
    int a[N];
    int x;
    int ss1, ss2; // Biến đếm số lần so sánh
    PhatSinhMangTang(a, N);
    XuatMang(a, N);

    printf("Nhap gia tri can tim: ");
    scanf("%d", &x);

    printf("=== KET QUA TIM KIEM ===\n");
    int kq1 = TimTuyenTinh(a, N, x, &ss1);
    if(kq1 != -1) {
        printf("Tim tuyen tinh: Tim thay %d tai vi tri %d\n", x, kq1);
    } else {
        printf("Khong tim thay %d trong mang\n", x);
    } 
    printf("So phep so sanh (tuyen tinh): %d\n", ss1);
    int kq2 = TimNhiPhan(a, N, x, &ss2);
    if(kq2 != -1) {
        printf("Tim nhi phan: Tim thay %d tai vi tri %d\n", x, kq2);
    } else {
        printf("Khong tim thay %d trong mang\n", x);
    }
    printf("So phep so sanh (nhi phan): %d\n", ss2);
    return 0;
}
