#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

// =======================
//     THÊM LIÊN H?
// =======================
void addContact(Contact contacts[], int *count) {
    printf("Nhap ten: ");
    getchar(); 
    fgets(contacts[*count].name, 50, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = 0;

    printf("Nhap so dien thoai: ");
    fgets(contacts[*count].phoneNumber, 15, stdin);
    contacts[*count].phoneNumber[strcspn(contacts[*count].phoneNumber, "\n")] = 0;

    printf("Nhap email: ");
    fgets(contacts[*count].email, 50, stdin);
    contacts[*count].email[strcspn(contacts[*count].email, "\n")] = 0;

    (*count)++;
    printf("Them thanh cong!\n");
}

// =======================
//      IN D?NG B?NG
// =======================
void printTableHeader() {
    printf("\n+-----+-------------------------------+-----------------+-------------------------------+\n");
    printf("| STT |            Name               |   Phone Number  |            Email              |\n");
    printf("+-----+-------------------------------+-----------------+-------------------------------+\n");
}

void printContactRow(int index, Contact c) {
    printf("| %-3d | %-29s | %-15s | %-29s |\n",
           index + 1, c.name, c.phoneNumber, c.email);
}

void printTableFooter() {
    printf("+-----+-------------------------------+-----------------+-------------------------------+\n");
}

// =======================
//       HI?N TH? T?T C?
// =======================
void displayContacts(Contact contacts[], int count) {
    if (count == 0) {
        printf("Danh ba rong.\n");
        return;
    }

    printTableHeader();
    for (int i = 0; i < count; i++) {
        printContactRow(i, contacts[i]);
    }
    printTableFooter();
}

// =======================
//      T?M THEO TÊN
// =======================
void searchByName(Contact contacts[], int count) {
    char keyword[50];
    printf("Nhap ten muon tim: ");
    getchar();
    fgets(keyword, 50, stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, keyword) == 0) {
            printf("\nKet qua tim thay:\n");
            printTableHeader();
            printContactRow(i, contacts[i]);
            printTableFooter();
            return;
        }
    }
    printf("Khong tim thay.\n");
}

// =======================
//      XÓA THEO TÊN
// =======================
void deleteContact(Contact contacts[], int *count) {
    char target[50];
    printf("Nhap ten muon xoa: ");
    getchar();
    fgets(target, 50, stdin);
    target[strcspn(target, "\n")] = 0;

    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, target) == 0) {
            for (int j = i; j < *count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*count)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay de xoa.\n");
}

// =======================
//        MAIN MENU
// =======================
int main() {
    Contact contacts[100];
    int count = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them lien he\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(contacts, &count); break;
            case 2: displayContacts(contacts, count); break;
            case 3: searchByName(contacts, count); break;
            case 4: deleteContact(contacts, &count); break;
            case 5: printf("Da thoat.\n"); break;
            default: printf("Lua chon khong hop le.\n");
        }

    } while (choice != 5);

    return 0;
}

