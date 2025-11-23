#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student {
    char name[67];
    int age;
    float grade;
};

void insertInfo(Student *arr, int *length) {
    int index;
    int currentIndex = *length;

    printf("Nhap so luong hoc sinh: ");
    scanf("%d", &index);
    getchar();

    for (int i = 0; i < index; i++) {
        int pos = currentIndex + i;

        printf("\nHoc sinh thu %d:\n", pos + 1);


        printf("Nhap ten hoc sinh: ");
        fgets(arr[pos].name, sizeof(arr[pos].name), stdin);
        arr[pos].name[strcspn(arr[pos].name, "\n")] = '\0';

        printf("Tuoi hoc sinh: ");
        scanf("%d", &arr[pos].age);
        getchar();

        printf("Nhap diem hoc sinh: ");
        scanf("%f", &arr[pos].grade);
        getchar();
    }

    *length += index;
}

void displayInfo(Student *arr, int length) {
    if (length == 0) {
        printf("\nChua co du lieu!\n");
        return;
    }

    printf("\n--- DANH SACH HOC SINH ---\n");
    for (int i = 0; i < length; i++) {
        printf("\nHoc sinh %d:\n", i + 1);
        printf("Ten : %s | Tuoi: %d | Diem: %.2f\n",arr[i].name, arr[i].age, arr[i].grade);
    }
}

void avgGrade(Student *arr, int length) {
    if (length == 0) {
        printf("\nChua co du lieu!\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < length; i++) {
        sum += arr[i].grade;
    }

    printf("\nDiem trung binh cua tat ca hoc sinh: %.2f\n", sum / length);
}

int main() {
    int choice;
    int length = 0;
    Student arr[100];

    do {
        printf("\n_____________ MENU _____________");
        printf("\n1. Nhap thong tin hoc sinh");
        printf("\n2. Hien thi thong tin hoc sinh");
        printf("\n3. Diem trung binh cua hoc sinh");
        printf("\n4. Thoat");
        printf("\nNhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                insertInfo(arr, &length);
                break;
            case 2:
                displayInfo(arr, length);
                break;
            case 3:
                avgGrade(arr, length);
                break;
            case 4:
                printf("\nThoat chuong trinh...\n");
                exit(0);
            default:
                printf("\nLua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

