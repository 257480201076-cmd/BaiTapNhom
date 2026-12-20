#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <cmath>

#include "PhongHoc.h"
#include "LopHocPhan.h"
#include "GiangVien_TietHoc.h"
#include "XepLich.h"

using namespace std;

// ========================================
// 1. CAC HAM KIEM TRA DU LIEU NHAP
// ========================================

string nhapChuoi(string thongBao) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        if (!cin)
            exit(0);

        if (s.find_first_not_of(" \t") != string::npos)
            return s;

        cout << "Khong duoc de trong. Nhap lai!\n";
    }
}

int nhapSoNguyen(string thongBao, int min, int max) {
    string dong;
    int n;
    char thua;

    while (true) {
        cout << thongBao;
        getline(cin, dong);

        if (!cin)
            exit(0);

        stringstream ss(dong);

        if ((ss >> n) && !(ss >> thua)
            && n >= min && n <= max) {
            return n;
        }

        cout << "Du lieu khong hop le. Nhap lai!\n";
    }
}

double nhapSoThuc(string thongBao) {
    string dong;
    double n;
    char thua;

    while (true) {
        cout << thongBao;
        getline(cin, dong);

        if (!cin)
            exit(0);

        stringstream ss(dong);

        if ((ss >> n) && !(ss >> thua)
            && isfinite(n) && n > 0) {
            return n;
        }

        cout << "Du lieu khong hop le. Nhap lai!\n";
    }
}

// ========================================
// 2. LOP QUAN LY LICH
// ========================================

class QuanLyLich {
private:
    vector<unique_ptr<PhongHoc>> dsPhong;
    vector<unique_ptr<LopHocPhan>> dsLop;
    vector<GiangVien> dsGV;
    vector<LichHoc> lich;

    unique_ptr<XepLich> chienLuoc;

public:
    // Ham tao
    QuanLyLich() {
        chienLuoc.reset(new UuTienPhong());
    }

    // ====================================
    // CHUC NANG 1: THEM PHONG HOC
    // ====================================

    void themphonghoc() {
        cout << "\n===== THEM PHONG HOC =====\n";

        string ma = nhapChuoi("Nhap ma phong: ");

        // Kiem tra trung ma phong
        for (const auto& p : dsPhong) {
            if (p->getMaPhong() == ma) {
                cout << "Ma phong da ton tai!\n";
                return;
            }
        }

        string ten = nhapChuoi("Nhap ten phong: ");

        double dt = nhapSoThuc("Nhap dien tich: ");

        int cho = nhapSoNguyen(
            "Nhap so cho ngoi: ", 1, 10000);

        cout << "\n1. Phong ly thuyet";
        cout << "\n2. Phong may";
        cout << "\n3. Phong may chuyen dung";
        cout << "\n4. Phong thi nghiem\n";

        int loai = nhapSoNguyen(
            "Chon loai phong: ", 1, 4);

        switch (loai) {
        case 1: {
            bool mc = nhapSoNguyen(
                "Co may chieu (1.Co, 0.Khong): ",
                0, 1);

            string bang = nhapChuoi(
                "Nhap loai bang: ");

            dsPhong.emplace_back(
                new PhongLyThuyet(
                    ma, ten, dt, cho, mc, bang));
            break;
        }

        case 2: {
            int may = nhapSoNguyen(
                "Nhap so may tinh: ", 1, 10000);

            string hd = nhapChuoi(
                "Nhap he dieu hanh: ");

            dsPhong.emplace_back(
                new PhongMay(
                    ma, ten, dt, cho, may, hd));
            break;
        }

        case 3: {
            int may = nhapSoNguyen(
                "Nhap so may tinh: ", 1, 10000);

            string hd = nhapChuoi(
                "Nhap he dieu hanh: ");

            string pm = nhapChuoi(
                "Nhap phan mem: ");

            string md = nhapChuoi(
                "Nhap muc dich su dung: ");

            dsPhong.emplace_back(
                new PhongMayChuyenDung(
                    ma, ten, dt, cho,
                    may, hd, pm, md));
            break;
        }

        case 4: {
            string tn = nhapChuoi(
                "Nhap loai thi nghiem: ");

            int tb = nhapSoNguyen(
                "Nhap so thiet bi: ", 1, 10000);

            dsPhong.emplace_back(
                new PhongThiNghiem(
                    ma, ten, dt, cho, tn, tb));
            break;
        }
        }

        cout << "Them phong hoc thanh cong!\n";
    }

    // ====================================
    // CHUC NANG 2: THEM LOP HOC PHAN
    // ====================================

    void themlophocphan() {
        cout << "\n===== THEM LOP HOC PHAN =====\n";

        if (dsGV.empty()) {
            cout << "Can them giang vien truoc!\n";
            return;
        }

        string ma = nhapChuoi("Nhap ma lop: ");

        for (const auto& l : dsLop) {
            if (l->getMaLop() == ma) {
                cout << "Ma lop da ton tai!\n";
                return;
            }
        }

        string ten = nhapChuoi("Nhap ten lop: ");

        cout << "\nDanh sach giang vien:\n";

        for (const auto& gv : dsGV) {
            cout << gv.getMaGV() << " - "
                 << gv.getHoTen() << endl;
        }

        string maGV = nhapChuoi(
            "Nhap ma giang vien: ");

        bool tonTai = false;

        for (const auto& gv : dsGV) {
            if (gv.getMaGV() == maGV) {
                tonTai = true;
                break;
            }
        }

        if (!tonTai) {
            cout << "Giang vien khong ton tai!\n";
            return;
        }

        int ss = nhapSoNguyen(
            "Nhap si so: ", 1, 10000);

        cout << "\n1. Lop ly thuyet";
        cout << "\n2. Lop thuc hanh\n";

        int loai = nhapSoNguyen(
            "Chon loai lop: ", 1, 2);

        int n = nhapSoNguyen(
            "Nhap so tiet hoc kha dung: ", 1, 100);

        vector<TietHoc> dsTiet;

        for (int i = 0; i < n; i++) {
            cout << "\nTiet hoc thu " << i + 1 << endl;

            TietHoc t;
            t.nhapTiethoc();

            if (!cin)
                return;

            bool trung = false;

            for (const auto& x : dsTiet) {
                if (x == t) {
                    trung = true;
                    break;
                }
            }

            if (trung) {
                cout << "Tiet hoc da ton tai. Nhap lai!\n";
                i--;
            }
            else {
                dsTiet.push_back(t);
            }
        }

        if (loai == 1) {
            dsLop.emplace_back(
                new LopLyThuyet(
                    ma, ten, maGV, ss, dsTiet));
        }
        else {
            dsLop.emplace_back(
                new LopThucHanh(
                    ma, ten, maGV, ss, dsTiet));
        }

        cout << "Them lop hoc phan thanh cong!\n";
    }

    // ====================================
    // CHUC NANG 3: THEM GIANG VIEN
    // ====================================

    void themgiangvien() {
        cout << "\n===== THEM GIANG VIEN =====\n";

        GiangVien gv;
        gv.nhapGV();

        if (!cin)
            return;

        for (const auto& x : dsGV) {
            if (x.getMaGV() == gv.getMaGV()) {
                cout << "Ma giang vien da ton tai!\n";
                return;
            }
        }

        dsGV.push_back(gv);

        cout << "Them giang vien thanh cong!\n";
    }

    // ====================================
    // CHUC NANG 4: XEP LOP VAO PHONG
    // ====================================

    void xeplopvaophong() {
        cout << "\n===== XEP LICH HOC =====\n";

        if (dsPhong.empty()) {
            cout << "Chua co phong hoc!\n";
            return;
        }

        if (dsLop.empty()) {
            cout << "Chua co lop hoc phan!\n";
            return;
        }

        chienLuoc->xepLich(dsLop, dsPhong, lich);

        cout << "\nSo lop xep duoc: "
             << lich.size() << "/" << dsLop.size()
             << endl;

        hienThiLich(lich);
    }

    // ====================================
    // CHUC NANG 5: KIEM TRA XUNG DOT
    // ====================================

    void kiemtraxungdot() {
        cout << "\n===== KIEM TRA XUNG DOT =====\n";

        if (lich.empty()) {
            cout << "Chua co lich hoc!\n";
            return;
        }

        bool xungDot = false;

        for (size_t i = 0; i < lich.size(); i++) {

            // Kiem tra suc chua
            if (lich[i].lop->getSoSV() >
                lich[i].phong->sucChua()) {

                cout << "Vuot suc chua phong: "
                     << lich[i].phong->getMaPhong()
                     << endl;

                xungDot = true;
            }

            // Kiem tra loai phong va trang thai
            if (!lich[i].phong->phuHopVoi(
                    *lich[i].lop)) {

                cout << "Phong khong phu hop voi lop: "
                     << lich[i].lop->getMaLop()
                     << endl;

                xungDot = true;
            }

            for (size_t j = i + 1;
                 j < lich.size(); j++) {

                if (lich[i].tiet == lich[j].tiet) {

                    // Kiem tra trung phong
                    if (lich[i].phong->getMaPhong() ==
                        lich[j].phong->getMaPhong()) {

                        cout << "Trung phong: "
                             << lich[i].phong->getMaPhong()
                             << endl;

                        xungDot = true;
                    }

                    // Kiem tra trung giang vien
                    if (lich[i].lop->getMaGV() ==
                        lich[j].lop->getMaGV()) {

                        cout << "Trung giang vien: "
                             << lich[i].lop->getMaGV()
                             << endl;

                        xungDot = true;
                    }
                }
            }
        }

        if (!xungDot) {
            cout << "Khong phat hien xung dot!\n";
        }

        if (lich.size() < dsLop.size()) {
            cout << "Van con lop chua duoc xep lich.\n";
        }
    }

    // ====================================
    // CHUC NANG 6: XEM LICH THEO PHONG
    // ====================================

    void xemlichtheophong() {
        cout << "\n===== XEM LICH THEO PHONG =====\n";

        if (dsPhong.empty()) {
            cout << "Chua co phong hoc!\n";
            return;
        }

        for (const auto& p : dsPhong) {
            cout << p->getMaPhong() << " - "
                 << p->getTenPhong() << endl;
        }

        string ma = nhapChuoi("Nhap ma phong: ");

        bool tonTai = false;

        for (const auto& p : dsPhong) {
            if (p->getMaPhong() == ma) {
                tonTai = true;
                break;
            }
        }

        if (!tonTai) {
            cout << "Phong hoc khong ton tai!\n";
            return;
        }

        bool timThay = false;

        for (const auto& x : lich) {
            if (x.phong->getMaPhong() == ma) {

                cout << "\nMa lop: "
                     << x.lop->getMaLop();

                cout << "\nTen lop: "
                     << x.lop->getTenLop();

                cout << "\nMa giang vien: "
                     << x.lop->getMaGV() << endl;

                x.tiet.hienThi();

                cout << "-------------------\n";

                timThay = true;
            }
        }

        if (!timThay) {
            cout << "Phong nay chua co lich hoc!\n";
        }
    }

    // ====================================
    // CHUC NANG 7: XEM LICH THEO GIANG VIEN
    // ====================================

    void xemlichtheogiangvien() {
        cout << "\n===== XEM LICH GIANG VIEN =====\n";

        if (dsGV.empty()) {
            cout << "Chua co giang vien!\n";
            return;
        }

        for (const auto& gv : dsGV) {
            cout << gv.getMaGV() << " - "
                 << gv.getHoTen() << endl;
        }

        string ma = nhapChuoi(
            "Nhap ma giang vien: ");

        bool tonTai = false;

        for (const auto& gv : dsGV) {
            if (gv.getMaGV() == ma) {
                tonTai = true;
                break;
            }
        }

        if (!tonTai) {
            cout << "Giang vien khong ton tai!\n";
            return;
        }

        bool timThay = false;

        for (const auto& x : lich) {
            if (x.lop->getMaGV() == ma) {

                cout << "\nMa lop: "
                     << x.lop->getMaLop();

                cout << "\nTen lop: "
                     << x.lop->getTenLop();

                cout << "\nMa phong: "
                     << x.phong->getMaPhong() << endl;

                x.tiet.hienThi();

                cout << "-------------------\n";

                timThay = true;
            }
        }

        if (!timThay) {
            cout << "Giang vien chua co lich day!\n";
        }
    }

    // ====================================
    // CHUC NANG 8: DOI CHIEN LUOC
    // ====================================

    void doichienluoc() {
        cout << "\n===== DOI CHIEN LUOC =====\n";

        cout << "1. Uu tien phong\n";
        cout << "2. Uu tien giang vien\n";

        int chon = nhapSoNguyen(
            "Nhap lua chon: ", 1, 2);

        if (chon == 1) {
            chienLuoc.reset(new UuTienPhong());

            cout << "Da chon chien luoc uu tien phong!\n";
        }
        else {
            chienLuoc.reset(new UuTienGiangVien());

            cout << "Da chon chien luoc uu tien giang vien!\n";
        }

        cout << "Chon chuc nang 4 de xep lai lich.\n";
    }
};

// ========================================
// 3. HIEN THI MENU
// ========================================

void hienthimenu() {
    cout << "\n====================================\n";
    cout << " QUAN LY THOI KHOA BIEU VA LOP HOC PHAN\n";
    cout << "====================================\n";
    cout << "1. Them phong hoc\n";
    cout << "2. Them lop hoc phan\n";
    cout << "3. Them giang vien\n";
    cout << "4. Xep lop vao phong\n";
    cout << "5. Kiem tra xung dot\n";
    cout << "6. Xem lich theo phong\n";
    cout << "7. Xem lich theo giang vien\n";
    cout << "8. Thay doi chien luoc xep lich\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "====================================\n";
}

// ========================================
// 4. NHAP LUA CHON MENU
// ========================================

int nhapluachon() {
    return nhapSoNguyen(
        "Nhap lua chon cua ban: ", 0, 8);
}

// ========================================
// 5. HAM MAIN
// ========================================

int main() {
    QuanLyLich ql;

    int luachon;

    do {
        hienthimenu();

        luachon = nhapluachon();

        switch (luachon) {
        case 1:
            ql.themphonghoc();
            break;

        case 2:
            ql.themlophocphan();
            break;

        case 3:
            ql.themgiangvien();
            break;

        case 4:
            ql.xeplopvaophong();
            break;

        case 5:
            ql.kiemtraxungdot();
            break;

        case 6:
            ql.xemlichtheophong();
            break;

        case 7:
            ql.xemlichtheogiangvien();
            break;

        case 8:
            ql.doichienluoc();
            break;

        case 0:
            cout << "Da thoat chuong trinh!\n";
            break;
        }

    } while (luachon != 0);

    return 0;
}
int main() {
    QuanLyLich ql;
    int luachon;

    do {
        hienthimenu();
        luachon = nhapluachon();

        switch (luachon) {
        case 1:
            ql.themphonghoc();
            break;

        case 2:
            ql.themlophocphan();
            break;

        case 3:
            ql.themgiangvien();
            break;

        case 4:
            ql.xeplopvaophong();
            break;

        case 5:
            ql.kiemtraxungdot();
            break;

        case 6:
            ql.xemlichtheophong();
            break;

        case 7:
            ql.xemlichtheogiangvien();
            break;

        case 8:
            ql.doichienluoc();
            break;

        case 0:
            cout << "Da thoat chuong trinh!\n";
            break;
        }

    } while (luachon != 0);

    return 0;
}
