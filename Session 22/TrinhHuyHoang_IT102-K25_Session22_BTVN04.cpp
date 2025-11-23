#include<stdio.h>
#include<string.h>

struct Date{
    int day;
    int month;
    int year;
};

struct Order{
    char id[36];
    char nameCustomer[67];
    float totalPrice;
    char condition[36];
    struct Date date;
};

void insertOrder(struct Order *arr, int *length){
    printf("Nhap so luong don hang: ");
    scanf("%d", length);
    getchar();

    for(int i = 0; i < *length; i++){
        printf("\nDon hang thu %d \n", i + 1);

        printf("Nhap id don hang: ");
        fgets(arr[i].id, sizeof(arr[i].id), stdin);
        arr[i].id[strcspn(arr[i].id, "\n")] = '\0';

        printf("Nhap ten khach hang: ");
        fgets(arr[i].nameCustomer, sizeof(arr[i].nameCustomer), stdin);
        arr[i].nameCustomer[strcspn(arr[i].nameCustomer, "\n")] = '\0';

        printf("Nhap ngay dat hang (dd/mm/yyyy): ");
        scanf("%d/%d/%d", &arr[i].date.day, &arr[i].date.month, &arr[i].date.year);
        getchar();

        printf("Nhap tong gia tien: ");
        scanf("%f", &arr[i].totalPrice);
        getchar();

        printf("Nhap trang thai don hang: ");
        fgets(arr[i].condition, sizeof(arr[i].condition), stdin);
        arr[i].condition[strcspn(arr[i].condition, "\n")] = '\0';
    }
}

void printOrder(struct Order *arr, int length){
    if(length == 0){
        printf("\nDanh sach don hang rong!\n");
        return;
    }

    printf("\n==========Danh sach don hang==========\n");

    for(int i = 0; i < length; i++){
        printf("ID: %s | Ten khach: %s | Date: %02d/%02d/%04d | TotalPrice: %.2f | Status: %s\n",
            arr[i].id,arr[i].nameCustomer,arr[i].date.day,arr[i].date.month,arr[i].date.year,arr[i].totalPrice,arr[i].condition);
    }
}

void updateStatus(struct Order *arr, int length){
    if(length == 0){
        printf("\nDanh sach rong!\n");
        return;
    }

    char id[15];
    getchar();
    printf("Nhap id don hang can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for(int i = 0; i < length; i++){
        if(strcmp(arr[i].id, id) == 0){
            printf("Nhap trang thai moi: ");
            fgets(arr[i].condition, sizeof(arr[i].condition), stdin);
            arr[i].condition[strcspn(arr[i].condition, "\n")] = '\0';
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay id!\n");
}


void deleteOrder(struct Order *arr, int *length){
    if(*length == 0){
        printf("\nDanh sach rong!\n");
        return;
    }

    char id[15];
    getchar();
    printf("Nhap id don hang can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for(int i = 0; i < *length; i++){
        if(strcmp(arr[i].id, id) == 0){

            for(int j = i; j < *length - 1; j++){
                arr[j] = arr[j + 1];
            }

            (*length)--;

            printf("Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay id!\n");
}


void sortOrder(struct Order *arr, int length){
    if(length <= 1){
        printf("\nKhong co gi de sap xep.\n");
        return;
    }

    for(int i = 0; i < length - 1; i++){
        for(int j = i + 1; j < length; j++){
            if(arr[i].totalPrice > arr[j].totalPrice){
                struct Order temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    printf("Sap xep thanh cong!\n");
}


void searchOrder(struct Order *arr, int length){
    if(length == 0){
        printf("\nDanh sach rong!\n");
        return;
    }

    char id[15];
    getchar();
    printf("Nhap id don hang can tim: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    for(int i = 0; i < length; i++){
        if(strcmp(arr[i].id, id) == 0){
            printf("\n--- THONG TIN DON HANG ---\n");
            printf("ID: %s | Ten khach: %s | Date: %02d/%02d/%04d | TotalPrice: %.2f | Status: %s\n",
                arr[i].id,
                arr[i].nameCustomer,
                arr[i].date.day,
                arr[i].date.month,
                arr[i].date.year,
                arr[i].totalPrice,
                arr[i].condition
            );
            return;
        }
    }

    printf("Khong tim thay id!\n");
}


int main(){
    int choice = 0;
    int length = 0;
    struct Order arr[100];

    do{
        printf("\n============MENU============");
        printf("\n1. Nhap thong tin don hang");
        printf("\n2. Hien thi thong tin don hang");
        printf("\n3. Cap nhat trang thai don hang");
        printf("\n4. Xoa don hang theo id");
        printf("\n5. Sap xep don hang theo tong so tien");
        printf("\n6. Tim kiem don hang theo id");
        printf("\n7. Thoat");
        printf("\nLua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice){
		    case 1:{
		        insertOrder(arr, &length);
		        break;
		    }
		    case 2:{
		        printOrder(arr, length);
		        break;
		    }
		    case 3:{
		        updateStatus(arr, length);
		        break;
		    }
		    case 4:{
		        deleteOrder(arr, &length);
		        break;
		    }
		    case 5:{
		        sortOrder(arr, length);
		        break;
		    }
		    case 6:{
		        searchOrder(arr, length);
		        break;
		    }
		    case 7:{
		        printf("\nThoat chuong trinh!\n");
		        return 0;
		    }
		    default:
		        printf("\nVui long chon tu 1 -> 6!\n");
		}


    }while(1);

    return 0;
}

