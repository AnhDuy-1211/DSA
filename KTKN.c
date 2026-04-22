#include <stdio.h>
#include <stdlib.h>
#include <time.h>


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
// Kiem tra danh sach rong hay khong
void isEmpty(LIST l) {
    if (l.Head == NULL && l.Tail == NULL) {
        printf("Danh sach rong.\n");
    } else {
        printf("Danh sach khong rong.\n");
    }
}
// Thêm node vào đầu danh sách
void ThemDau(LIST *l, char x) {
	NODE* p = TaoNode(x);
	if (l->Head == NULL) {
		l->Head = l->Tail = p;
	} else {
		p->Next = l->Head;
		l->Head = p;
	}
}
// Thêm node vào cuối danh sách
void ThemCuoi(LIST *l, char x) {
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
// Tổng số node trong danh sách
int DemSoNode(LIST l) {
    int count = 0;
    NODE* p = l.Head;
    while (p != NULL) {
        count++;
        p = p->Next;
    }
    return count;
}
int main() {
    LIST l;
    KhoiTao(&l);
    int choice, x;
    do {
        printf("\n--- MENU ---\n");
        printf("1. Them vao dau danh sach\n");
        printf("2. Them vao cuoi danh sach\n");
        printf("3. In danh sach\n");
        printf("4. Kiem tra danh sach rong\n");
        printf("5. To\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choice);
        switch(choice) {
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
                isEmpty(l);
                break;
            case 0:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long thu lai.\n");

        }
    } while (choice !=0);
    return 0;
}
