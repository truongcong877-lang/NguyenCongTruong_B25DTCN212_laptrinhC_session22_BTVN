#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
struct Student {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Student students[100];
    int n = 0;   
    int choice;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi danh sach hoc sinh\n");
        printf("3. Tinh diem trung binh tat ca hoc sinh\n");
        printf("4. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar(); 
        switch (choice) {
            case 1: {
                printf("\nNhap so hoc sinh muon them: ");
                int add;
                scanf("%d", &add);
                getchar();

                for (int i = n; i < n + add; i++) {
                    printf("\nNhap thong tin hoc sinh thu %d:\n", i + 1);

                    printf("Nhap ten: ");
                    fgets(students[i].name, sizeof(students[i].name), stdin);

                    printf("Nhap tuoi: ");
                    scanf("%d", &students[i].age);

                    printf("Nhap diem: ");
                    scanf("%f", &students[i].grade);
                    getchar();
                }
                n += add;
                break;
            }
            case 2: {
                if (n == 0) {
                    printf("\nChua co hoc sinh nao!\n");
                } else {
                    printf("\n=== DANH SACH HOC SINH ===\n");
                    for (int i = 0; i < n; i++) {
                        printf("\nHoc sinh %d:\n", i + 1);
                        printf("Ten: %s", students[i].name);
                        printf("Tuoi: %d\n", students[i].age);
                        printf("Diem: %.2f\n", students[i].grade);
                    }
                }
                break;
            }
            case 3: {
                if (n == 0) {
                    printf("\nChua co du lieu de tinh trung binh!\n");
                } else {
                    float sum = 0;
                    for (int i = 0; i < n; i++) {
                        sum += students[i].grade;
                    }
                    printf("\nDiem trung binh tat ca hoc sinh = %.2f\n", sum / n);
                }
                break;
            }
            case 4:
                printf("Thoat chuong trinh\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 4);

    return 0;
}
