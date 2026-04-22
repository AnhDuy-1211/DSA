// Bước 1: Khai báo cấu trúc AVL Tree
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct AVLNode {
    int data;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
};
// Lấy chiều cao của node
int getHeight(struct AVLNode* N) {
    if (N == NULL) return 0;
    return N->height;
}

// Tính hệ số cân bằng
// Tham số: node - node cần tính balance 
// Trả về: Balance = height(right) - height(left)
int getBalance(struct AVLNode* node) {
    if (node == NULL) return 0; // node null có balance = 0
    // Balance = Chiều cao cây con phải - Chiều cao cây con trái
    return getHeight(node->right) - getHeight(node->left);
}
 
// Tạo AVL mới
// Tham số: data - giá trị cần lưu
// Trả về: Con trỏ đến node mới
struct AVLNode* createNode(int data) {
    struct AVLNode* node = (struct AVLNode*)malloc(sizeof(struct AVLNode));
    node->data = data; // Lưu giá trị
    node->left = NULL; // Con trỏ trái
    node->right = NULL; // Con trỏ phải
    node->height = 1; // Node mới là lá, chiều cao = 1
    return node;
}

// Hàm lấy giá trị lớn nhất trong hai số
int max(int a, int b) {
    return (a > b) ? a : b;
}
// Bước 2: Cài đặt các hàm xoay
// Xoay trái
// Tham số: x - node cần xoay
// Trả về: Node mới làm gốc sau khi xoay

struct AVLNode* rotateLeft(struct AVLNode* x) {
    // Bước 1: Lưu con phải của x và con trái của y
    struct AVLNode* y = x->right; // y là con phải của x
    struct AVLNode* T2 = y->left; // T2 là con trái của y

    // Thực hiện xoay - Đổi vị trí x và y
    y->left = x; // y trở thành cha của x
    x->right = T2; // x nhận T2 làm con phải

    // Cập nhật chiều cao
    // Chiều cao = max(chiều cao 2 con) + 1  
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}

// Xoay phải
// Tham số: y - node cần xoay
// Trả về: Node mới làm gốc sau khi xoay
struct AVLNode* rotateRight(struct AVLNode* y) {
    // Bước 1: Lưu con trái của y và con phải của x
    struct AVLNode* x = y->left; // x là con trái của y
    struct AVLNode* T2 = x->right; // T2 là con phải của x

    // Thực hiện xoay - Đổi vị trí y và x
    x->right = y; // x trở thành cha của y
    y->left = T2; // y nhận T2 làm con trái

    // Cập nhật chiều cao
    // Chiều cao = max(chiều cao 2 con) + 1  
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));

    // Trả về node mới
    return x;
}

// Bước 3: Cài đặt hàm chèn với cân bằng
// Chèn node có giá trị key vào cây AVL
// Tham số: node - gốc cây hiện tại, data - giá trị cần chèn
// Trả về: Gốc cây sau khi chèn và cân bằng
struct AVLNode* insert(struct AVLNode* node, int data) {
    // Bước 1: Thực hiện chèn như trong BST
    if (node == NULL) return createNode(data); // Tạo node mới nếu cây rỗng

    if (data < node->data) {
        node->left = insert(node->left, data); // Chèn vào cây con trái
    } else if (data > node->data) {
        node->right = insert(node->right, data); // Chèn vào cây con phải
    } else {
        // Giá trị đã tồn tại trong cây, không chèn trùng
        return node;
    }

    // Bước 2: Cập nhật chiều cao của node tổ tiên
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // Bước 3: Lấy hệ số cân bằng để kiểm tra xem node có bị mất cân bằng không
    int balance = getBalance(node);

    // Nếu node bị mất cân bằng, có 4 trường hợp

    // Trường hợp Left Left
    if (balance < -1 && data < node->left->data) {
        printf("\nCan bang truong hop Left Left tai node %d\n", node->data);
        return rotateRight(node);
    }

    // Trường hợp Right Right
    if (balance > 1 && data > node->right->data) {
        printf("\nCan bang truong hop Right Right tai node %d\n", node->data);
        return rotateLeft(node);
    }

    // Trường hợp Left Right
    if (balance < -1 && data > node->left->data) {
        printf("\nCan bang truong hop Left Right tai node %d\n", node->data);
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Trường hợp Right Left
    if (balance > 1 && data < node->right->data) {
        printf("\nCan bang truong hop Right Left tai node %d\n", node->data);
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    // Trả về gốc cây (không thay đổi nếu không mất cân bằng)
    return node;
}

// Duyệt LNR (LNR - Inorder)
void inOrder(struct AVLNode* root) {
    if (root != NULL) {
        inOrder(root->left); // Duyệt cây con trái
        printf("%d ", root->data); // Xử lý node gốc
        inOrder(root->right); // Duyệt cây con phải
    }
}

// Duyệt NLR (NLR - preorder)
void preOrder(struct AVLNode* root) {
    if (root != NULL) {
        printf("%d ", root->data); // Xử lý node gốc
        preOrder(root->left); // Duyệt cây con trái
        preOrder(root->right); // Duyệt cây con phải
    }
}
// in cây theo dạng cây
void printTree(struct AVLNode* root, char* prefix, int isLeft) {
    if (root != NULL) {
        printf("%s", prefix);
        printf(isLeft ? "|-- " : "`-- ");
        printf("%d\n", root->data);

        // Chuẩn bị tiền tố cho các node con
        char newPrefix[100];
        strcpy(newPrefix, prefix);
        strcat(newPrefix, isLeft ? "|   " : "    ");

        // In cây con bên trái và bên phải
        printTree(root->left, newPrefix, 1);
        printTree(root->right, newPrefix, 0);
    }
}
// Tìm kiếm trong cây AVL
struct AVLNode* search(struct AVLNode* root, int data) {
    // Cây rỗng hoặc tìm thấy key
    if (root == NULL || root->data == data) {
        return root; // Trả về node tìm thấy hoặc NULL nếu không tìm thấy
    }
    // So sánh và tìm kiếm
    if (data < root->data) {
        return search(root->left, data); // Tìm bên trái
    }
    return search(root->right, data); // Tìm bên phải
}

// Main chinh
int main() {
    struct AVLNode* root = NULL;
    printf("=== Demo cay AVL ===\n");
// Chèn các giá trị vào cây AVL
    int arr[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Chen cac gia tri: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
        root = insert(root, arr[i]);
    }
    printf("\nCay AVL sau khi chen:\n");
    printTree(root, "", 0);
// Duyệt cây
    printf("\nDuyet LNR (Inorder): ");
    inOrder(root);
    printf("\nDuyet NLR (Preorder): ");
    preOrder(root);
    printf("\n");
// Tìm kiếm trong cây AVL
    int searchValue = 25;
    if(search(root, searchValue) != NULL) {
        printf("Tim thay %d trong cay AVL.\n", searchValue);
    } else {
        printf("Khong tim thay %d trong cay AVL.\n", searchValue);
    }
// Chèn thêm phần tử để quan sát quá trình cân bằng
    printf("\nChen them gia tri 5 de quan sat qua trinh can bang:\n");
    root = insert(root, 5);
    printf("Cay AVL sau khi chen 5:\n");
    printTree(root, "", 0);
    return 0;
}