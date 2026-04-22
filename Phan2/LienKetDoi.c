#include <stdio.h>
#include <stdlib.h>
// Cấu trúc node đôi
typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;
// Cấu trúc danh sách liên kết đôi
typedef struct {
    Node* head;
    Node* tail;
} LienKetDoi;
// Khởi tạo danh sách liên kết đôi  
void KhoiTao(LienKetDoi* l) {
    l->head = NULL;
    l->tail = NULL;
}
// Tạo node mới
Node* TaoNode(int x) {
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = x;
    p->next = NULL;
    p->prev = NULL;
    return p;
}
// Thêm node vào đầu danh sách
void ThemDau(LienKetDoi* l, int x) {
    Node* p = TaoNode(x);
    if (l->head == NULL) {
        l->head = l->tail = p;
    } else {
        p->next = l->head;
        l->head->prev = p;
        l->head = p;
    }
}
// Thêm node vào cuối danh sách
void ThemCuoi(LienKetDoi* l, int x) {
    Node* p = TaoNode(x);
    if (l->head == NULL) {
        l->head = l->tail = p;
    } else {
        l->tail->next = p;
        p->prev = l->tail;
        l->tail = p;
    }   
}
// In danh sách
void InDS(LienKetDoi l) {
    Node* p = l.head;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}   
// Duyệt danh sách theo chiều thuận
void DuyetThuan(LienKetDoi l) {
    Node* p = l.head;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}
// Duyệt danh sách theo chiều nghịch
void DuyetNghich(LienKetDoi l) {
    Node* p = l.tail;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->prev;
    }
    printf("\n");
}
// Tìm nhị phân
Node* TimNhiPhan(LienKetDoi l, int x) {
    Node* left = l.head;
    Node* right = l.tail;
    while (left != NULL && right != NULL && left != right && right->next != left) {
        Node* mid = left;
        Node* temp = left;
        while (temp != right && temp->next != right) {
            temp = temp->next;
            if (temp != right) {
                mid = mid->next;
                temp = temp->next;
            }
        }
        if (mid->data == x) {
            return mid;
        } else if (mid->data < x) {
            left = mid->next;
        } else {
            right = mid->prev;
        }
    }
    return NULL; // Không tìm thấy
}
