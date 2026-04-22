#include <stdio.h>
#include <stdlib.h>

// Cấu trúc node
typedef struct NODE {
	int data;
	struct NODE *Next;
} NODE;

// Cấu trúc danh sách
typedef struct LIST {
	NODE *Head;
	NODE *Tail;
} LIST;
// Khởi tạo danh sách
void KhoiTao(LIST *l) {
	l->Head = l->Tail = NULL;
}
// Tạo node
NODE* TaoNode(int x) {
	NODE* p = (NODE*)malloc(sizeof(NODE));
	p->data = x;
	p->Next = NULL;
	return p;
}
// Thêm node vào đầu danh sách
void ThemDau(LIST *l, int x) {
	NODE* p = TaoNode(x);
	if (l->Head == NULL) {
		l->Head = l->Tail = p;
	} else {
		p->Next = l->Head;
		l->Head = p;
	}
}
// Thêm node vào cuối danh sách
void ThemCuoi(LIST *l, int x) {
    NODE* p = TaoNode(x);
    if (l->Head == NULL) {
        l->Head = l->Tail = p;
    } else {
        l->Tail->Next = p;
        l->Tail = p;
    }
}   
// In danh sách
void InDS(LIST l) {
    NODE* p = l.Head;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->Next;
    }
    printf("\n");
}
// kiểm tra số nguyên tố
int KiemTraNguyenTo(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}
// tìm số nguyên tố lớn nhất trong danh sách
int TimNguyenToLonNhat(LIST l) {
    int max = -1;
    NODE* p = l.Head;
    while (p != NULL) {
        if (KiemTraNguyenTo(p->data) && p->data > max) {
            max = p->data;
        }
        p = p->Next;
    }
    return max;
}
// Đếm số nguyên tố trong danh sách
int DemNguyenTo(LIST l) {
    int dem = 0;
    NODE* p = l.Head;
    while (p != NULL) {
        if (KiemTraNguyenTo(p->data)) {
            dem++;
        }
        p = p->Next;
    }
    return dem;
}
// Liệt kê các số chẵn trong danh sách
void LietKeSoChan(LIST l) {
    NODE* p = l.Head;
    printf("Cac so chan trong danh sach: ");
    while (p != NULL) {
        if (p->data % 2 == 0) {
            printf("%d ", p->data);
        }
        p = p->Next;
    }
    printf("\n");
}
// Xoá phần tử nhỏ nhất trong danh sách
void XoaPhanTuNhoNhat(LIST *l) {
    if (l->Head == NULL) return; // Danh sách rỗng

    // Tìm node có giá trị nhỏ nhất
    NODE *p = l->Head;
    NODE *minNode = l->Head;
    NODE *prevMin = NULL;
    NODE *prev = NULL;

    while (p != NULL) {
        if (p->data < minNode->data) {
            minNode = p;
            prevMin = prev;
        }
        prev = p;
        p = p->Next;
    }

    // Xoá minNode
    if (prevMin == NULL) { // minNode là Head
        l->Head = minNode->Next;
        if (l->Head == NULL) { // Danh sách chỉ có 1 phần tử
            l->Tail = NULL;
        }
    } else {
        prevMin->Next = minNode->Next;
        if (minNode == l->Tail) { // minNode là Tail
            l->Tail = prevMin;
        }
    }
    free(minNode);
}
// Tách danh sách thành 2 danh sách 
void TachDanhSach(LIST l, LIST *l1, LIST *l2) {
    KhoiTao(l1);
    KhoiTao(l2);
    NODE* p = l.Head;
    while (p != NULL) {
        if (p->data % 2 == 0) {
            ThemCuoi(l1, p->data);
        } else {
            ThemCuoi(l2, p->data);
        }
        p = p->Next;
    }
}
void isEmpty(LIST l) {
    if (l.Head == NULL && l.Tail == NULL) {
        printf("Danh sach rong.\n");
    } else {
        printf("Danh sach khong rong.\n");
    }
}
void maxMin(LIST l, int *max, int *min) {
    if (l.Head == NULL && l.Tail == NULL) return; // Danh sách rỗng

    *max = l.Head->data;
    *min = l.Head->data;
    NODE* p = l.Head->Next;

    while (p != NULL) {
        if (p->data > *max) {
            *max = p->data;
        }
        if (p->data < *min) {
            *min = p->data;
        }
        p = p->Next;
    }
}
// Hàm main chính
int main() {
    LIST l;
    KhoiTao(&l);
    
    int choice, x;
    do {
        printf("\n--- MENU ---\n");
        printf("1. Them vao dau danh sach\n");
        printf("2. Them vao cuoi danh sach\n");
        printf("3. In danh sach\n");
        printf("4. Tim so nguyen to lon nhat\n");
        printf("5. Dem so nguyen to\n");
        printf("6. Liet ke cac so chan\n");
        printf("7. Xoa phan tu nho nhat\n");
        printf("8. Tach danh sach thanh 2 danh sach chan le\n");
        printf("9. Kiem tra danh sach rong\n");
        printf("10. Tim gia tri max, min trong danh sach\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Nhap gia tri can them vao dau: ");
                scanf("%d", &x);
                ThemDau(&l, x);
                break;
            case 2:
                printf("Nhap gia tri can them vao cuoi: ");
                scanf("%d", &x);
                ThemCuoi(&l, x);
                break;
            case 3:
                InDS(l);
                break;
            case 4: {
                int maxPrime = TimNguyenToLonNhat(l);
                if (maxPrime != -1) {
                    printf("So nguyen to lon nhat trong danh sach la: %d\n", maxPrime);
                } else {
                    printf("Khong co so nguyen to trong danh sach.\n");
                }
                break;
            }
            case 5: {
                int count = DemNguyenTo(l);
                printf("So luong so nguyen to trong danh sach la: %d\n", count);
                break;
            }
            case 6:
                LietKeSoChan(l);
                break;
            case 7:
                XoaPhanTuNhoNhat(&l);
                printf("Da xoa phan tu nho nhat trong danh sach.\n");
                break;
            case 8: {
                LIST l1, l2;
                TachDanhSach(l, &l1, &l2);
                printf("Danh sach cac so chan:\n");
                InDS(l1);
                printf("Danh sach cac so le:\n");
                InDS(l2);
                break;
            }
            case 9:
                isEmpty(l);
                break;
            case 10: {
                int max, min;
                maxMin(l, &max, &min);
                printf("Gia tri max trong danh sach la: %d\n", max);
                printf("Gia tri min trong danh sach la: %d\n", min);
                break;
            }
            case 0:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long thu lai.\n");
        }
    } while (choice != 0);

    return 0;
}