#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
// Cấu trúc node BST
struct BSTNode {
    int data; // Giá trị của node
    struct BSTNode* left; // Con trỏ trái
    struct BSTNode* right; // Con trỏ phải
};

// Cấu trúc node AVL
struct AVLNode {
    int data; // Giá trị của node
    struct AVLNode* left; // Con trỏ trái
    struct AVLNode* right; // Con trỏ phải
    int height; // Chiều cao của node
};

// Tạo node BST 
struct BSTNode* createBSTNode(int data) {
    struct BSTNode* node = (struct BSTNode*)malloc(sizeof(struct BSTNode));
    node->data = data; // Lưu giá trị
    node->left = NULL; // Con trỏ trái
    node->right = NULL; // Con trỏ phải
    return node;
}

// Chèn node vào cây BST
struct BSTNode* insertBST(struct BSTNode* root, int data) {
    // Nếu cây rỗng, tạo node mới
    if (root == NULL) return createBSTNode(data);

    // Chèn vào cây con trái hoặc phải
    if (data < root->data) {
        root->left = insertBST(root->left, data);
    } else if (data > root->data) {
        root->right = insertBST(root->right, data);
    }
    // Trả về gốc cây
    return root;
}

// Tìm kiếm trong BST với đếm số phép so sánh
struct BSTNode* searchBST(struct BSTNode* root, int data, int* comparisons) {
    // Nếu cây rỗng hoặc tìm thấy node
    if (root == NULL) return NULL;

    (*comparisons)++; // Tăng đếm so sánh

    if (data == root->data) return root; // Tìm thấy
    if (data < root->data) return searchBST(root->left, data, comparisons);
    return searchBST(root->right, data, comparisons);
}

// Tạo cây BST từ dãy số
struct BSTNode* createBSTFromArray(int* arr, int n) {
    struct BSTNode* root = NULL;
    for (int i = 0; i < n; i++) {
        root = insertBST(root, arr[i]);
    }
    return root;
}

// In cây BST theo dạng cây
void printBST(struct BSTNode* root, char* prefix, int isLeft) {
    if (root != NULL) {
        printf("%s", prefix);
        printf(isLeft ? "|-- " : "`-- ");
        printf("%d\n", root->data);

        // Chuẩn bị tiền tố cho các node con
        char newPrefix[100];
        strcpy(newPrefix, prefix);
        strcat(newPrefix, isLeft ? "|   " : "    ");

        // In cây con bên trái và bên phải
        printBST(root->left, newPrefix, 1);
        printBST(root->right, newPrefix, 0);
    }
}
// Chèn node vào cây AVL
int max(int a, int b) {
    return (a > b) ? a : b;
}
// Lấy chiều cao của node
int height(struct AVLNode* node) {
    return (node == NULL) ? 0 : node->height;
}
// Tạo node AVL
struct AVLNode* createAVLNode(int data) {
    struct AVLNode* node = (struct AVLNode*)malloc(sizeof(struct AVLNode));
    node->data = data; // Lưu giá trị
    node->left = NULL; // Con trỏ trái
    node->right = NULL; // Con trỏ phải
    node->height = 1; // Chiều cao ban đầu
    return node;
}
// Xoay phải
struct AVLNode* rightRotate(struct AVLNode* y) {
    struct AVLNode* x = y->left;
    struct AVLNode* T2 = x->right;

    // Thực hiện xoay
    x->right = y;
    y->left = T2;

    // Cập nhật chiều cao
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    // Trả về gốc mới
    return x;
}
// Xoay trái
struct AVLNode* leftRotate(struct AVLNode* x) {
    struct AVLNode* y = x->right;
    struct AVLNode* T2 = y->left;

    // Thực hiện xoay
    y->left = x;
    x->right = T2;

    // Cập nhật chiều cao
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    // Trả về gốc mới
    return y;
}
// Lấy hệ số cân bằng của node
int getBalance(struct AVLNode* node) {
    if (node == NULL) return 0;
    return height(node->left) - height(node->right);
}
// Chèn node vào cây AVL và cân bằng
struct AVLNode* insertAVL(struct AVLNode* node, int data) {
    // 1. Thực hiện chèn như trong BST
    if (node == NULL) return createAVLNode(data);
    if (data < node->data) {
        node->left = insertAVL(node->left, data);
    } else if (data > node->data) {
        node->right = insertAVL(node->right, data);
    } else {
        // Giá trị trùng lặp không được chèn
        return node;
    }

    // 2. Cập nhật chiều cao của node tổ tiên
    node->height = 1 + max(height(node->left), height(node->right));

    // 3. Lấy hệ số cân bằng để kiểm tra xem node có bị mất cân bằng không
    int balance = getBalance(node);

    // Nếu node bị mất cân bằng, có 4 trường hợp

    // Trường hợp Left Left
    if (balance > 1 && data < node->left->data) {
        return rightRotate(node);
    }

    // Trường hợp Right Right
    if (balance < -1 && data > node->right->data) {
        return leftRotate(node);
    }

    // Trường hợp Left Right
    if (balance > 1 && data > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Trường hợp Right Left
    if (balance < -1 && data < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // Trả về gốc cây (không thay đổi nếu không mất cân bằng)
    return node;
}
// In cây AVL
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
// Tìm kiếm trong AVL với đếm số phép so sánh
struct AVLNode* searchAVL(struct AVLNode* root, int data, int* comparisons) {
    // Nếu cây rỗng hoặc tìm thấy node
    if (root == NULL) return NULL;

    (*comparisons)++; // Tăng đếm so sánh

    if (data == root->data) return root; // Tìm thấy
    if (data < root->data) return searchAVL(root->left, data, comparisons);
    return searchAVL(root->right, data, comparisons);
}
// Tạo cây AVL từ dãy số
struct AVLNode* createAVLFromArray(struct AVLNode* root, int data) {
    return insertAVL(root, data);
}

// Hàm main() so sánh hiệu năng
int main() {
    struct AVLNode* avlRoot = NULL;
    struct BSTNode* bstRoot = NULL;
    int sortedArray[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(sortedArray) / sizeof(sortedArray[0]);
    int searchValue = 25;
    int bstComparisons = 0;
    int avlComparisons = 0;

    // Tạo cây BST từ mảng
    printf("Tạo cây BST:\n");
    bstRoot = createBSTFromArray(sortedArray, n);

    // In cấu trúc cây BST
    printf("Cấu trúc cây BST:\n");
    printBST(bstRoot, "", 0);

    // Tạo cây AVL từ mảng
    printf("Tạo cây AVL:\n");
    for (int i = 0; i < n; i++) {
        avlRoot = createAVLFromArray(avlRoot, sortedArray[i]);
    }

    // In cấu trúc cây AVL
    printf("\nCay AVL:\n");
    printTree(avlRoot, "", 0);

    // Tìm kiếm trong cây BST
    struct BSTNode* bstResult = searchBST(bstRoot, searchValue, &bstComparisons);
    printf("\nKết quả tìm kiếm trong BST (giá trị %d):\n", searchValue);
    printf("Số lần so sánh: %d\n", bstComparisons);
    printf("Kết quả: %s\n", bstResult ? "Tìm thấy" : "Không tìm thấy");

    // Tìm kiếm trong cây AVL
    struct AVLNode* avlResult = searchAVL(avlRoot, searchValue, &avlComparisons);
    printf("\nKết quả tìm kiếm trong AVL (giá trị %d):\n", searchValue);
    printf("Số lần so sánh: %d\n", avlComparisons);
    printf("Kết quả: %s\n", avlResult ? "Tìm thấy" : "Không tìm thấy");

    // So sánh kết quả
    printf("\n=== SO SANH HIEU NANG GIUA BST VA AVL ===\n");
    printf(" BST: %d", bstComparisons);
    printf(" AVL: %d", avlComparisons);
    printf(" Ti le: %.2f\n lan", (double)bstComparisons / avlComparisons);

    // Phân tích
    printf("\n=== PHAN TICH ===\n");
    printf("Cay BST bi suy bien thanh danh sach lien ket khi chen day tang dan\n");
    printf("Do phuc tap tim kiem: O(n) thay vi O(log n)\n"); 
    printf("Cay AVL luon duy tri do cao O(log n) nho co che tu can bang\n");
    printf("Do phuc tap tim kiem: O(log n) trong moi truong hop\n");
    return 0;

}