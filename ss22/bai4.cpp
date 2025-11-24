#include <stdio.h>
#include <string.h>

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char maDH[20];
    char tenKH[50];
    Date ngayDatHang;
    double tongTien;
    char trangThai[20]; 
} DonHang;

void inBang(DonHang arr[], int n) {
    printf("\n| %-10s | %-20s | %-10s | %-12s | %-12s |\n", 
           "Ma DH", "Ten KH", "Ngay Dat", "Tong Tien", "Trang Thai");
    printf("------------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("| %-10s | %-20s | %02d/%02d/%4d | %-12.2lf | %-12s |\n",
               arr[i].maDH,
               arr[i].tenKH,
               arr[i].ngayDatHang.ngay,
               arr[i].ngayDatHang.thang,
               arr[i].ngayDatHang.nam,
               arr[i].tongTien,
               arr[i].trangThai
        );
    }
}

void themDH(DonHang arr[], int *n) {
    DonHang x;

    printf("Nhap ma don hang: ");
    fflush(stdin);
    gets(x.maDH);

    printf("Nhap ten khach hang: ");
    gets(x.tenKH);

    printf("Nhap ngay dat (ngay thang nam): ");
    scanf("%d %d %d", &x.ngayDatHang.ngay, &x.ngayDatHang.thang, &x.ngayDatHang.nam);

    printf("Nhap tong tien: ");
    scanf("%lf", &x.tongTien);

    fflush(stdin);
    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    gets(x.trangThai);

    arr[*n] = x;
    (*n)++;

    printf("==> Them thanh cong!\n");
}

int timDH(DonHang arr[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].maDH, ma) == 0) return i;
    }
    return -1;
}

void suaDH(DonHang arr[], int n) {
    char ma[20];
    printf("Nhap ma don hang can sua: ");
    fflush(stdin);
    gets(ma);

    int pos = timDH(arr, n, ma);
    if (pos == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    printf("Nhap ten khach hang moi: ");
    gets(arr[pos].tenKH);

    printf("Nhap ngay dat moi: ");
    scanf("%d %d %d", &arr[pos].ngayDatHang.ngay,
                      &arr[pos].ngayDatHang.thang,
                      &arr[pos].ngayDatHang.nam);

    printf("Nhap tong tien moi: ");
    scanf("%lf", &arr[pos].tongTien);

    fflush(stdin);
    printf("Nhap trang thai moi: ");
    gets(arr[pos].trangThai);

    printf("==> Sua thanh cong!\n");
}

void xoaDH(DonHang arr[], int *n) {
    char ma[20];
    printf("Nhap ma don hang can xoa: ");
    fflush(stdin);
    gets(ma);

    int pos = timDH(arr, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    (*n)--;

    printf("==> Xoa thanh cong!\n");
}

void sapXepTheoTien(DonHang arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i].tongTien < arr[j].tongTien) {
                DonHang temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    printf("==> Sap xep giam dan theo tong tien thanh cong!\n");
}

int main() {
    DonHang ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n------------MENU QUAN LY DON HANG------------\n");
        printf("1. Them don hang\n");
        printf("2. Sua don hang\n");
        printf("3. Xoa don hang\n");
        printf("4. Tim don hang theo ma\n");
        printf("5. Sap xep giam dan theo tong tien\n");
        printf("6. In bang don hang\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                themDH(ds, &n);
                break;

            case 2:
                suaDH(ds, n);
                break;

            case 3:
                xoaDH(ds, &n);
                break;

            case 4: {
                char ma[20];
                printf("Nhap ma don hang can tim: ");
                fflush(stdin);
                gets(ma);

                int pos = timDH(ds, n, ma);
                if (pos == -1) printf("Khong tim thay!\n");
                else {
                    printf("==> Don hang tim thay:\n");
                    inBang(&ds[pos], 1);
                }
                break;
            }

            case 5:
                sapXepTheoTien(ds, n);
                break;

            case 6:
                inBang(ds, n);
                break;

            case 7:
                printf("Bye!\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

