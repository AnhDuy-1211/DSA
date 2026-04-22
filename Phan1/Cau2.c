#include <stdlib.h>
#include <time.h>
#include <stdio.h>
void PhatSinhMangNgauNhien(int a[], int N) {
    srand(time(0));
    for(int i = 0; i < N; i++) {
    a[i] = rand() % 100;
    }
}
void XuatMang(int a[], int N) {
    printf("Mang: ");
    for(int i = 0; i < N; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}
// Selection Sort - O(n²)
void SelectionSort(int a[], int N, int *ss, int *gan) {
    *ss = *gan = 0;
    for(int i = 0; i < N-1; i++) {
        int min_idx = i;
        for(int j = i+1; j < N; j++) {
            (*ss)++;
            if(a[j] < a[min_idx]) {
                min_idx = j;
            }
        }
        if(min_idx != i) {
            int temp = a[i];
            a[i] = a[min_idx];
            a[min_idx] = temp;
            (*gan) += 3; // 3 phép gán cho swap
        }
    }
}
int main() {
    int N = 10;
    int a[N], b[N];
    int ss, gan;    
    PhatSinhMangNgauNhien(a, N);
    printf("=== MANG VUA PHAT SINH ===\n");
    XuatMang(a, N);
    SelectionSort(a, N, &ss, &gan);
    printf("=== MANG SAU KHI SAP XEP ===\n");   
    XuatMang(a, N);
    printf("=== KET QUA ===\n");
    printf("So phep so sanh: %lld\n", ss);
    printf("So phep gan: %lld\n", gan);

    return 0;
}