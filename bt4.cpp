#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
struct Date {
    int day;
    int month;
    int year;
};
struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Date ngayDat;
    float tongTien;
    char trangThai[20];   
};
void nhapDonHang(struct DonHang *dh) {
    printf("Nhap ma don hang: ");
    fgets(dh->maDH, sizeof(dh->maDH), stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';
    printf("Nhap ten khach hang: ");
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';
    printf("Nhap ngay dat (dd mm yyyy): ");
    scanf("%d %d %d", &dh->ngayDat.day, &dh->ngayDat.month, &dh->ngayDat.year);
    getchar();
    printf("Nhap tong tien: ");
    scanf("%f", &dh->tongTien);
    getchar();
    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}
void hienThiDonHang(struct DonHang dh) {
    printf("\nMa DH: %s\n", dh.maDH);
    printf("Ten KH: %s\n", dh.tenKH);
    printf("Ngay dat: %02d/%02d/%04d\n", dh.ngayDat.day, dh.ngayDat.month, dh.ngayDat.year);
    printf("Tong tien: %.2f\n", dh.tongTien);
    printf("Trang thai: %s\n", dh.trangThai);
}
int timTheoMa(struct DonHang ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            return i;
        }
    }
    return -1;
}
void sapXepTheoTien(struct DonHang ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].tongTien > ds[j].tongTien) {
                struct DonHang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
}
int main() {
    struct DonHang ds[100];
    int n = 0;
    int choice;
    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi danh sach don hang\n");
        printf("3. Cap nhat trang thai theo ma don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien (tang dan)\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
        case 1: {
            printf("\nNhap so don hang muon them: ");
            int add;
            scanf("%d", &add);
            getchar();

            for (int i = n; i < n + add; i++) {
                printf("\nNhap thong tin don hang thu %d:\n", i + 1);
                nhapDonHang(&ds[i]);
            }
            n += add;
            break;
        }
        case 2: {
            if (n == 0) {
                printf("\nChua co don hang nao!\n");
            } else {
                printf("\n===== DANH SACH DON HANG =====\n");
                for (int i = 0; i < n; i++) {
                    hienThiDonHang(ds[i]);
                }
            }
            break;
        }
        case 3: {
            char ma[20];
            printf("Nhap ma don hang can cap nhat: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';
            int pos = timTheoMa(ds, n, ma);
            if (pos == -1) {
                printf("Khong tim thay don hang!\n");
            } else {
                printf("Nhap trang thai moi: ");
                fgets(ds[pos].trangThai, sizeof(ds[pos].trangThai), stdin);
                ds[pos].trangThai[strcspn(ds[pos].trangThai, "\n")] = '\0';
                printf("Da cap nhat trang thai!\n");
            }
            break;
        }
        case 4: {
            char ma[20];
            printf("Nhap ma don hang can xoa: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int pos = timTheoMa(ds, n, ma);
            if (pos == -1) {
                printf("Khong tim thay don hang!\n");
            } else {
                for (int i = pos; i < n - 1; i++) {
                    ds[i] = ds[i + 1];
                }
                n--;
                printf("Da xoa don hang!\n");
            }
            break;
        }
        case 5: {
            sapXepTheoTien(ds, n);
            printf("Da sap xep theo tong tien tang dan!\n");
            break;
        }
        case 6: {
            char ma[20];
            printf("Nhap ma don hang can tim: ");
            fgets(ma, sizeof(ma), stdin);
            ma[strcspn(ma, "\n")] = '\0';

            int pos = timTheoMa(ds, n, ma);
            if (pos == -1) {
                printf("Khong tim thay don hang!\n");
            } else {
                printf("Thong tin don hang:\n");
                hienThiDonHang(ds[pos]);
            }
            break;
        }
        case 7:
            printf("Thoat chuong trinh...\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 7);
    return 0;
}

