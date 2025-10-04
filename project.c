#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

struct Date {
    int day, month, year;
};

struct Transaction {
    char transactionId[10];
    double amount;
    char type[10]; // deposit(nạp) / transfer(chuyển) / withdraw(rút)
    char massage[50];
    struct Date transactionDate;
};

struct AccountInfor {
    char userId[20];
    double balance;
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
    char phone[11];
    char email[20];
};
//Quan tri vien
void menuAdmin(struct User user[], struct AccountInfor userInfor[], int *size);
void addUser(struct User user[], struct AccountInfor userInfor[], int *size);
void showAllUsers(struct User user[], struct AccountInfor userInfor[], int size);
void searchUserByName(struct User user[], int size);
void searchUserById(struct User user[], int size);
void deleteUser(struct User user[], struct AccountInfor userInfor[], int *size);
void sortAscendingUserByName(struct User user[], struct AccountInfor userInfor[], int size);
void sortDescendingUserByName(struct User user[], struct AccountInfor userInfor[], int size);
void LockOrUnlock(struct User user[], struct AccountInfor userInfor[], int size);
void sortDescendingByYear(struct User user[], struct AccountInfor userInfor[], int size);
void sortAscendingByYear(struct User user[], struct AccountInfor userInfor[], int size);
//Nguoi dung
void menuUser(struct User user[], struct AccountInfor userInfor[], int size, char currentId[]);
void showUserInfo(struct User user[], struct AccountInfor userInfor[], int size, char currentId[]);
void editUserInfo(struct User user[], struct AccountInfor userInfor[], int size, char currentId[]);
void deposit(struct AccountInfor userInfor[], int size, char currentId[]);
void withdraw(struct AccountInfor userInfor[], int size, char currentId[]);
void changePassword(struct AccountInfor userInfor[], int size, char currentId[]);
void transfer(struct AccountInfor userInfor[], int size, char currentId[]);

bool loginAdmin() {
    char username[20];
    char password[20];

    while (1) {
        printf("Nhap tai khoan admin: ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0';

        printf("Nhap mat khau admin: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(username, "admin") == 0 && strcmp(password, "123456") == 0) {
            printf("Dang nhap thanh cong!\n");
            return true;
        } else {
            printf("Thong tin dang nhap sai, vui long thu lai!\n\n");
        }
    }
}

void loginUser(struct User user[], struct AccountInfor userInfor[], int size, char currentAccount[10]) {
    char loginEmail[20];
    char password[20];
    int tmp = 1;
    do {
        printf("Nhap tai khoan email: ");
        fgets(loginEmail, sizeof(loginEmail), stdin);
        loginEmail[strcspn(loginEmail, "\n")] = '\0';
        printf("Nhap mat khau: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        for (int i = 0; i < size; i++) {
            if (strcmp(user[i].email, loginEmail) == 0 && strcmp(userInfor[i].userPassword, password) == 0) {
                if (!userInfor[i].status) {
                    printf("Tai khoan cua ban dang bi khoa!\n");
                    tmp = 2;
                    break;
                }
                tmp = 0;
                strcpy(currentAccount, user[i].userId);
                break;
            }
        }
        if (tmp == 1) {
            printf("Thong tin dang nhap khong chinh xac! Vui long thu lai!\n");
        }
    } while (tmp);
    printf("Dang nhap thanh cong!\n");
}

int main() {
    struct Transaction transactionHistory[100];
    struct User user[100] = {
        {"U001", "Nguyen Van A", {11, 1, 2000}, true, "0123456789", "a@gmail.com"},
        {"U002", "Tran Thi B", {15, 5, 1999}, false, "0987654321", "b@gmail.com"},
        {"U011", "Le Van C", {20, 10, 2001}, true, "0901122334", "c@gmail.com"}
    };
    struct AccountInfor userInfor[100] = {
        {"U001", 1300000, true, "Nguyen Van A", "0123456789", {
                    {"U001", 500000, "Send", "Chuyen cho Tran Thi B", {1, 9, 2025}},
                    {"U002", 150000, "Receive", "Nhan tu Le Van C", {2, 9, 2025}}
                }
        },
        {"U002", 2750000, false, "Tran Thi B", "0987654321", {
                    {"U003", 200000, "Send", "Chuyen lai cho Nguyen Van A", {2, 9, 2025}},
                    {"U004", 300000, "Receive", "Nhan tu Le Van C", {3, 9, 2025}}
                }
            },
        {"U003", 700000,  true, "Le Van C", "0901122334", {
                    {"U005", 300000, "Send", "Chuyen cho Tran Thi B", {3, 9, 2025}},
                    {"U006", 150000, "Receive", "Nhan tu Nguyen Van A", {4, 9, 2025}}
                }
            }
    };
    int size = 3;
    int role;
    do {
        printf("====== BANK ACCOUNT ======\n");
        printf(" 1. Admin\n");
        printf(" 2. User\n");
        printf(" 0. Exit.\n");
        printf("==========================\n");
        printf("Your option: ");
        scanf("%d", &role);
        getchar();

        switch (role) {
            case 1:
                if (loginAdmin()) {
                    menuAdmin(user, userInfor, &size);
                }
                break;

            case 2:
                char accountUser[10];
                loginUser(user, userInfor, size, accountUser);
                menuUser(user, userInfor, size, accountUser);
                break;
            case 0:
                printf("Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon vai tro khong hop le!\n");
                break;
        }
    } while (role != 0);

    return 0;
}
//                             ADMIN
void menuAdmin(struct User user[], struct AccountInfor userInfor[], int *size) {
    int choose;
    do {
        printf("\n========== QUAN LY TAI KHOAN NGAN HANG ============\n");
        printf("|| [1]. Them nguoi dung moi.\t\t\t||\n");
        printf("|| [2]. Hien thi ra tat ca nguoi dung.\t\t||\n");
        printf("|| [3]. Xem chi tiet nguoi dung theo ID.\t||\n");
        printf("|| [4]. Khoa(Mo khoa) nguoi dung.\t\t||\n");
        printf("|| [5]. Xoa nguoi dung.\t\t\t\t||\n");
        printf("|| [6]. Sap xep nguoi dung theo ten.\t\t||\n");
        printf("|| [7]. Tim kiem nguoi dung theo ten.\t\t||\n");
        printf("|| [8]. Sap xep nguoi dung theo tuoi.\t\t||\n");
        printf("|| [9]. Quay lai menu chinh.\t\t\t||\n");
        printf("===================================================\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choose);
        getchar();

        switch (choose) {
            case 1:
                addUser(user, userInfor, size);
                break;
            case 2:
                showAllUsers(user, userInfor, *size);
                break;
            case 3:
                searchUserById(user, *size);
                break;
            case 4:
                LockOrUnlock(user, userInfor, *size);
                break;
            case 5:
                deleteUser(user, userInfor, size);
                break;
            case 6:
                char opt;
                do {
                    printf("===== [5]. Sap xep nguoi dung =====\n");
                    printf("||  a. Sap xep tu A den Z \t ||\n");
                    printf("||  b. Sap xep tu Z den A \t ||\n");
                    printf("===================================\n");
                    printf("Nhap lua chon: ");
                    scanf(" %c", &opt);
                    getchar();
                    switch (opt) {
                        case 'a':
                            sortAscendingUserByName(user, userInfor, *size);
                            break;
                        case 'b':
                            sortDescendingUserByName(user, userInfor, *size);
                            break;
                        default:
                            printf("Lua chon khong hop le!\n");
                    }
                } while (opt != 'a' && opt != 'b');
                break;
            case 7:
                searchUserByName(user, *size);
                break;
            case 8:
                char opt2;
                do {
                    printf("========= [7]. Sap xep nguoi dung =========\n");
                    printf("||  a. Sap xep theo tuoi giam dan \t ||\n");
                    printf("||  b. Sap xep theo tuoi tang dan \t ||\n");
                    printf("===========================================\n");
                    printf("Nhap lua chon: ");
                    scanf(" %c", &opt2);
                    getchar();
                    switch (opt2) {
                        case 'a':
                            sortDescendingByYear(user, userInfor, *size);
                            break;
                        case 'b':
                            sortAscendingByYear(user, userInfor, *size);
                            break;
                        default:
                            printf("Lua chon khong hop le!\n");
                    }
                } while (opt2 != 'a' && opt2 != 'b');
                break;
            case 9:
                printf("Dang quay lai menu chinh..\n\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choose != 9);
}

void addUser(struct User user[], struct AccountInfor userInfor[], int *size) {
    printf("\n--- Them nguoi dung moi ---\n");
    char maxID[20];
    strcpy(maxID, userInfor[0].userId);
    for (int i = 0; i < *size; i++) {
        if (strcmp(userInfor[i].userId, maxID) > 0) {
            strcpy(maxID, userInfor[i].userId);
        }
    }
    if (maxID[3] == '9') {
        if (maxID[2] == '9') {
            maxID[1] += 1;
        }else {
            maxID[2] += 1;
        }
    }else {
        maxID[3] += 1;
    }
    strcpy(user[*size].userId, maxID);

    do {
        printf("Nhap ten nguoi dung: ");
        fgets(user[*size].userName, sizeof(user[*size].userName), stdin);
        user[*size].userName[strcspn(user[*size].userName, "\n")] = '\0';

        if (strlen(user[*size].userName) == 0) {
            printf("Ten nguoi dung khong duoc rong!\n");
        } else {
            int duplicate = 0;
            for (int i = 0; i < *size; i++) {
                char temp1[100] = "";
                for (int j = 0; j < strlen(user[i].userName); j++) {
                    if (user[i].userName[j] >= 'A' && user[i].userName[j] <= 'Z') {
                        temp1[j] = user[i].userName[j] + 32;
                    }else {
                        temp1[j] = user[i].userName[j];
                    }
                }

                char temp2[100] = "";
                for (int j = 0; j < strlen(user[*size].userName); j++) {
                    if (user[*size].userName[j] >= 'A' && user[*size].userName[j] <= 'Z') {
                        temp2[j] = user[*size].userName[j] + 32;
                    }else {
                        temp2[j] = user[*size].userName[j];
                    }
                }
                if (strcmp(temp1, temp2) == 0) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate) {
                printf("Username da ton tai, nhap lai!\n");
                user[*size].userName[0] = '\0';
            }
        }
    } while (strlen(user[*size].userName) == 0);

    do {
        printf("Nhap ngay sinh (dd mm yyyy): ");
        scanf("%d %d %d", &user[*size].dateOfBirth.day,
                          &user[*size].dateOfBirth.month,
                          &user[*size].dateOfBirth.year);
        getchar();
        if (user[*size].dateOfBirth.day < 1 || user[*size].dateOfBirth.day > 31) {
            printf("Ngay thang nam sinh khong hop le!\n");
        }else if (user[*size].dateOfBirth.month < 1 || user[*size].dateOfBirth.month > 12) {
            printf("Ngay thang nam sinh khong hop le!\n");
        }else if (user[*size].dateOfBirth.year < 1900 || user[*size].dateOfBirth.year > 2025) {
            printf("Ngay thang nam sinh khong hop le!\n");
        }else {
            break;
        }
    } while (1);


    int tmp;
    do {
        printf("Nhap gioi tinh (1 = Nam, 0 = Nu): ");
        scanf("%d", &tmp);
        getchar();
    } while (tmp != 0 && tmp != 1);
    user[*size].gender = (tmp == 1);

    do {
        int valid = 1;
        printf("Nhap so dien thoai (10 chu so, bat dau bang 0): ");
        fgets(user[*size].phone, sizeof(user[*size].phone), stdin);
        user[*size].phone[strcspn(user[*size].phone, "\n")] = '\0';

        if (strlen(user[*size].phone) != 10 || user[*size].phone[0] != '0') {
            valid = 0;
        } else {
            for (int i = 0; i < 10; i++) {
                if (user[*size].phone[i] < '0' || user[*size].phone[i] > '9') {
                    valid = 0;
                    break;
                }
            }
        }

        for (int i = 0; i < *size && valid; i++) {
            if (strcmp(user[i].phone, user[*size].phone) == 0) {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("So dien thoai khong hop le hoac da ton tai, nhap lai!\n");
            user[*size].phone[0] = '\0';
        }
    } while (strlen(user[*size].phone) == 0);

    int valid2;
    getchar();
    do {
        valid2 = 1;
        printf("Nhap email: ");
        fgets(user[*size].email, sizeof(user[*size].email), stdin);
        user[*size].email[strcspn(user[*size].email, "\n")] = '\0';

        if (strlen(user[*size].email) == 0 || strchr(user[*size].email, '@') == NULL || strchr(user[*size].email, '.') == NULL) {
            valid2 = 0;
        }

        for (int i = 0; i < *size && valid2; i++) {
            if (strcmp(user[i].email, user[*size].email) == 0) {
                valid2 = 0;
                break;
            }
        }

        if (!valid2) {
            printf("Email khong hop le hoac da ton tai, nhap lai!\n");
            printf("\n");
        }
    } while (valid2 == 0);

    strcpy(userInfor[*size].userId, user[*size].userId);
    strcpy(userInfor[*size].userName, user[*size].userName);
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
    printf("-----------------------------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%d. ID: %s \n | Ten: %s | Gioi tinh: %s |Trang thai: %s |\n | SDT: %s | Email: %s | Ngay sinh: %02d/%02d/%04d|\n",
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
        printf("-----------------------------------------------------------------------\n");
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
            printf("ID: %s | Ten: %s | Gioi tinh: %s | SDT: %s | Email: %s | Ngay sinh: %02d/%02d/%04d\n",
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
            printf("ID: %s | Ten: %s | Gioi tinh: %s | SDT: %s | Email: %s | Ngay sinh: %02d/%02d/%04d\n",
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

void deleteUser(struct User user[], struct AccountInfor userInfor[], int *size) {
    char keyword[20];
    printf("\nNhap ID nguoi dung muon xoa: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < *size; i++) {
        if (strcmp(user[i].userId, keyword) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("==> Khong tim thay nguoi dung voi ID: %s\n", keyword);
        return;
    }

    char confirm;
    printf("Ban co chac muon xoa nguoi dung %s (%s)? (y/n): ",
           user[found].userName, user[found].userId);
    scanf(" %c", &confirm);
    getchar();

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = found; i < *size - 1; i++) {
            user[i] = user[i + 1];
            userInfor[i] = userInfor[i + 1];
        }
        (*size)--;
        printf("==> Da xoa nguoi dung thanh cong!\n");
    } else {
        printf("==> Huy thao tac xoa.\n");
    }
}

void sortAscendingUserByName(struct User user[], struct AccountInfor userInfor[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (strcmp(user[j].userName, user[j + 1].userName) > 0) {
                struct User tempUser = user[j];
                user[j] = user[j + 1];
                user[j + 1] = tempUser;

                struct AccountInfor tempAcc = userInfor[j];
                userInfor[j] = userInfor[j + 1];
                userInfor[j + 1] = tempAcc;
            }
        }
    }
    printf("Sap xep tang dan theo ten thanh cong!\n");
}

void sortDescendingUserByName(struct User user[], struct AccountInfor userInfor[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (strcmp(user[j].userName, user[j + 1].userName) < 0) {
                struct User tempUser = user[j];
                user[j] = user[j + 1];
                user[j + 1] = tempUser;

                struct AccountInfor tempAcc = userInfor[j];
                userInfor[j] = userInfor[j + 1];
                userInfor[j + 1] = tempAcc;
            }
        }
    }
    printf("Sap xep giam dan theo ten thanh cong!\n");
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
            } else if (answer == 'n' || answer == 'N'){
                printf("==> Huy thao tac!\n");
            }
            return;
        }
    }
    printf("Khong tim thay nguoi dung nao trung khop voi ID!\n");
}

void sortDescendingByYear(struct User user[], struct AccountInfor userInfor[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (user[j].dateOfBirth.year < user[j + 1].dateOfBirth.year) {
                struct User tempUser = user[j];
                user[j] = user[j + 1];
                user[j + 1] = tempUser;

                struct AccountInfor tempAcc = userInfor[j];
                userInfor[j] = userInfor[j + 1];
                userInfor[j + 1] = tempAcc;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void sortAscendingByYear(struct User user[], struct AccountInfor userInfor[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (user[j].dateOfBirth.year > user[j + 1].dateOfBirth.year) {
                struct User tempUser = user[j];
                user[j] = user[j + 1];
                user[j + 1] = tempUser;

                struct AccountInfor tempAcc = userInfor[j];
                userInfor[j] = userInfor[j + 1];
                userInfor[j + 1] = tempAcc;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

//                              USER
void menuUser(struct User user[], struct AccountInfor userInfor[], int size, char currentId[]) {
    int choose;
    do {
        printf("\n========== QUAN LY TAI KHOAN NGUOI DUNG ===========\n");
        printf("|| [1]. Hien thi thong tin tai khoan.\t\t||\n");
        printf("|| [2]. Chinh sua thong tin ca nhan.\t\t||\n");
        printf("|| [3]. Nap tien vao tai khoan.\t\t\t||\n");
        printf("|| [4]. Rut tien tu tai khoan.\t\t\t||\n");
        printf("|| [5]. Doi mat khau.\t\t\t\t||\n");
        printf("|| [6]. Chuyen tien cho tai khoan khac.\t\t||\n");
        printf("|| [7]. Quay lai Menu chinh.\t\t\t||\n");
        printf("===================================================\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choose);
        getchar();

        switch (choose) {
            case 1:
                showUserInfo(user, userInfor, size, currentId);
                break;
            case 2:
                editUserInfo(user, userInfor, size, currentId);
                break;
            case 3:
                deposit(userInfor, size, currentId);
                break;
            case 4:
                withdraw(userInfor, size, currentId);
                break;
            case 5:
                changePassword(userInfor, size, currentId);
                break;
            case 6:
                transfer(userInfor, size, currentId);
                break;
            case 7:
                printf("Thoat menu User...\n\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choose != 7);
}

void showUserInfo(struct User user[], struct AccountInfor userInfor[], int size, char currentId[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(user[i].userId, currentId) == 0) {
            printf("\n====== THONG TIN TAI KHOAN ======\n");
            printf("ID: %s\n", user[i].userId);
            printf("Ho ten: %s\n", user[i].userName);
            printf("Ngay sinh: %02d/%02d/%04d\n",
                   user[i].dateOfBirth.day,
                   user[i].dateOfBirth.month,
                   user[i].dateOfBirth.year);
            printf("Gioi tinh: %s\n", user[i].gender ? "Nam" : "Nu");
            printf("So dien thoai: %s\n", user[i].phone);
            printf("Email: %s\n", user[i].email);
            printf("So du hien tai: %.2f VND\n", userInfor[i].balance);
            printf("Trang thai tai khoan: %s\n", userInfor[i].status ? "Mo" : "Khoa");
            printf("=================================\n\n");
            printf("\n------- LICH SU GIAO DICH -------\n");
            int hasTransaction = 0;
            for (int j = 0; j < 100; j++) {
                if (strlen(userInfor[i].transactionHistory[j].transactionId) == 0) continue;

                hasTransaction = 1;
                struct Transaction t = userInfor[i].transactionHistory[j];
                printf("Ma GD: %s | Ngay: %02d/%02d/%04d\n",
                       t.transactionId,
                       t.transactionDate.day,
                       t.transactionDate.month,
                       t.transactionDate.year);

                if (strcmp(t.type, "Send") == 0) {
                    printf("Da chuyen %.1f VND\n", t.amount);
                } else {
                    printf("Da nhan %.1f VND\n", t.amount);
                }
                printf("Noi dung: %s\n", t.massage);
                printf("---------------------------------\n");
            }

            if (!hasTransaction) {
                printf("Chua co giao dich nao!\n");
            }
            return;
        }
    }
    printf("\n==> Khong tim thay thong tin tai khoan!\n");
}

void editUserInfo(struct User user[], struct AccountInfor userInfor[], int size, char currentId[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(user[i].userId, currentId) == 0) {
            printf("\n--- CHINH SUA THONG TIN ---\n");
            printf("Thong tin hien tai:\n");
            printf("Ten: %s\n", user[i].userName);
            printf("Ngay sinh: %02d/%02d/%04d\n",
                   user[i].dateOfBirth.day,
                   user[i].dateOfBirth.month,
                   user[i].dateOfBirth.year);
            printf("Gioi tinh: %s\n", user[i].gender ? "Nam" : "Nu");
            printf("So dien thoai: %s\n", user[i].phone);
            printf("Email: %s\n", user[i].email);

            printf("\nNhap thong tin moi:\n");

            // --- Nhập tên ---
            do {
                printf("Ten moi: ");
                fgets(user[i].userName, sizeof(user[i].userName), stdin);
                user[i].userName[strcspn(user[i].userName, "\n")] = '\0';
                if (strlen(user[i].userName) == 0) {
                    printf("Ten khong duoc rong, vui long nhap lai!\n");
                }
            } while (strlen(user[i].userName) == 0);
            strcpy(userInfor[i].userName, user[i].userName);

            // --- Nhập ngày sinh ---
            do {
                printf("Ngay sinh moi (dd mm yyyy): ");
                if (scanf("%d %d %d",
                          &user[i].dateOfBirth.day,
                          &user[i].dateOfBirth.month,
                          &user[i].dateOfBirth.year) != 3) {
                    printf("Nhap sai dinh dang!\n");
                    while (getchar() != '\n'); // xóa buffer
                    continue;
                }
                while (getchar() != '\n'); // xóa \n còn sót

                if (user[i].dateOfBirth.day < 1 || user[i].dateOfBirth.day > 31 ||
                    user[i].dateOfBirth.month < 1 || user[i].dateOfBirth.month > 12 ||
                    user[i].dateOfBirth.year < 1900 || user[i].dateOfBirth.year > 2025) {
                    printf("Ngay sinh khong hop le, nhap lai!\n");
                } else break;
            } while (1);

            // --- Nhập giới tính ---
            int tmp;
            do {
                char line[10];
                printf("Nhap gioi tinh (1 = Nam, 0 = Nu): ");
                fgets(line, sizeof(line), stdin);
                if (sscanf(line, "%d", &tmp) != 1 || (tmp != 0 && tmp != 1)) {
                    printf("Chi duoc nhap 0 hoac 1!\n");
                } else break;
            } while (1);
            user[i].gender = (tmp == 1);

            // --- Nhập số điện thoại ---
            do {
                int valid = 1;
                printf("So dien thoai moi (10 chu so, bat dau bang 0): ");
                fgets(user[i].phone, sizeof(user[i].phone), stdin);
                user[i].phone[strcspn(user[i].phone, "\n")] = '\0';

                if (strlen(user[i].phone) != 10 || user[i].phone[0] != '0') {
                    valid = 0;
                } else {
                    for (int j = 0; j < 10; j++) {
                        if (user[i].phone[j] < '0' || user[i].phone[j] > '9') {
                            valid = 0;
                            break;
                        }
                    }
                }

                if (!valid) {
                    printf("So dien thoai khong hop le, vui long nhap lai!\n");
                } else break;
            } while (1);

            // --- Nhập email ---
            getchar();
            do {
                printf("Email moi: ");
                fgets(user[i].email, sizeof(user[i].email), stdin);
                user[i].email[strcspn(user[i].email, "\n")] = '\0';

                if (strlen(user[i].email) == 0 || strchr(user[i].email, '@') == NULL || strchr(user[i].email, '.') == NULL) {
                    printf("Email khong hop le, vui long nhap lai!\n");
                } else break;
            } while (1);

            printf("\n==> Cap nhat thong tin thanh cong!\n");
            return;
        }
    }
    printf("\n==> Khong tim thay tai khoan!\n");
}

void deposit(struct AccountInfor userInfor[], int size, char currentId[]) {
    char input[50];
    double amount;

    do {
        printf("Nhap so tien muon nap: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        int valid = 1, dotCount = 0;
        for (int i = 0; i < strlen(input); i++) {
            if (input[i] == '.') {
                dotCount++;
                if (dotCount > 1) { valid = 0; break; }
            } else if (input[i] < '0' || input[i] > '9') {
                valid = 0; break;
            }
        }

        if (!valid || strlen(input) == 0) {
            printf("Vui long nhap so hop le!\n");
            continue;
        }

        amount = atof(input);
        if (amount <= 0) {
            printf("So tien nap phai lon hon 0!\n");
        } else break;
    } while (1);

    for (int i = 0; i < size; i++) {
        if (strcmp(userInfor[i].userId, currentId) == 0) {
            userInfor[i].balance += amount;

            for (int j = 0; j < 100; j++) {
                if (strlen(userInfor[i].transactionHistory[j].transactionId) == 0) {
                    sprintf(userInfor[i].transactionHistory[j].transactionId, "GD%03d", j + 1);
                    userInfor[i].transactionHistory[j].amount = amount;
                    strcpy(userInfor[i].transactionHistory[j].type, "Deposit");
                    strcpy(userInfor[i].transactionHistory[j].massage, "Nap tien vao tai khoan");

                    userInfor[i].transactionHistory[j].transactionDate.day = 10;
                    userInfor[i].transactionHistory[j].transactionDate.month = 9;
                    userInfor[i].transactionHistory[j].transactionDate.year = 2025;
                    break;
                }
            }

            printf("==> Nap tien thanh cong! So du moi: %.2f VND\n", userInfor[i].balance);
            return;
        }
    }
    printf("Khong tim thay tai khoan!\n");
}

void withdraw(struct AccountInfor userInfor[], int size, char currentId[]) {
    char input[50];
    double amount;

    do {
        printf("Nhap so tien muon rut: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        int valid = 1, dotCount = 0;
        for (int i = 0; i < strlen(input); i++) {
            if (input[i] == '.') {
                dotCount++;
                if (dotCount > 1) { valid = 0; break; }
            } else if (input[i] < '0' || input[i] > '9') {
                valid = 0; break;
            }
        }

        if (!valid || strlen(input) == 0) {
            printf("Vui long nhap so hop le!\n");
            continue;
        }

        amount = atof(input);
        if (amount <= 0) {
            printf("So tien rut phai lon hon 0!\n");
        } else break;
    } while (1);

    for (int i = 0; i < size; i++) {
        if (strcmp(userInfor[i].userId, currentId) == 0) {
            if (amount > userInfor[i].balance) {
                printf("So du khong du de rut!\n");
                return;
            }

            userInfor[i].balance -= amount;

            for (int j = 0; j < 100; j++) {
                if (strlen(userInfor[i].transactionHistory[j].transactionId) == 0) {
                    sprintf(userInfor[i].transactionHistory[j].transactionId, "GD%03d", j + 1);
                    userInfor[i].transactionHistory[j].amount = amount;
                    strcpy(userInfor[i].transactionHistory[j].type, "Withdraw");
                    strcpy(userInfor[i].transactionHistory[j].massage, "Rut tien tu tai khoan");

                    userInfor[i].transactionHistory[j].transactionDate.day = 10;
                    userInfor[i].transactionHistory[j].transactionDate.month = 9;
                    userInfor[i].transactionHistory[j].transactionDate.year = 2025;
                    break;
                }
            }

            printf("==> Rut tien thanh cong! So du con lai: %.2f VND\n", userInfor[i].balance);
            return;
        }
    }
    printf("Khong tim thay tai khoan!\n");
}

void changePassword(struct AccountInfor userInfor[], int size, char currentId[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(userInfor[i].userId, currentId) == 0) {
            char newPassword[20];
            char oldPassword[20];
            char confirmPassword[20];
            int valid;
            do {
                valid = 0;
                printf("Nhap lai mat khau cu:");
                fgets(oldPassword, sizeof(oldPassword), stdin);
                oldPassword[strcspn(oldPassword, "\n")] = '\0';
                if (strcmp(oldPassword, userInfor[i].userPassword) == 0) {
                    printf("Nhap mat khau moi: ");
                    fgets(newPassword, sizeof(newPassword), stdin);
                    newPassword[strcspn(newPassword, "\n")] = '\0';
                    printf("Nhap lai mat khau moi: ");
                    fgets(confirmPassword, sizeof(confirmPassword), stdin);
                    confirmPassword[strcspn(confirmPassword, "\n")] = '\0';
                    if (strcmp(newPassword, confirmPassword) != 0) {
                        printf("Mat khau khong trung khop, vui long nhap lai!\n");
                        valid = 1;
                    }
                }else {
                    printf("Sai mat khau vui long nhap lai!\n");
                    valid = 1;
                }
            } while (valid);
            strcpy(userInfor[i].userPassword, newPassword);
            printf("Thay doi mat khau thanh cong!\n");
        }
    }

}

void transfer(struct AccountInfor userInfor[], int size, char currentId[]) {
    double amount;
    char transferName[20];

    int valid;
    do {
        valid = 0;
        printf("Nhap nguoi ban muon chuyen: ");
        fgets(transferName, sizeof(transferName), stdin);
        transferName[strcspn(transferName, "\n")] = '\0';

        for (int i = 0; i < size; i++) {
            if (strcmp(userInfor[i].userName, transferName) == 0) {
                valid = 1;
                break;
            }
        }
        if (!valid) {
            printf("Nguoi dung khong ton tai. Vui long nhap lai!\n");
        }
    } while (!valid);

    char input[50];
    do {
        printf("Nhap so tien muon chuyen: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        int valid = 1, dotCount = 0;
        for (int i = 0; i < strlen(input); i++) {
            if (input[i] == '.') {
                dotCount++;
                if (dotCount > 1) { valid = 0; break; }
            } else if (input[i] < '0' || input[i] > '9') {
                valid = 0; break;
            }
        }

        if (!valid || strlen(input) == 0) {
            printf("Vui long nhap so hop le!\n");
            continue;
        }

        amount = atof(input);
        if (amount <= 0) {
            printf("So tien chuyen phai lon hon 0!\n");
        } else break;
    } while (1);

    int senderIndex = -1, receiverIndex = -1;

    for (int i = 0; i < size; i++) {
        if (strcmp(userInfor[i].userId, currentId) == 0) {
            senderIndex = i;
        }
        if (strcmp(userInfor[i].userName, transferName) == 0) {
            receiverIndex = i;
        }
    }

    if (senderIndex == -1 || receiverIndex == -1 || senderIndex == receiverIndex) {
        printf("Loi! Khong the chuyen khoan!\n");
        return;
    }

    if (amount <= 0) {
        printf("So tien chuyen phai lon hon 0!\n");
        return;
    }
    if (userInfor[senderIndex].balance < amount) {
        printf("So du khong du!\n");
        return;
    }

    userInfor[senderIndex].balance -= amount;
    userInfor[receiverIndex].balance += amount;

    for (int j = 0; j < 100; j++) {
        if (strlen(userInfor[senderIndex].transactionHistory[j].transactionId) == 0) {
            sprintf(userInfor[senderIndex].transactionHistory[j].transactionId, "GD%03d", j + 1);
            userInfor[senderIndex].transactionHistory[j].amount = amount;
            strcpy(userInfor[senderIndex].transactionHistory[j].type, "Transfer");
            sprintf(userInfor[senderIndex].transactionHistory[j].massage, "Chuyen tien den %s", transferName);

            userInfor[senderIndex].transactionHistory[j].transactionDate.day = 10;
            userInfor[senderIndex].transactionHistory[j].transactionDate.month = 9;
            userInfor[senderIndex].transactionHistory[j].transactionDate.year = 2025;
            break;
        }
    }

    for (int j = 0; j < 100; j++) {
        if (strlen(userInfor[receiverIndex].transactionHistory[j].transactionId) == 0) {
            sprintf(userInfor[receiverIndex].transactionHistory[j].transactionId, "GD%03d", j + 1);
            userInfor[receiverIndex].transactionHistory[j].amount = amount;
            strcpy(userInfor[receiverIndex].transactionHistory[j].type, "Receive");
            sprintf(userInfor[receiverIndex].transactionHistory[j].massage, "Nhan tien tu %s", userInfor[senderIndex].userName);

            userInfor[receiverIndex].transactionHistory[j].transactionDate.day = 10;
            userInfor[receiverIndex].transactionHistory[j].transactionDate.month = 9;
            userInfor[receiverIndex].transactionHistory[j].transactionDate.year = 2025;
            break;
        }
    }

    printf("==> Chuyen tien thanh cong!\n");
    printf("So du hien tai cua ban: %.2f VND\n", userInfor[senderIndex].balance);
}
