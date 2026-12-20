#ifndef PHONGHOC_H
#define PHONGHOC_H

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class LopHocPhan;

// ========================================
// 1. LOP TRUU TUONG PHONG HOC
// ========================================

class PhongHoc {
protected:
    string maPhong;
    string tenPhong;
    double dienTich;
    int soChoNgoi;
    string trangThai;

public:
    PhongHoc(string ma, string ten, double dt, int cho)
        : maPhong(ma), tenPhong(ten),
          dienTich(dt), soChoNgoi(cho),
          trangThai("Dang su dung") {}

    string getMaPhong() const {
        return maPhong;
    }

    string getTenPhong() const {
        return tenPhong;
    }

    double getDienTich() const {
        return dienTich;
    }

    int getSoChoNgoi() const {
        return soChoNgoi;
    }

    string getTrangThai() const {
        return trangThai;
    }

    void capNhatTrangThai(string tt) {
        trangThai = tt;
    }

    void capNhatTrangThai(bool tt) {
        trangThai = tt ? "Dang su dung" : "Bao tri";
    }

    virtual int sucChua() const = 0;

    virtual bool phuHopVoi(
        const LopHocPhan& lop) const = 0;

    virtual string loaiPhong() const = 0;

    virtual void xuatThongTin() const {
        cout << "\nMa phong: " << maPhong;
        cout << "\nTen phong: " << tenPhong;
        cout << "\nDien tich: " << dienTich;
        cout << "\nSo cho ngoi: " << soChoNgoi;
        cout << "\nSuc chua: " << sucChua();
        cout << "\nTrang thai: " << trangThai;
        cout << "\nLoai phong: " << loaiPhong();
    }

    virtual ~PhongHoc() {}
};

// ========================================
// 2. LOP PHONG LY THUYET
// ========================================

class PhongLyThuyet : public PhongHoc {
private:
    bool mayChieu;
    string loaiBang;

public:
    PhongLyThuyet(string ma, string ten,
                 double dt, int cho,
                 bool mc, string bang)
        : PhongHoc(ma, ten, dt, cho),
          mayChieu(mc), loaiBang(bang) {}

    int sucChua() const override {
        return soChoNgoi;
    }

    bool phuHopVoi(
        const LopHocPhan& lop) const override;

    string loaiPhong() const override {
        return "Phong ly thuyet";
    }

    void xuatThongTin() const override {
        PhongHoc::xuatThongTin();

        cout << "\nMay chieu: "
             << (mayChieu ? "Co" : "Khong");

        cout << "\nLoai bang: " << loaiBang;
    }
};

// ========================================
// 3. LOP PHONG MAY
// ========================================

class PhongMay : public PhongLyThuyet {
protected:
    int soMayTinh;
    string heDieuHanh;

public:
    PhongMay(string ma, string ten,
             double dt, int cho,
             int may, string hd)
        : PhongLyThuyet(ma, ten, dt, cho,
                        false, "Khong ap dung"),
          soMayTinh(may), heDieuHanh(hd) {}

    int sucChua() const override {
        return min(soChoNgoi, soMayTinh);
    }

    bool phuHopVoi(
        const LopHocPhan& lop) const override;

    string loaiPhong() const override {
        return "Phong may";
    }

    void xuatThongTin() const override {
        PhongHoc::xuatThongTin();

        cout << "\nSo may tinh: " << soMayTinh;
        cout << "\nHe dieu hanh: " << heDieuHanh;
    }
};

// ========================================
// 4. LOP PHONG MAY CHUYEN DUNG
// ========================================

class PhongMayChuyenDung : public PhongMay {
private:
    string phanMem;
    string mucDich;

public:
    PhongMayChuyenDung(string ma, string ten,
                       double dt, int cho,
                       int may, string hd,
                       string pm, string md)
        : PhongMay(ma, ten, dt, cho, may, hd),
          phanMem(pm), mucDich(md) {}

    int sucChua() const override {
        return PhongMay::sucChua();
    }

    string loaiPhong() const override {
        return "Phong may chuyen dung";
    }

    void xuatThongTin() const override {
        PhongMay::xuatThongTin();

        cout << "\nPhan mem: " << phanMem;
        cout << "\nMuc dich: " << mucDich;
    }
};

// ========================================
// 5. LOP PHONG THI NGHIEM
// ========================================

class PhongThiNghiem : public PhongHoc {
private:
    string loaiThiNghiem;
    int soThietBi;

public:
    PhongThiNghiem(string ma, string ten,
                  double dt, int cho,
                  string tn, int tb)
        : PhongHoc(ma, ten, dt, cho),
          loaiThiNghiem(tn), soThietBi(tb) {}

    int sucChua() const override {
        return soChoNgoi;
    }

    bool phuHopVoi(
        const LopHocPhan& lop) const override;

    string loaiPhong() const override {
        return "Phong thi nghiem";
    }

    void xuatThongTin() const override {
        PhongHoc::xuatThongTin();

        cout << "\nLoai thi nghiem: "
             << loaiThiNghiem;

        cout << "\nSo thiet bi: "
             << soThietBi;
    }
};

#endif
