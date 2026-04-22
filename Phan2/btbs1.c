#include <stdio.h>
#include <stdlib.h>

// Cấu trúc node
typedef struct NODE {
	int data;
	struct NODE *Next;
} NODE;

// Cấu trúc danh sách
typedef struct LIST {
	NODE *pHead;
	NODE *pTail;
} LIST;
// Khởi tạo danh sách
void KhoiTao(LIST *l) {
	l->pHead = l->pTail = NULL;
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
    if (l->pHead == NULL) {
        l->pHead = l->pTail = p;
    } else {
        p->Next = l->pHead;
        l->pHead = p;
    }
}  
// Thêm node vào cuối danh sách
void ThemCuoi(LIST *l, int x) {
    NODE* p = TaoNode(x);
    if (l->pHead == NULL) {
        l->pHead = l->pTail = p;
    } else {
        l->pTail->Next = p;
        l->pTail = p;
    }
}
// In danh sách
void InDS(LIST l) {
    NODE* p = l.pHead;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->Next;
    }
    printf("\n");
}
// Tổng số node trong danh sách
int DemSoNode(LIST l) {
    int count = 0;
    NODE* p = l.pHead;
    while (p != NULL) {
        count++;
        p = p->Next;
    }
    return count;
}
// Tìm node có giá trị lớn nhất
int TimMax(LIST l) {
    if (l.pHead == NULL) return -1; // Danh sách rỗng
    int max = l.pHead->data;
    NODE* p = l.pHead->Next;
    while (p != NULL) {
        if (p->data > max) max = p->data;
        p = p->Next;
    }
    return max;
}
// Tìm node có giá trị nhỏ nhất
int TimMin(LIST l) {
    if (l.pHead == NULL) return -1; // Danh sách rỗng
    int min = l.pHead->data;
    NODE* p = l.pHead->Next;
    while (p != NULL) {
        if (p->data < min) min = p->data;
        p = p->Next;
    }
    return min;
}
// Kiểm tra danh sách rỗng
void isEmpty(LIST l) {
    if (l.pHead == NULL && l.pTail == NULL) {
        printf("Danh sach rong.\n");
    } else {
        printf("Danh sach khong rong.\n");
    }
}
// Xoá toàn bộ node trong danh sách
void XoaToanBo(LIST *l) {
    NODE* p = l->pHead;
    while (p != NULL) {
        NODE* temp = p;
        p = p->Next;
        free(temp);
    }
    l->pHead = l->pTail = NULL;
}
// Tìm node có giá trị gần nhất với giá trị cho trước
void TimNodeGanNhat(LIST l, int x) {
    if (l.pHead == NULL) {
        printf("Danh sach rong.\n");
        return;
    }
    NODE* p = l.pHead;
    NODE* closest = p;
    int minDiff = abs(p->data - x); // Hiệu số nhỏ nhất ban đầu
    p = p->Next;
    while (p != NULL) {
        int diff = abs(p->data - x);
        if (diff < minDiff) {
            minDiff = diff;
            closest = p;
        }
        p = p->Next;
    }
    printf("Node gan nhat voi gia tri %d la: %d\n", x, closest->data);
}
// Tìm tất cả node có giá trị bằng x
void TimTatCaNodeCoGiaTriX(LIST l, int x) {
    NODE* p = l.pHead;
    int found = 0;
    while (p != NULL) {
        if (p->data == x) {
            printf("Tim thay node co gia tri %d\n", x);
            found = 1;
        }
        p = p->Next;
    }
    if (!found) {
        printf("Khong tim thay node co gia tri %d\n", x);
    }
}
// Tìm node cuối cùng có giá trị bằng x
void TimNodeCuoiCungCoGiaTriX(LIST l, int x) {
    NODE* p = l.pHead;
    NODE* result = NULL;
    while (p != NULL) {
        if (p->data == x) {
            result = p; // Cập nhật node tìm được
        }
        p = p->Next;
    }
    if (result != NULL) {
        printf("Node cuoi cung co gia tri %d la: %d\n", x, result->data);
    } else {
        printf("Khong tim thay node co gia tri %d\n", x);
    }
}
// menu
int main() {
    LIST l;
    KhoiTao(&l);

    int choice, x;
    do {
        printf("\n--- MENU THU NGHIEM ---\n");
        printf("1. Them vao dau danh sach\n");
        printf("2. Them vao cuoi danh sach\n");
        printf("3. In danh sach\n");
        printf("4. Dem so node trong danh sach\n");
        printf("5. Tim gia tri lon nhat\n");
        printf("6. Tim gia tri nho nhat\n");
        printf("7. Kiem tra danh sach rong\n");
        printf("8. Xoa toan bo danh sach\n");
        printf("9. Tim node tai vi tri k\n");
        printf("10. Tim node gan nhat voi gia tri truoc\n");
        printf("11. Tim tat ca node co gia tri x\n");
        printf("12. Tim node cuoi cung co gia tri x\n");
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
                int count = DemSoNode(l);
                printf("So node trong danh sach la: %d\n", count);
                break;
            }
            case 5: {
                int max = TimMax(l);
                if (max != -1) {
                    printf("Gia tri lon nhat trong danh sach la: %d\n", max);
                } else {
                    printf("Danh sach rong.\n");
                }
                break;
            }
            case 6: {
                int min = TimMin(l);
                if (min != -1) {
                    printf("Gia tri nho nhat trong danh sach la: %d\n", min);
                } else {
                    printf("Danh sach rong.\n");
                }
                break;
            }
            case 7:
                isEmpty(l);
                break;
            case 8:
                XoaToanBo(&l);
                printf("Da xoa toan bo danh sach.\n");
                break;
            case 9:
                printf("Nhap vi tri k: ");
                scanf("%d", &x);
                TimNodeTaiViTriK(l, x);
                break;
            case 10:
                printf("Nhap gia tri x: ");
                scanf("%d", &x);
                TimNodeGanNhat(l, x);
                break;
            case 11:
                printf("Nhap gia tri x: ");
                scanf("%d", &x);
                TimNodeCuoiCungCoGiaTriX(l, x);
                break;
            case 0:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long thu lai.\n");
        }
    } while (choice != 0);
    return 0;
}
