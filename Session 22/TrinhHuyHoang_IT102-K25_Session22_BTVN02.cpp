#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[67];
    char phoneNumber[15];
    char email[67];
};

void insertContact(Contact *arr, int *length) {
	int index;
    int currentIndex = *length;
    printf("Nhap so luong lien he: ");
    scanf("%d", &index);
    getchar(); 
    
    printf("\n--- Them lien he moi ---\n");

    for (int i = 0; i < index; i++) {
    	int pos = currentIndex + i;
        printf("\nLien he thu %d:\n", pos + 1);

        printf("Nhap ten lien he: ");
        fgets(arr[pos].name, sizeof(arr[pos].name), stdin);
        arr[pos].name[strcspn(arr[pos].name, "\n")] = '\0';

        printf("So dien thoai: ");
        fgets(arr[pos].phoneNumber, sizeof(arr[pos].phoneNumber), stdin);
        arr[pos].phoneNumber[strcspn(arr[pos].phoneNumber, "\n")] = '\0';

        printf("Email cua lien he: ");
        fgets(arr[pos].email, sizeof(arr[pos].email), stdin);
        arr[pos].email[strcspn(arr[pos].email, "\n")] = '\0';
    }
    
    *length += index;
}

void printContact(Contact *arr, int length) {
    if (length == 0) {
        printf("\nChua co du lieu!\n");
        return;
    }

    printf("\n--- DANH SACH LIEN HE ---\n");
    for (int i = 0; i < length; i++) {
        printf("\nLien he %d:\n", i + 1);
        printf("Ten: %s | So dien thoai: %s | Email: %s\n",
               arr[i].name, arr[i].phoneNumber, arr[i].email);
    }
}

void searchContact(Contact *arr, int length) {
    if (length == 0) {
        printf("\nDanh sach rong, khong the tim!\n");
        return;
    }

    char name[67];
    printf("Nhap ten muon tim: ");
    fgets(name, 67, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < length; i++) {
        if (strcmp(arr[i].name, name) == 0) {
            printf("Tim thay: %s - SDT: %s - Email: %s\n",
                   arr[i].name, arr[i].phoneNumber, arr[i].email);
            return;
        }
    }

    printf("Khong tim thay lien he!\n");
}

void deleteContact(Contact *arr, int *length) {
    if (*length == 0) {
        printf("\nDanh sach rong, khong the xoa!\n");
        return;
    }

    char name[67];
    printf("Nhap ten muon xoa: ");
    fgets(name, 67, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < *length; i++) {
        if (strcmp(arr[i].name, name) == 0) {

            for (int j = i; j < *length - 1; j++) {
                arr[j] = arr[j + 1];
            }

            (*length)--;

            printf("Da xoa lien he thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay lien he de xoa!\n");
}

int main() {
    int choice;
    int length = 0;
    Contact arr[100];

    do {
        printf("\n_____________ MENU _____________");
        printf("\n1. Them lien he moi");
        printf("\n2. Hien thi tat ca lien he");
        printf("\n3. Tim kiem theo ten");
        printf("\n4. Xoa lien he theo ten");
        printf("\n5. Thoat");
        printf("\nNhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                insertContact(arr, &length);
                break;
            case 2:
                printContact(arr, length);
                break;
            case 3:
                searchContact(arr, length);
                break;
            case 4:
                deleteContact(arr, &length);
                break;
            case 5:
                printf("\nThoat chuong trinh...\n");
                exit(0);
            default:
                printf("\nLua chon khong hop le!\n");
        }

    } while (1);

    return 0;
}

