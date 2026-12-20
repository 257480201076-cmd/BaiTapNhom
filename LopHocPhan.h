#ifndef LOPHOCPHAN_H
#define LOPHOCPHAN_H

#include <iostream>
#include <string>
#include <vector>

#include "GiangVien_TietHoc.h"
#include "PhongHoc.h"

using namespace std;

// ========================================
// 1. LOP TRUU TUONG LOP HOC PHAN
// ========================================

class LopHocPhan {
protected:
    string maLop;
    string tenLop;
    string maGV;
    int siSo;
    vector<TietHoc> dsTiet;

public:
    // Ham tao
    LopHocPhan(string ma, string ten, string gv,
               int ss, const vector<TietHoc>& dt)
        : maLop(ma), tenLop(ten), maGV(gv),
          siSo(ss), dsTiet(dt) {}

    // Cac ham lay thong tin
    string getMaLop() const {
        return maLop;
    }

    string getTenLop() const {
        return tenLop;
    }

    string getMaGV() const {
        return maGV;
    }

    int getSoSV() const {
        return siSo;
    }

    const vector<TietHoc>& getDsTiet() const {
        return dsTiet;
    }

    // Ham ao thuan tuy
    virtual bool thucHanh() const = 0;

    virtual string loaiLop() const = 0;

    // Template Method: kiem tra xep lich
    bool kiemTraXep(const PhongHoc& phong) const {

        // Kiem tra suc chua
        if (siSo <= 0 || siSo > phong.sucChua())
            return false;

        // Kiem tra loai phong va trang thai
        if (!phong.phuHopVoi(*this))
            return false;

        return true;
    }

    // Hien thi thong tin lop hoc phan
    virtual void hienthi() const {
        cout << "\nMa lop: " << maLop;
        cout << "\nTen lop: " << tenLop;
        cout << "\nMa giang vien: " << maGV;
        cout << "\nSi so: " << siSo;
        cout << "\nLoai lop: " << loaiLop();

        cout << "\nDanh sach tiet hoc kha dung:\n";

        for (const auto& t : dsTiet) {
            t.hienThi();
        }
    }

    // Ham huy ao
    virtual ~LopHocPhan() {}
};

// ========================================
// 2. LOP HOC PHAN LY THUYET
// ========================================

class LopLyThuyet : public LopHocPhan {
public:
    LopLyThuyet(string ma, string ten, string gv,
                int ss, const vector<TietHoc>& dt)
        : LopHocPhan(ma, ten, gv, ss, dt) {}

    bool thucHanh() const override {
        return false;
    }

    string loaiLop() const override {
        return "Lop ly thuyet";
    }
};

// ========================================
// 3. LOP HOC PHAN THUC HANH
// ========================================

class LopThucHanh : public LopLyThuyet {
public:
    LopThucHanh(string ma, string ten, string gv,
                int ss, const vector<TietHoc>& dt)
        : LopLyThuyet(ma, ten, gv, ss, dt) {}

    bool thucHanh() const override {
        return true;
    }

    string loaiLop() const override {
        return "Lop thuc hanh";
    }
};

// ========================================
// 4. KIEM TRA LOAI PHONG PHU HOP
// ========================================

// Phong ly thuyet chi nhan lop ly thuyet
inline bool PhongLyThuyet::phuHopVoi(
    const LopHocPhan& lop) const {

    return trangThai == "Dang su dung"
           && !lop.thucHanh();
}

// Phong may chi nhan lop thuc hanh
inline bool PhongMay::phuHopVoi(
    const LopHocPhan& lop) const {

    return trangThai == "Dang su dung"
           && lop.thucHanh();
}

// Phong thi nghiem chi nhan lop thuc hanh
inline bool PhongThiNghiem::phuHopVoi(
    const LopHocPhan& lop) const {

    return trangThai == "Dang su dung"
           && lop.thucHanh();
}

#endif
