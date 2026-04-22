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

// tìm node tại vị trí k trong danh sách
void TimNodeTaiViTriK(LIST l, int k) {
    if (k < 0) return; // Vị trí không hợp lệ
    NODE* p = l.pHead;
    int index = 0; // Vị trí hiện tại
    while (p != NULL) {
        if (index == k) {
            printf("Node tai vi tri %d co gia tri: %d\n", k, p->data);
            return;
        }
        index++;
        p = p->Next;
    }
    printf("Khong tim thay node tai vi tri %d\n", k);
}
// Tách danh sách thành 2 danh sách 
void TachDanhSach(LIST l, LIST *l1, LIST *l2) {
    KhoiTao(l1);
    KhoiTao(l2);
    NODE* p = l.pHead;
    while (p != NULL) {
        if (p->data % 2 == 0) {
            ThemCuoi(l1, p->data);
        } else {
            ThemCuoi(l2, p->data);
        }
        p = p->Next;
    }
}
// Sắp xếp danh sách tăng dần
void SapXep(LIST l) {
 if(l.pHead == NULL || l.pHead == l.pTail) return;
    NODE* p = l.pHead;
    while(p != NULL) {
        NODE* q = p->Next;
        while(q != NULL) {
        if(p->data > q->data) {
            // Hoán đổi giá trị
            int temp = p->data;
            p->data = q->data;
            q->data = temp;
        }
         q = q->Next;
    }
    p = p->Next;
    }
}

// menu
int main() {
    LIST l, l1, l2;
    KhoiTao(&l);

    int choice, x;
    do {
        printf("\n--- MENU THU NGHIEM ---\n");
        printf("1. Them vao dau danh sach\n");
        printf("2. Them vao cuoi danh sach\n");
        printf("3. In danh sach\n");
        printf("4. Vi tri cua phan tu trong danh sach\n");
        printf("5. Tach danh sach\n");
        printf("6. Sap xep danh sach tang dan\n");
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
            case 4:
                printf("Nhap vi tri k:");
                scanf("%d", &x);
                TimNodeTaiViTriK(l,x);
                break;
            case 5:
            LIST l1, l2;
                TachDanhSach(l, &l1, &l2);
                printf("Danh sach cac so chan:\n");
                InDS(l1);
                printf("Danh sach cac so le:\n");
                InDS(l2);
                break;
            case 6:
                SapXep(l);
                printf("Danh sach sau khi sap xep:\n", l);
                InDS(l);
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
