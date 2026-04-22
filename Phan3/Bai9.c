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
// Duyệt NLR (NLR - Preorder)
void DuyetNLR(struct TNode* root) {
    if (root != NULL) {
        printf("%d ", root->data); // Xử lý node gốc
        DuyetNLR(root->pLeft); // Duyệt cây con trái
        DuyetNLR(root->pRight); // Duyệt cây con phải
    }
}
// Duyệt LNR (LNR - Inorder)
void DuyetLNR(struct TNode* root) {
    if (root != NULL) {
        DuyetLNR(root->pLeft); // Duyệt cây con trái
        printf("%d ", root->data); // Xử lý node gốc
        DuyetLNR(root->pRight); // Duyệt cây con phải
    }
}
// Duyệt LRN (LRN - Postorder)
void DuyetLRN(struct TNode* root) {
    if (root != NULL) {
        DuyetLRN(root->pLeft); // Duyệt cây con trái
        DuyetLRN(root->pRight); // Duyệt cây con phải
        printf("%d ", root->data); // Xử lý node gốc
    }
}
// Duyệt Level Order (Duyệt theo tầng)
// Thứ tự: Từ trên xuống dưới, từ trái sang phải
// Ứng dụng: In cây theo dạng thực tế, tìm kiếm theo độ rộng
void LevelOrder(struct TNode* root) {
    if (root == NULL) return; // Cây rỗng, không làm gì cả

    // Sử dụng mảng như một hàng đợi đơn giản
    struct TNode* queue[100]; // Giả sử cây không sâu quá 100 tầng
    int front = 0; // Chỉ số phần tử đầu hàng đợi
    int rear = 0; // Chỉ số phần tử cuối hàng đợi

    // Thêm gốc cây vào hàng đợi
    queue[rear++] = root;

    while (front < rear) { // Khi hàng đợi không rỗng
        struct TNode* current = queue[front++]; // Lấy phần tử đầu hàng đợi

        printf("%d ", current->data); // Xử lý node hiện tại

        // Thêm con trái vào hàng đợi nếu có
        if (current->pLeft != NULL) {
            queue[rear++] = current->pLeft;
        }
        // Thêm con phải vào hàng đợi nếu có
        if (current->pRight != NULL) {
            queue[rear++] = current->pRight;
        }
    }
}
// Tìm kiếm đệ quy 
struct TNode* TimKiem(struct TNode* root, int x) {
    // Cây rỗng hoặc tìm thấy x
    if (root == NULL || root->data == x) {
        return root; // Trả về node tìm thấy hoặc NULL nếu không tìm thấy
    }
    // So sánh và tìm kiếm
    if (x < root->data) {
        return TimKiem(root->pLeft, x); // Tìm bên trái
    }
    return TimKiem(root->pRight, x); // Tìm bên phải
}
// Tìm kiếm không đệ quy
struct TNode* TimKiemKhongDeQuy(struct TNode* root, int x) {
    while (root != NULL && root->data != x) // 
    {
        if (x < root->data) {
            root = root->pLeft; // Tìm bên trái
        } else {
            root = root->pRight; // Tìm bên phải
        }
    }
    return root; // Trả về node tìm thấy hoặc NULL nếu không tìm thấy
}
// Hàm hỗ trợ: Tìm node nhỏ nhất
// Tìm node có giá trị nhỏ nhất trong cây con phải
// Tham số: node - gốc cây con phải
// Trả về: Node có giá trị nhỏ nhất (node lá trái nhất)
struct TNode* TimNodeNhoNhat(struct TNode* node) {
    if (node == NULL) return NULL; // Cây rỗng
    while (node->pLeft != NULL) {
        node = node->pLeft; // Đi đến node lá trái nhất
    }
    return node;
}
// Hàm xoá chính - Xử lý 3 trường hợp
// Xoá node có giá trị x khỏi cây
// Tham số: root - gốc cây hiện tại, x - giá trị cần xoá
// Trả về: gốc cây sau khi xoá
struct TNode* Delete(struct TNode* root, int x) {
    // Trường hợp cơ sở: Cây rỗng
    if (root == NULL) return root;

    // Tìm vị trí cần xoá
    if (x < root->data) {
        root->pLeft = Delete(root->pLeft, x); // Xoá bên trái
    } else if (x > root->data) {
        root->pRight = Delete(root->pRight, x); // Xoá bên phải
    } else {
        // Node cần xoá đã được tìm thấy

        // Trường hợp 1: Node không có con (node lá)
        if (root->pLeft == NULL && root->pRight == NULL) {
            free(root); // Giải phóng bộ nhớ
            return NULL; // Trả về NULL để xoá node khỏi cây
        }
        // Trường hợp 2: Node có một con
        else if (root->pLeft == NULL) { // Chỉ có con phải
            struct TNode* temp = root->pRight; // Lưu con phải
            free(root); // Giải phóng bộ nhớ node hiện tại
            return temp; // Trả về con phải để nối với cha
        } else if (root->pRight == NULL) { // Chỉ có con trái
            struct TNode* temp = root->pLeft; // Lưu con trái
            free(root); // Giải phóng bộ nhớ node hiện tại
            return temp; // Trả về con trái để nối với cha
        }
        // Trường hợp 3: Node có hai con
        else {
            // Tìm node nhỏ nhất trong cây con phải (node thay thế)
            struct TNode* temp = TimNodeNhoNhat(root->pRight);
            root->data = temp->data; // Sao chép giá trị từ node thay thế

            // Xoá node thay thế khỏi cây con phải
            root->pRight = Delete(root->pRight, temp->data);
        }
    }
    return root; // Trả về gốc cây sau khi xoá
}
// Hàm thống kê cây
// Đếm số lượng node trong cây
// Tham số: root - gốc cây hiện tại
// Trả về: Số lượng node trong cây
int CountNode(struct TNode* root) {
    if (root == NULL) return 0; // Cây rỗng
    // Đếm = node hiện tại + số node bên trái + số node bên phải
    return 1 + CountNode(root->pLeft) + CountNode(root->pRight);
}
// Tính chiều cao của cây
// Tham số: root - gốc cây hiện tại
// Trả về: Chiều cao của cây (node lá có chiều cao = 0)
int Height(struct TNode* root) {
    if (root == NULL) return -1; // Cây rỗng có chiều cao = -1

    int leftHeight = Height(root->pLeft);
    int rightHeight = Height(root->pRight);
    // Chiều cao = 1 + max(chiều cao bên trái, chiều cao bên phải)
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}
// Hàm kiểm tra tính chất BST
// Kiểm tra xem cây có phải là cây nhị phân tìm kiếm không
// Tham số: root - gốc cây hiện tại, min/max - giới hạn giá trị
// Trả về: true nếu là BST, false nếu không
bool IsBSTUtil(struct TNode* root, int min, int max) {
    if (root == NULL) return true; // Cây rỗng là BST

    // Kiểm tra giá trị node hiện tại có nằm trong khoảng [min, max] không
    if (root->data < min || root->data > max) {
        return false;
    }
    // Kiểm tra đệ quy: cây con trái < node < cây con phải
    return IsBSTUtil(root->pLeft, min, root->data - 1) &&
           IsBSTUtil(root->pRight, root->data + 1, max);
}
// Hàm hiển thị cây đẹp
// In cây theo dạng thực tế (tree-like)
// Tham số: root - gốc cây, prefix - tiền tố, isLeft - có phải con trái không
void PrintTree(struct TNode* root, char* prefix, bool isLeft) {
    if (root != NULL) {
        printf("%s", prefix);
        printf(isLeft ? "|--" : "---");
        printf("%d\n", root->data);

        // Chuẩn bị tiền tố cho các node con
        char newPrefix[100];
        strcpy(newPrefix, prefix);
        strcat(newPrefix, isLeft ? "|    " : "    ");

        // In cây con bên trái và bên phải
        PrintTree(root->pLeft, newPrefix, true);
        PrintTree(root->pRight, newPrefix, false);
    }
}

// Hàm main hoàn chỉnh với menu
int main() {
    struct TNode* root;
    KhoiTaoCay(&root); // Khởi tạo cây rỗng

    int choice, value;
    do {
        printf("\nMenu:\n");
        printf("1. Chen node\n");
        printf("2. Xoa node\n");
        printf("3. Tim kiem node\n");
        printf("4. Duyet NLR\n");
        printf("5. Duyet LNR\n");
        printf("6. Duyet LRN\n");
        printf("7. Duyet Level Order\n");
        printf("8. Hien thi cay\n");
        printf("9. Thong ke cay\n");
        printf("10. Kiem tra BST\n");
        printf("11. Demo tu dong\n");
        printf("0. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Nhap gia tri can chen: ");
                scanf("%d", &value);
                root = ChenNode(root, value);
                break;
            case 2:
                printf("Nhap gia tri can xoa: ");
                scanf("%d", &value);
                root = Delete(root, value);
                break;
            case 3:
                printf("Nhap gia tri can tim kiem: ");
                scanf("%d", &value);
                struct TNode* found = TimKiem(root, value);
                if (found) {
                    printf("Tim thay node: %d\n", found->data);
                } else {
                    printf("Khong tim thay node voi gia tri %d\n", value);
                }
                break;
            case 4:
                printf("Duyet NLR: ");
                DuyetNLR(root);
                printf("\n");
                break;
            case 5:
                printf("Duyet LNR: ");
                DuyetLNR(root);
                printf("\n");
                break;
            case 6:
                printf("Duyet LRN: ");
                DuyetLRN(root);
                printf("\n");
                break;
            case 7:
                printf("Duyet Level Order: ");
                LevelOrder(root);
                printf("\n");
                break;
            case 8:
                printf("Cay hien thi:\n");
                PrintTree(root, "", false);
                break;
            case 9:
                int count = CountNode(root);
                int height = Height(root);
                printf(" Thống kê cây: \n");
                printf(" - So luong node: %d\n", count);
                printf(" - Chieu cao: %d\n", height);
                printf(" - Trạng thái: %s\n", IsEmpty(root) ? "Rong" : "Co du lieu");
                break;
            case 10:
                if (IsBSTUtil(root, INT_MIN, INT_MAX)) {
                    printf("Cay la cay nhi phan tim kiem (BST)\n");
                } else {
                    printf("Cay khong phai la cay nhi phan tim kiem (BST)\n");
                }
                break;
            case 11:
                // Demo tự động với dữ liệu mẫu
                printf("Demo tu dong - Chen day so: 8, 3, 10, 1, 6, 14, 4, 7, 13\n");
                {
                    int demo[] = {8, 3, 10, 1, 6, 14, 4, 7, 13};
                    int n = sizeof(demo) / sizeof(demo[0]);
                    root = NULL; // Khởi tạo lại cây rỗng   
                    for (int i = 0; i < n; i++)
                        root = ChenNode(root, demo[i]);
                    printf("Demo cay voi du lieu mau:\n");
                    PrintTree(root, "", false);
                    printf("Duyet LNR (Inorder): ");
                    DuyetLNR(root);
                    printf("\n");
                }
                break;
            }
    } while (choice != 0);

    printf("Cam on ban da su dung chuong trinh!\n");
    return 0;
}