#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
struct TNode {
    int data;
    struct TNode* pLeft;
    struct TNode* pRight;
};
// Khởi tạo cây rỗng
void KhoiTaoCay(struct TNode** root) {
    *root = NULL; // Cây rỗng có gốc = NULL
}

// Kiểm tra cây có rỗng không
bool IsEmpty(struct TNode* root) {
    return root == NULL; // Cây rỗng nếu gốc = NULL
}
// Tạo node mới với giá trị cho trước
struct TNode* TaoNode(int x) {
    struct TNode* p = (struct TNode*)malloc(sizeof(struct TNode));
    if (p == NULL) return NULL; // Kiểm tra cấp phát bộ nhớ
        p->data = x; // data: Lưu giá trị thực tế
        p->pLeft = NULL; // pLeft: Con trỏ đến node con bên trái
        p->pRight = NULL; // pRight: Con trỏ đến node con bên phải
    return p;
}
// Chèn node có giá trị x vào cây nhị phân tìm kiếm
// Tham số: root - gốc cây hiện tại, x - giá trị cần chèn
// Trả về: gốc cây sau khi chèn (có thể thay đổi nếu cây rỗng)
struct TNode* ChenNode(struct TNode* root, int x) {
    // Trường hợp cơ sở: Đến vị trí rỗng -> tạo node mới
    if (root == NULL) {
        return TaoNode(x); // Tạo node mới và trả về
    }
    // So sánh x với giá trị gốc để quyết định chèn vào cây con bên trái hay bên phải
    if (x < root->data) { // x nhỏ hơn -> chèn vào cây con trái
        root->pLeft = ChenNode(root->pLeft, x);
    }
    // Nếu x lớn hơn giá trị gốc, chèn vào cây con bên phải
    else if (x > root->data) { // x lớn hơn -> chèn vào cây con phải
        root->pRight = ChenNode(root->pRight, x);
    }
    // Trả về gốc cây (không thay đổi nếu không rỗng)
    return root;
}
// Tìm kiếm gần đúng
struct TNode* TimKiemGanDung(struct TNode* root, int x) {
    struct TNode* closest = NULL; // Node gần đúng nhất
    while (root != NULL) {
        if (root->data == x) {
            return root; // Tìm thấy giá trị chính xác
        }
        // Cập nhật node gần đúng nếu cần
        if (closest == NULL || abs(root->data - x) < abs(closest->data - x)) {
            closest = root;
        }
        // Di chuyển trong cây
        if (x < root->data) {
            root = root->pLeft; // Tìm bên trái
        } else {
            root = root->pRight; // Tìm bên phải
        }
    }
    return closest; // Trả về node gần đúng nhất
}
// Tìm node lớn nhất
struct TNode* TimNodeLonNhat(struct TNode* root) {
    if (root == NULL) return NULL; // Cây rỗng
    while (root->pRight != NULL) {
        root = root->pRight; // Đi đến node lá phải nhất
    }
    return root;
}

// Tìm node nhỏ nhất
struct TNode* TimNodeNhoNhat(struct TNode* root) {
    if (root == NULL) return NULL; // Cây rỗng
    while (root->pLeft != NULL) {
        root = root->pLeft; // Đi đến node lá trái nhất
    }
    return root;
}
// Kiểm tra cây đầy đủ (full binary tree)
// Cây đầy đủ = tất cả tầng đều đầy ngoại trừ tầng cuối cùng
struct TNode* isComplete(struct TNode* root, int index, int number_nodes) {
    // Cây rỗng là cây đầy đủ
    if (root == NULL) return true;

    // Nếu chỉ số của node hiện tại >= số lượng node, không phải cây đầy đủ
    if (index >= number_nodes) return false;

    // Kiểm tra đệ quy cho cả hai con
    return isComplete(root->pLeft, 2 * index + 1, number_nodes) &&
           isComplete(root->pRight, 2 * index + 2, number_nodes);
}
//Chuyển đổi BST thành cây cân bằng
// 1. Duyệt LNR để lấy các phần tử theo thứ tự tăng dần
// 2. Xây dựng lại cây từ giữa dãy
// Hàm lưu trữ các giá trị theo thứ tự tăng dần vào mảng
void StoreInOrder(struct TNode* root, int* arr, int* index) {
    if (root != NULL) {
        StoreInOrder(root->pLeft, arr, index);
        arr[(*index)++] = root->data;
        StoreInOrder(root->pRight, arr, index);
    }
}

// Hàm xây dựng lại cây cân bằng từ mảng đã sắp xếp
struct TNode* BuildBalancedTree(int* arr, int start, int end) {
    if (start > end) return NULL;

    int mid = (start + end) / 2;
    struct TNode* node = TaoNode(arr[mid]);

    node->pLeft = BuildBalancedTree(arr, start, mid - 1);
    node->pRight = BuildBalancedTree(arr, mid + 1, end);

    return node;
}

// Hàm chuyển đổi BST thành cây cân bằng
struct TNode* BalanceBST (struct TNode* root) {
    if (root == NULL) return NULL;

    // Đếm số lượng node trong cây
    int n = CountNode(root);
    int* arr = (int*)malloc(n * sizeof(int));
    int index = 0;

    // Lưu các giá trị theo thứ tự tăng dần vào mảng
    StoreInOrder(root, arr, &index);

    struct TNode* balancedRoot = BuildBalancedTree(arr, 0, n - 1);
    free(arr); // Giải phóng bộ nhớ tạm
    return balancedRoot;
}