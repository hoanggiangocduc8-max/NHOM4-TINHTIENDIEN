#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

// Khai bao cau truc ho gia dinh
typedef struct {
    char maHo[10];
    char chuHo[50];
    int chiSoCu, chiSoMoi;
    int soKwh;
    double tienDien;
} HoGiaDinh;

// Nguong va don gia dien
int nguong[6] = {50, 100, 200, 300, 400, 1000000};
int donGia[6] = {1984, 2050, 2380, 2998, 3350, 3460};

// Ham tinh so kWh tieu thu
void tinhSoKwh(HoGiaDinh &ho) {
    ho.soKwh = ho.chiSoMoi - ho.chiSoCu;
}

// Ham tinh tien dien theo bac thang
void tinhTienDien(HoGiaDinh &ho) {
    int conLai = ho.soKwh;
    int mocTruoc = 0;
    double tien = 0;

    for (int i = 0; i < 6; i++) {
        int soDien = min(conLai, nguong[i] - mocTruoc);

        if (soDien > 0) {
            tien += soDien * donGia[i];
            conLai -= soDien;
        }

        mocTruoc = nguong[i];

        if (conLai <= 0)
            break;
    }

    // Cong thue VAT 10%
    ho.tienDien = tien * 1.1;
}

// Ham nhap thong tin ho gia dinh
void nhapHo(HoGiaDinh &ho) {
    cout << "Ma ho: ";
    cin >> ho.maHo;

    cin.ignore();

    cout << "Ten chu ho: ";
    cin.getline(ho.chuHo, 50);

    cout << "Chi so cu: ";
    cin >> ho.chiSoCu;

    cout << "Chi so moi: ";
    cin >> ho.chiSoMoi;

    if (ho.chiSoMoi < ho.chiSoCu) {
        cout << "Loi: Chi so moi phai lon hon chi so cu!\n";
        ho.soKwh = 0;
        ho.tienDien = 0;
        return;
    }

    tinhSoKwh(ho);
    tinhTienDien(ho);
}

// Ham xuat thong tin
void xuatHo(HoGiaDinh ho) {
    cout << "\nMa ho: " << ho.maHo;
    cout << "\nChu ho: " << ho.chuHo;
    cout << "\nChi so cu: " << ho.chiSoCu;
    cout << "\nChi so moi: " << ho.chiSoMoi;
    cout << "\nSo kWh tieu thu: " << ho.soKwh;
    cout << "\nTien dien (da VAT): "
         << fixed << setprecision(0) << ho.tienDien << " VND\n";
}

int main() {
    HoGiaDinh ho;

    cout << "===== CHUONG TRINH TINH TIEN DIEN =====\n";

    nhapHo(ho);

    xuatHo(ho);

    return 0;
}
