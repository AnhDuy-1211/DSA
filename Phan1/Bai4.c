#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>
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
// Insertion Sort - O(n²)
void InsertionSort(int a[], int N, int *ss, int *gan) {
     *ss = *gan = 0;
    for(int i = 1; i < N; i++) {
        int key = a[i];
        (*gan)++;
        int j = i - 1;
        while(j >= 0) {    
        (*ss)++;
        if(a[j] > key) {
            a[j + 1] = a[j];
            (*gan)++;
            j--;
        } 
         else {
            break;
        }
 }
     a[j + 1] = key;
    (*gan)++;
    }
}
// Interchange Sort - O(n²)
void InterchangeSort(int a[], int N, int *ss, int *gan) {   
    *ss = *gan = 0;
    for(int i = 0; i<N-1; i++)
    {
        for(int j = i+1; j<N; j++)
        {
            (*ss)++;
            if(a[i]>a[j])
            {
                int temp = a[i];
                a[i] = a[j];
                a[j] = temp;
                (*gan) += 3;
            }
        }
    }
}
// Bubble Sort - O(n²)
void BubbleSort(int a[], int N, int *ss, int *gan) {
    *ss = *gan = 0;
    for(int i = 0; i < N-1; i++) {
        bool swapped = false;
        for(int j = 0; j < N-i-1; j++) {
            (*ss)++;
            if(a[j] > a[j+1]) {
                int temp = a[j];
                a[j] = a[j+1];
                a[j+1] = temp;
                (*gan) += 3;
                swapped = true;
            }
        }
        if(!swapped) break; // Mảng đã sắp xếp
    }
}
// Quick Sort - O(n log n) trung bình
void QuickSort(int a[], int low, int high, int *ss, int *gan) {
    if (low < high) {
        // Chọn pivot là phần tử cuối cùng
        int pivot = a[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            (*ss)++;
            if (a[j] < pivot) {
                i++;
                // Hoán đổi a[i] và a[j]
                int temp = a[i];
                a[i] = a[j];
                a[j] = temp;
                (*gan) += 3; // 3 phép gán cho swap
            }
        }
        // Đặt pivot vào vị trí đúng
        int temp = a[i + 1];
        a[i + 1] = a[high];
        a[high] = temp;
        (*gan) += 3; // 3 phép gán cho swap

        int pi = i + 1;

        // Đệ quy sắp xếp các phần tử bên trái và bên phải pivot
        QuickSort(a, low, pi - 1, ss, gan);
        QuickSort(a, pi + 1, high, ss, gan);
    }
}
int main() {
    int N = 10;
    int a[N], b[N];
    int ss, gan;    
    printf("=== THU NGHIEM CAC GIAI THUAT SAP XEP ===\n");
    PhatSinhMangNgauNhien(a, N);
    XuatMang(a, N);
    for(int i = 0; i < N; i++) {
        b[i] = a[i];
    }
    printf("\nSelection Sort:\n");
    SelectionSort(b, N, &ss, &gan);
    XuatMang(b, N);
    printf("So phep so sanh: %d, So phep gan: %d\n", ss, gan);
    for(int i = 0; i < N; i++) {
        b[i] = a[i];
    }
    printf("\nInsertion Sort:\n");
    InsertionSort(b, N, &ss, &gan);
    XuatMang(b, N);
    printf("So phep so sanh: %d, So phep gan: %d\n", ss, gan);
    for(int i = 0; i < N; i++) {
        b[i] = a[i];
    }
    printf("\nInterchange Sort:\n");
    InterchangeSort(b, N, &ss, &gan);
    XuatMang(b, N);
    printf("So phep so sanh: %d, So phep gan: %d\n", ss, gan);
    for(int i = 0; i < N; i++) {
        b[i] = a[i];
    }
    printf("\nBubble Sort:\n");
    BubbleSort(b, N, &ss, &gan);
    XuatMang(b, N);
    printf("So phep so sanh: %d, So phep gan: %d\n", ss, gan);
    for(int i = 0; i < N; i++) {
        b[i] = a[i];
    }
    printf("\nQuick Sort:\n");
    QuickSort(b, 0, N-1, &ss, &gan);
    XuatMang(b, N);
    printf("So phep so sanh: %d, So phep gan: %d\n", ss, gan);
    return 0;
    
}