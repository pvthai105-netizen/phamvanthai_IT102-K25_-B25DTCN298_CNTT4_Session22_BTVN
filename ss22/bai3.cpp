#include <stdio.h>
#include <string.h>


typedef struct {
    int ngay;
    int thang;
    int nam;
} NgaySinh;

typedef struct {
    char soNha[50];
    char phuong[50];
    char quan[50];
} DiaChi;

typedef struct {
    char maSV[20];
    char hoTen[50];
    NgaySinh ngaySinh;
    DiaChi diaChi;
    char dienThoai[15];
} SinhVien;


struct Menu;



void nhap1SV(SinhVien *sv) {
    getchar();
    printf("Ma SV: ");
    fgets(sv->maSV, 20, stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = 0;

    printf("Ho ten: ");
    fgets(sv->hoTen, 50, stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = 0;

    printf("Ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Dia chi - so nha: ");
    fgets(sv->diaChi.soNha, 50, stdin);
    sv->diaChi.soNha[strcspn(sv->diaChi.soNha, "\n")] = 0;

    printf("Dia chi - phuong: ");
    fgets(sv->diaChi.phuong, 50, stdin);
    sv->diaChi.phuong[strcspn(sv->diaChi.phuong, "\n")] = 0;

    printf("Dia chi - quan: ");
    fgets(sv->diaChi.quan, 50, stdin);
    sv->diaChi.quan[strcspn(sv->diaChi.quan, "\n")] = 0;

    printf("Dien thoai: ");
    fgets(sv->dienThoai, 15, stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = 0;
}

void inTieuDe() {
    printf("------------------------------------------------------------------------------------------------------------------\n");
    printf("| %-10s | %-20s | %-12s | %-30s | %-12s |\n",
           "Ma SV", "Ho Ten", "Ngay Sinh", "Dia Chi", "SDT");
    printf("------------------------------------------------------------------------------------------------------------------\n");
}

void in1SV(SinhVien sv) {
    char fullDC[100];
    sprintf(fullDC, "%s, %s, %s", sv.diaChi.soNha, sv.diaChi.phuong, sv.diaChi.quan);

    printf("| %-10s | %-20s | %02d/%02d/%04d   | %-30s | %-12s |\n",
           sv.maSV, sv.hoTen,
           sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam,
           fullDC, sv.dienThoai);
}

int timTheoMa(SinhVien ds[], int n, char *ma) {
    for (int i = 0; i < n; i++)
        if (strcmp(ds[i].maSV, ma) == 0)
            return i;
    return -1;
}




typedef struct Menu {
    SinhVien ds[100];
    int n;

    void (*them)(struct Menu *);
    void (*xuat)(struct Menu *);
    void (*sua)(struct Menu *);
    void (*xoa)(struct Menu *);
    void (*tim)(struct Menu *);
} Menu;



void fnThem(Menu *m) {
    printf("\n--- Them sinh vien ---\n");
    nhap1SV(&m->ds[m->n]);
    m->n++;
}

void fnXuat(Menu *m) {
    if (m->n == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    inTieuDe();
    for (int i = 0; i < m->n; i++)
        in1SV(m->ds[i]);
    printf("------------------------------------------------------------------------------------------------------------------\n");
}

void fnSua(Menu *m) {
    getchar();
    char ma[20];
    printf("Nhap ma SV can sua: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timTheoMa(m->ds, m->n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }
    printf("Nhap thong tin moi:\n");
    nhap1SV(&m->ds[pos]);
}

void fnXoa(Menu *m) {
    getchar();
    char ma[20];
    printf("Nhap ma SV can xoa: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timTheoMa(m->ds, m->n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }
    for (int i = pos; i < m->n - 1; i++)
        m->ds[i] = m->ds[i + 1];

    m->n--;
    printf("Da xoa thanh cong!\n");
}

void fnTim(Menu *m) {
    getchar();
    char ma[20];
    printf("Nhap ma SV can tim: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timTheoMa(m->ds, m->n, ma);
    if (pos == -1) {
        printf("Khong tim thay!\n");
        return;
    }
    inTieuDe();
    in1SV(m->ds[pos]);
    printf("------------------------------------------------------------------------------------------------------------------\n");
}



void khoiTaoMenu(Menu *m) {
    m->n = 0;
    m->them = fnThem;
    m->xuat = fnXuat;
    m->sua = fnSua;
    m->xoa = fnXoa;
    m->tim = fnTim;
}


int main() {
    Menu m;
    khoiTaoMenu(&m);

    int choice;

    do {
        printf("\n-----------MENU---------\n");
        printf("1. Them sinh vien\n");
        printf("2. Xuat danh sach\n");
        printf("3. Sua sinh vien\n");
        printf("4. Xoa sinh vien\n");
        printf("5. Tim sinh vien\n");
        printf("6. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: 
				m.them(&m); 
				break;
            case 2: 
				m.xuat(&m); 
				break;
            case 3: 
				m.sua(&m); 
				break;
            case 4: 
				m.xoa(&m); 
				break;
            case 5: 
				m.tim(&m); 
				break;
            case 6: 
				printf("Thoat chuong trinh...\n"); 
				break;
            default: 
				printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

}

