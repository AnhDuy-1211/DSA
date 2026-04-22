
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <ctime>
#include <functional>
using namespace std;
// Selection Sort - O(n²)
void SelectionSort(int a[], int N, int &ss, int &gan) {
    ss = gan = 0;
    for(int i = 0; i < N-1; i++) {
        int min_idx = i;
        for(int j = i+1; j < N; j++) {
            ss++;
            if(a[j] < a[min_idx]) {
                min_idx = j;
            }
        }
        if(min_idx != i) {
            swap(a[i], a[min_idx]);
                gan += 3; // 3 phép gán cho swap
            }
        }
}
// Insertion Sort - O(n²)
void InsertionSort(int a[], int N, int &ss, int &gan) {
     ss = gan = 0;
    for(int i = 1; i < N; i++) {
        int key = a[i];
        gan++;
        int j = i - 1;
        while(j >= 0) {    
        ss++;
        if(a[j] > key) {
            a[j + 1] = a[j];
            gan++;
            j--;
        } 
         else {
            break;
        }
 }
     a[j + 1] = key;
    gan++;
    }
}
// Interchange Sort - O(n²)
void InterchangeSort(int a[], int N, int &ss, int &gan) {
    ss = gan = 0;
    for(int i = 0; i<N-1; i++)
    {
        for(int j = i+1; j<N; j++)
        {
            ss++;
            if(a[i]>a[j])
            {
                swap(a[i], a[j]);
                gan += 3;
            }
        }
    }
}
// Bubble Sort - O(n²)
void BubbleSort(int a[], int N, int &ss, int &gan) {
    ss = gan = 0;
    for(int i = 0; i < N-1; i++) {
        bool swapped = false;
        for(int j = 0; j < N-i-1; j++) {
            ss++;
            if(a[j] > a[j+1]) {
                swap(a[j], a[j+1]);
                gan += 3;
                swapped = true;
            }
        }
        if(!swapped) break; // Tối ưu hóa
    }
}
// Quick Sort - O(n log n) trung bình

void QuickSort(int a[], int low, int high, int &ss, int &gan) {
    if (low < high) {
        int pi = myPartition(a, low, high, ss, gan);
        QuickSort(a, low, pi - 1, ss, gan);
        QuickSort(a, pi + 1, high, ss, gan);
    }
}

int myPartition(int a[], int low, int high, int &ss, int &gan) {
    int pivot = a[high];
    gan++;
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        ss++;
        if (a[j] < pivot) {
            i++;
            swap(a[i], a[j]);
            gan += 3;
        }
    }
    swap(a[i + 1], a[high]);
    gan += 3;
    return (i + 1);
}
// Phát sinh mảng ngẫu nhiên
void PhatSinhMangNgauNhien(int a[], int N) {
 srand(time(0));
 for(int i = 0; i < N; i++) {
 a[i] = rand() % 1000;
 }
}
// Phát sinh mảng tăng dần
void PhatSinhMangTang(int a[], int N) {
 srand(time(0));
 a[0] = rand() % 100;
 for(int i = 1; i < N; i++) {
 a[i] = a[i-1] + rand() % 20 + 1;
 }
}
// Phát sinh mảng giảm dần
void PhatSinhMangGiam(int a[], int N) {
 PhatSinhMangTang(a, N);
 // Đảo ngược để thành giảm dần
 for(int i = 0; i < N/2; i++) {
 swap(a[i], a[N-1-i]);
 }
}
// Sao chép mảng để thử nghiệm
void SaoChepMang(int source[], int dest[], int N) {
 for(int i = 0; i < N; i++) {
 dest[i] = source[i];
 }
}
int main() {
 const int N = 100;
 int a[N], b[N];
 int ss, gan;

 cout << "=== THU NGHIEM CAC GIAI THUAT SAP XEP ===" << endl;

 // Bộ dữ liệu 1: Ngẫu nhiên
 cout << "\n1. BO DU LIEU NGAU NHIEN:" << endl;
 PhatSinhMangNgauNhien(a, N);
 SaoChepMang(a, b, N);
 cout << "Selection Sort: ";
 SelectionSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Insertion Sort: ";
 InsertionSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Interchange Sort: ";
 InterchangeSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Bubble Sort: ";
 BubbleSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Quick Sort: ";
 QuickSort(b, 0, N-1, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 // Bộ dữ liệu 2: Tăng dần
 cout << "\n2. BO DU LIEU TANG DAN:" << endl;
 PhatSinhMangTang(a, N);
 SaoChepMang(a, b, N);

 cout << "Selection Sort: ";
 SelectionSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Insertion Sort: ";
 InsertionSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Interchange Sort: ";
 InterchangeSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Bubble Sort: ";
 BubbleSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Quick Sort: ";
 QuickSort(b, 0, N-1, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;
  // Bộ dữ liệu 3: Giảm dần
 cout << "\n3. BO DU LIEU GIAM DAN:" << endl;
 PhatSinhMangGiam(a, N);
 SaoChepMang(a, b, N);

 cout << "Selection Sort: ";
 SelectionSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Insertion Sort: ";
 InsertionSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Interchange Sort: ";
 InterchangeSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Bubble Sort: ";
 BubbleSort(b, N, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 SaoChepMang(a, b, N);
 cout << "Quick Sort: ";
 QuickSort(b, 0, N-1, ss, gan);
 cout << "SS=" << ss << ", G=" << gan << endl;

 return 0;
}
