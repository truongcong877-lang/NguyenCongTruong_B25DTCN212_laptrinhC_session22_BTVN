#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
struct Date {
    int day;
    int month;
    int year;
};
struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct Date ngaySinh;
    char diaChi[100];
    char dienThoai[20];
};
void nhap1SV(struct SinhVien *sv) {
    printf("Nhap ma sinh vien: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';
    printf("Nhap ho ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';
    printf("Nhap ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d", &sv->ngaySinh.day, &sv->ngaySinh.month, &sv->ngaySinh.year);
    getchar();
    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';
    printf("Nhap dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}
void hienThi1SV(struct SinhVien sv) {
    printf("\nMa SV: %s\n", sv.maSV);
    printf("Ho ten: %s\n", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.ngaySinh.day, sv.ngaySinh.month, sv.ngaySinh.year);
    printf("Dia chi: %s\n", sv.diaChi);
    printf("Dien thoai: %s\n", sv.dienThoai);
}
int timTheoMa(struct SinhVien ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            return i;
        }
    }
    return -1;
}
void sapXepTheoTen(struct SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                struct SinhVien temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
}
int main() {
    struct SinhVien ds[100];
    int n = 0;
    int choice;
    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin sinh vien theo ma\n");
        printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
        case 1: {
            printf("Nhap so sinh vien: ");
            scanf("%d", &n);
            getchar();
            for (int i = 0; i < n; i++) {
                printf("\nNhap thong tin sinh vien thu %d:\n", i + 1);
                nhap1SV(&ds[i]);
            }
            break;
        }
        case 2: {
            if (n == 0) {
                printf("Danh sach rong!\n");
            } else {
                printf("\n===== DANH SACH SINH VIEN =====\n");
                for (int i = 0; i < n; i++) {
                    printf("\nSinh vien %d:\n", i + 1);
                    hienThi1SV(ds[i]);
                }
            }
            break;
        }
        case 3: {
            printf("\nNhap thong tin sinh vien moi:\n");
            nhap1SV(&ds[n]);
            n++;
            printf("Da them thanh cong!\n");
            break;
        }
        case 4: {
            char ma[20];
            printf("Nhap ma sinh vien can xoa: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int pos = timTheoMa(ds, n, ma);
            if (pos == -1) {
                printf("Khong tim thay sinh vien!\n");
            } else {
                for (int i = pos; i < n - 1; i++) {
                    ds[i] = ds[i + 1];
                }
                n--;
                printf("Da xoa sinh vien!\n");
            }
            break;
        }
        case 5: {
            char ma[20];
            printf("Nhap ma sinh vien can cap nhat: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int pos = timTheoMa(ds, n, ma);
            if (pos == -1) {
                printf("Khong tim thay sinh vien!\n");
            } else {
                printf("Nhap thong tin moi:\n");
                nhap1SV(&ds[pos]);
                printf("Da cap nhat!\n");
            }
            break;
        }
        case 6: {
            sapXepTheoTen(ds, n);
            printf("Da sap xep theo ho ten A-Z!\n");
            break;
        }
        case 7: {
            char ma[20];
            printf("Nhap ma sinh vien can tim: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int pos = timTheoMa(ds, n, ma);
            if (pos == -1) {
                printf("Khong tim thay sinh vien!\n");
            } else {
                printf("Thong tin sinh vien:\n");
                hienThi1SV(ds[pos]);
            }
            break;
        }
        case 8:
            printf("Thoat chuong trinh...\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 8);
    return 0;
}
