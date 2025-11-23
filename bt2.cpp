#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};
int main() {
    struct Contact contacts[100];
    int n = 0;
    int choice;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar(); 
        switch(choice) {
            case 1: {
                printf("\nNhap so lien he muon them: ");
                int add;
                scanf("%d", &add);
                getchar();
                for(int i = n; i < n + add; i++) {
                    printf("\nNhap thong tin lien he thu %d:\n", i + 1);
                    printf("Nhap ten: ");
                    fgets(contacts[i].name, sizeof(contacts[i].name), stdin);
                    contacts[i].name[strcspn(contacts[i].name, "\n")] = '\0';  // xóa newline
                    printf("Nhap so dien thoai: ");
                    fgets(contacts[i].phoneNumber, sizeof(contacts[i].phoneNumber), stdin);
                    contacts[i].phoneNumber[strcspn(contacts[i].phoneNumber, "\n")] = '\0';
                    printf("Nhap email: ");
                    fgets(contacts[i].email, sizeof(contacts[i].email), stdin);
                    contacts[i].email[strcspn(contacts[i].email, "\n")] = '\0';
                }
                n += add;
                break;
            }
            case 2: {
                if (n == 0) {
                    printf("\nChua co lien he nao!\n");
                } else {
                    printf("\n===== DANH SACH LIEN HE =====\n");
                    for(int i = 0; i < n; i++) {
                        printf("\nLien he %d:\n", i + 1);
                        printf("Ten: %s\n", contacts[i].name);
                        printf("So dien thoai: %s\n", contacts[i].phoneNumber);
                        printf("Email: %s\n", contacts[i].email);
                    }
                }
                break;
            }
            case 3: {
                if (n == 0) {
                    printf("\nChua co lien he nao!\n");
                } else {
                    char searchName[50];
                    printf("\nNhap ten can tim: ");
                    fgets(searchName, sizeof(searchName), stdin);
                    searchName[strcspn(searchName, "\n")] = '\0';
                    int found = 0;
                    for(int i = 0; i < n; i++) {
                        if (strcmp(contacts[i].name, searchName) == 0) {
                            printf("\nTim thay lien he:\n");
                            printf("Ten: %s\n", contacts[i].name);
                            printf("So dien thoai: %s\n", contacts[i].phoneNumber);
                            printf("Email: %s\n", contacts[i].email);
                            found = 1;
                            break;
                        }
                    }
                    if(!found) {
                        printf("\nKhong tim thay lien he!\n");
                    }
                }
                break;
            }
            case 4: {
                if (n == 0) {
                    printf("\nChua co lien he nao de xoa!\n");
                } else {
                    char deleteName[50];
                    printf("\nNhap ten lien he can xoa: ");
                    fgets(deleteName, sizeof(deleteName), stdin);
                    deleteName[strcspn(deleteName, "\n")] = '\0';
                    int found = 0;
                    for(int i = 0; i < n; i++) {
                        if (strcmp(contacts[i].name, deleteName) == 0) {
                            for(int j = i; j < n - 1; j++) {
                                contacts[j] = contacts[j + 1];
                            }
                            n--;
                            printf("\nDa xoa thanh cong!\n");
                            found = 1;
                            break;
                        }
                    }

                    if(!found) {
                        printf("\nKhong tim thay lien he de xoa!\n");
                    }
                }
                break;
            }
            case 5:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }
    } while(choice != 5);
    return 0;
}
