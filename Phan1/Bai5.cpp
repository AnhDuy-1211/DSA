#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;
// Định nghĩa cấu trúc sinh viên
struct ttsinhvien {
 char MSSV[10];
 char HoTen[50];
 float DiemTB;
 char Lop[10];
};
typedef ttsinhvien SINHVIEN;
// Hàm nhập thông tin một sinh viên
void NhapSV(SINHVIEN &sv) {
 cout << "Nhap MSSV: ";
 cin.ignore();
 cin.getline(sv.MSSV, 10);

 cout << "Nhap ho ten: ";
 cin.getline(sv.HoTen, 50);

 cout << "Nhap diem trung binh: ";
 cin >> sv.DiemTB;

 cout << "Nhap lop: ";
 cin.ignore();
 cin.getline(sv.Lop, 10);
}
// Hàm xuất thông tin một sinh viên
void XuatSV(SINHVIEN sv) {
 cout << setw(10) << sv.MSSV;
  cout << setw(25) << sv.HoTen;
 cout << setw(10) << fixed << setprecision(2) << sv.DiemTB;
 cout << setw(10) << sv.Lop << endl;
}
// Hàm nhập danh sách sinh viên
void NhapDSSV(SINHVIEN dssv[], int &n) {
 cout << "Nhap so luong sinh vien: ";
 cin >> n;

 for(int i = 0; i < n; i++) {
 cout << "\nNhap thong tin sinh vien thu " << i+1 << ":" << endl;
 NhapSV(dssv[i]);
 }
}
// Hàm xuất danh sách sinh viên
void XuatDSSV(SINHVIEN dssv[], int n) {
 cout << "\nDANH SACH SINH VIEN:" << endl;
 cout << setw(10) << "MSSV";
 cout << setw(25) << "Ho Ten";
 cout << setw(10) << "Diem TB";
 cout << setw(10) << "Lop" << endl;
 cout << string(55, '-') << endl;

 for(int i = 0; i < n; i++) {
 XuatSV(dssv[i]);
 }
}
// Hàm tìm sinh viên theo MSSV
int TimSV(SINHVIEN dssv[], int n, char mssv[]) {
 for(int i = 0; i < n; i++) {
 if(strcmp(dssv[i].MSSV, mssv) == 0) {
 return i;
 }
 }
 return -1;
}
// Hàm xóa sinh viên theo MSSV
void XoaSV(SINHVIEN dssv[], int &n, char mssv[]) {
 int pos = TimSV(dssv, n, mssv);
 if(pos == -1) {
 cout << "Khong tim thay sinh vien!" << endl;
 return;
 }

 // Dịch chuyển các phần tử
 for(int i = pos; i < n-1; i++) {
 dssv[i] = dssv[i+1];
 }
 n--;
 cout << "Da xoa sinh vien thanh cong!" << endl;
}
// Sắp xếp theo điểm trung bình (Insertion Sort)
void SapTheoDTB(SINHVIEN dssv[], int n) {
 for(int i = 1; i < n; i++) {
 SINHVIEN key = dssv[i];
 int j = i - 1;

 while(j >= 0 && dssv[j].DiemTB < key.DiemTB) {
 dssv[j + 1] = dssv[j];
 j--;
 }
 dssv[j + 1] = key;
 }
 cout << "Da sap xep theo diem trung binh (cao -> thap)!" << endl;
}
// Sắp xếp theo họ tên (Selection Sort)
void SapTheoHoTen(SINHVIEN dssv[], int n) {
 for(int i = 0; i < n-1; i++) {
 int min_idx = i;
 for(int j = i+1; j < n; j++) {
 if(strcmp(dssv[j].HoTen, dssv[min_idx].HoTen) < 0) {
 min_idx = j;
 }
 }
 if(min_idx != i) {
 swap(dssv[i], dssv[min_idx]);
 }
 }
 cout << "Da sap xep theo ho ten (A-Z)!" << endl;
}
// Hàm tìm kiếm sinh viên theo tên
void TimTheoTen(SINHVIEN dssv[], int n, char ten[]) {
 bool found = false;
 cout << "\nKet qua tim kiem:" << endl;

 for(int i = 0; i < n; i++) {
 if(strstr(dssv[i].HoTen, ten) != NULL) {
 if(!found) {
 cout << setw(10) << "MSSV";
 cout << setw(25) << "Ho Ten";
 cout << setw(10) << "Diem TB";
 cout << setw(10) << "Lop" << endl;
 cout << string(55, '-') << endl;
 found = true;
 }
 XuatSV(dssv[i]);
 }
 }

 if(!found) {
 cout << "Khong tim thay sinh vien nao!" << endl;
 }
}
int main() {
 SINHVIEN dssv[100];
 int n = 0;
 char choice;

 do {
 cout << "\n=== MENU QUAN LY SINH VIEN ===" << endl;
 cout << "1. Nhap danh sach sinh vien" << endl;
 cout << "2. Xuat danh sach sinh vien" << endl;
 cout << "3. Them sinh vien" << endl;
 cout << "4. Xoa sinh vien" << endl;
 cout << "5. Tim kiem sinh vien" << endl;
 cout << "6. Sap xep theo diem TB" << endl;
 cout << "7. Sap xep theo ho ten" << endl;
 cout << "8. Thong ke" << endl;
 cout << "0. Thoat" << endl;
 cout << "Lua chon: ";
 cin >> choice;

 switch(choice) {
 case '1':
 NhapDSSV(dssv, n);
 break;
 case '2':
 if(n > 0) XuatDSSV(dssv, n);
 else cout << "Danh sach trong!" << endl;
 break;
 case '3':
 if(n < 100) {
 cout << "Nhap thong tin sinh vien moi:" << endl;
 NhapSV(dssv[n]);
 n++;
 cout << "Da them sinh vien thanh cong!" << endl;
 } else {
 cout << "Danh sach day!" << endl;
 }
 break;
 case '4': {
 if(n > 0) {
 char mssv[10];
 cout << "Nhap MSSV can xoa: ";
 cin.ignore();
cin.getline(mssv, 10);
 XoaSV(dssv, n, mssv);
 } else {
 cout << "Danh sach trong!" << endl;
 }
 break;
}
case '5': {
 if(n > 0) {
 char ten[50];
 cout << "Nhap ten can tim: ";
 cin.ignore();
cin.getline(ten, 50);
 TimTheoTen(dssv, n, ten);
 } else {
 cout << "Danh sach trong!" << endl;
 }
 break;
 }
 case '6':
 if(n > 0) SapTheoDTB(dssv, n);
 else cout << "Danh sach trong!" << endl;
 break;
 case '7':
 if(n > 0) SapTheoHoTen(dssv, n);
 else cout << "Danh sach trong!" << endl;
 break;
 case '8':
 if(n > 0) {
 cout << "\n=== THONG KE ===" << endl;
 cout << "Tong so sinh vien: " << n << endl;

float tongDiem = 0;
 for(int i = 0; i < n; i++) {
 tongDiem += dssv[i].DiemTB;
 }
 cout << "Diem trung binh chung: " << fixed <<
setprecision(2) << tongDiem/n << endl;
 } else {
 cout << "Danh sach trong!" << endl;
 }
 break;
 case '0':
 cout << "Tam biet!" << endl;
 break;
 default:
 cout << "Lua chon khong hop le!" << endl;
 }
 } while(choice != '0');

 return 0;
}