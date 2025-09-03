#include <stdio.h>
#include <stdbool.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Transaction {
    char transferId[10];
    char receiveId[10];
    double amount;
    char type[10];
    char massage[50];
    struct Date transactionDate;
};

struct AccountInfor {
    char userId[20];
    float balance;
    bool status;
    char userName[20];
    char userPassword[20];
    struct Transaction transactionHistory[100];
};

struct User {
    char userId[20];
    char userName[20];
    struct Date dateOfBirth;
    bool gender;
    char phone[10];
    char email[20];
};

void menuAdmin();
void addUser(struct User user[], struct AccountInfor userInfor[], int *size);
void showAllUsers(struct User user[], struct AccountInfor userInfor[], int size);
void searchUserByName(struct User user[], int size);
void searchUserById(struct User user[], int size);
void sortAscendingUserByName(struct User user[], int size);
void sortDescendingUserByName(struct User user[], int size);
void LockOrUnlock(struct User user[], struct AccountInfor userInfor[], int size);

int main() {
    struct User user[100];
    struct Transaction transactionHistory[100];
    struct AccountInfor userInfor[100];
    int size = 0;
    int choose;
    do {
        menuAdmin();
        scanf("%d", &choose);
        getchar();
        switch (choose) {
            case 1:
                addUser(user, userInfor, &size);
                break;
            case 2:
                showAllUsers(user, userInfor, size);
                break;
            case 3:
                searchUserById(user, size);
                break;
            case 4:
                LockOrUnlock(user, userInfor, size);
                break;
            case 5:
                char opt;
                do {
                    printf("===== [5]. Sap xep nguoi dung =====\n");
                    printf("||  a. Sap xep tang dan \t ||\n");
                    printf("||  b. Sap xep giam dan \t ||\n");
                    printf("===================================\n");
                    printf("Nhap lua chon:");
                    scanf(" %c", &opt);
                    getchar();
                    switch (opt) {
                        case 'a':
                            sortAscendingUserByName(user, size);
                            break;
                        case 'b':
                            sortDescendingUserByName(user, size);
                            break;
                        default:
                            printf("Lua chon khong hop le!\n");
                    }
                } while (opt != 'a' && opt != 'b');
                break;
            case 6:
                searchUserByName(user, size);
                break;
            case 7:
                printf("Thoat chuong trinh..");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choose != 7);
    return 0;
}

void menuAdmin() {
    printf("\n========== QUAN LY TAI KHOAN NGAN HANG ============\n");
    printf("|| [1]. Them nguoi dung moi.\t\t\t||\n");
    printf("|| [2]. Hien thi ra tat ca nguoi dung.\t\t||\n");
    printf("|| [3]. Xem chi tiet nguoi dung.\t\t||\n");
    printf("|| [4]. Khoa(Mo khoa) nguoi dung.\t\t||\n");
    printf("|| [5]. Sap xep nguoi dung.\t\t\t||\n");
    printf("|| [6]. Tim kiem nguoi dung theo ten.\t\t||\n");
    printf("|| [7]. Thoat.\t\t\t\t\t||\n");
    printf("===================================================\n");
    printf("Nhap lua chon: ");
}

void addUser(struct User user[], struct AccountInfor userInfor[], int *size) {
    printf("\n--- Them nguoi dung moi ---\n");
    sprintf(user[*size].userId, "U%03d", *size + 1);

    printf("Nhap ten nguoi dung: ");
    fgets(user[*size].userName, sizeof(user[*size].userName), stdin);
    user[*size].userName[strcspn(user[*size].userName, "\n")] = '\0';

    printf("Nhap ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d", &user[*size].dateOfBirth.day,
                      &user[*size].dateOfBirth.month,
                      &user[*size].dateOfBirth.year);
    getchar();

    int tmp;
    printf("Nhap gioi tinh (1 = Nam, 0 = Nu): ");
    scanf("%d", &tmp);
    user[*size].gender = (tmp == 1);
    getchar();

    printf("Nhap so dien thoai: ");
    fgets(user[*size].phone, sizeof(user[*size].phone), stdin);
    user[*size].phone[strcspn(user[*size].phone, "\n")] = '\0';

    printf("Nhap email: ");
    fgets(user[*size].email, sizeof(user[*size].email), stdin);
    user[*size].email[strcspn(user[*size].email, "\n")] = '\0';

    strcpy(userInfor[*size].userId, user[*size]. userId);
    strcpy(userInfor[*size].userName, user[*size]. userName);
    strcpy(userInfor[*size].userPassword, user[*size].phone);
    userInfor[*size].balance = 0;
    userInfor[*size].status = true;

    (*size)++;
    printf("==> Them nguoi dung thanh cong! (ID duoc cap: %s)\n", user[*size - 1].userId);
}

void showAllUsers(struct User user[], struct AccountInfor userInfor[], int size) {
    if (size == 0) {
        printf("\nChua co nguoi dung nao!\n");
        return;
    }

    printf("\n--- Danh sach tat ca nguoi dung ---\n");
    for (int i = 0; i < size; i++) {
        printf("%d. ID: %s | Ten: %s | Gioi tinh: %s |Trang thai: %s | SDT: %s | Email: %s | Ngay sinh: %02d/%02d/%04d\n",
               i + 1,
               user[i].userId,
               user[i].userName,
               user[i].gender ? "Nam" : "Nu",
               userInfor[i].status ? "opened" : "closed",
               user[i].phone,
               user[i].email,
               user[i].dateOfBirth.day,
               user[i].dateOfBirth.month,
               user[i].dateOfBirth.year);
    }
}


void searchUserByName(struct User user[], int size) {
    char keyword[50];
    int found = 0;

    printf("\nNhap ten nguoi dung muon xem: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strstr(user[i].userName, keyword) != NULL) {
            printf("\n-- Thong tin nguoi dung --\n");
            printf("%ID: %s | Ten: %s | Gioi tinh: %s | SDT: %s | Email: %s | Ngay sinh: %02d/%02d/%04d\n",
               user[i].userId,
               user[i].userName,
               user[i].gender ? "Nam" : "Nu",
               user[i].phone,
               user[i].email,
               user[i].dateOfBirth.day,
               user[i].dateOfBirth.month,
               user[i].dateOfBirth.year);
            found = 1;
        }
    }

    if (!found) {
        printf("\n==> Khong tim thay nguoi dung nao phu hop!\n");
    }
}

void searchUserById(struct User user[], int size) {
    char keyword[50];
    int found = 0;

    printf("\nNhap id nguoi dung muon xem: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(user[i].userId, keyword) == 0) {
            printf("\n-- Thong tin nguoi dung --\n");
            printf("%ID: %s | Ten: %s | Gioi tinh: %s | SDT: %s | Email: %s | Ngay sinh: %02d/%02d/%04d\n",
               user[i].userId,
               user[i].userName,
               user[i].gender ? "Nam" : "Nu",
               user[i].phone,
               user[i].email,
               user[i].dateOfBirth.day,
               user[i].dateOfBirth.month,
               user[i].dateOfBirth.year);
            found = 1;
        }
    }

    if (!found) {
        printf("\n==> Khong tim thay nguoi dung nao phu hop!\n");
    }
}

void sortAscendingUserByName(struct User user[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1; j++) {
            if (strcmp(user[j].userName, user[j + 1].userName) > 0) {
                struct User temp = user[j];
                user[j] = user[j + 1];
                user[j + 1] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void sortDescendingUserByName(struct User user[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1; j++) {
            if (strcmp(user[j].userName, user[j + 1].userName) < 0) {
                struct User temp = user[j];
                user[j] = user[j + 1];
                user[j + 1] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void LockOrUnlock(struct User user[], struct AccountInfor userInfor[], int size) {
    char keyword[50];
    printf("\nNhap ID nguoi dung muon khoa/mo khoa: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    for (int i = 0; i < size; i++) {
        if (strcmp(user[i].userId, keyword) == 0) {
            if (userInfor[i].status) {
                printf("Tai khoan %s (%s) dang mo. Ban co muon khoa? (y/n): ",
                       user[i].userName, user[i].userId);
            } else {
                printf("Tai khoan %s (%s) dang khoa. Ban co muon mo khoa? (y/n): ",
                       user[i].userName, user[i].userId);
            }

            char answer;
            scanf(" %c", &answer);
            if (answer == 'y' || answer == 'Y') {
                userInfor[i].status = !userInfor[i].status;
                printf("==> Cap nhat trang thai thanh cong!\n");
            } else {
                printf("==> Huy thao tac!\n");
            }
            return;
        }
    }
    printf("Khong tim thay nguoi dung nao trung khop voi ID!\n");
}
