#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void PhatSinhMang(int a[], int N) {
    srand(time(0));
    a[0] = rand() % 100; // Phần tử đầu tiên ngẫu nhiên

    for(int i = 1; i < N; i++) {
        a[i] = a[i-1] + rand() % 20 + 1;
    }
}
void XuatMang(int a[], int N) {
    printf("Mang: ");
    for(int i = 0; i < N; i++) {
        printf("%c ", a[i]);
    }
    printf("\n");
}
int main () {
    const int N = 100;
    int a[N];
    int x;
    PhatSinhMang(a, N);
    XuatMang(a, N);
}