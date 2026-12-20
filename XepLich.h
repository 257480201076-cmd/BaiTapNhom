#ifndef XEPLICH_H
#define XEPLICH_H
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <limits>
#include "PhongHoc.h"
#include "LopHocPhan.h"
#include "GiangVien_TietHoc.h"
using namespace std;
// ========================================
// 1. LOP LUU KET QUA XEP LICH
// ========================================
struct LichHoc {
    const LopHocPhan* lop;
    const PhongHoc* phong;
    TietHoc tiet;
    LichHoc(const LopHocPhan* l,
            const PhongHoc* p,
            const TietHoc& t)
        : lop(l), phong(p), tiet(t) {}
};
inline bool kiemTraTrungPhong(
    const vector<LichHoc>& lich,
    const string& maPhong,
    const TietHoc& tiet)
{
    for (const auto& x : lich) {
        if (x.phong->getMaPhong() == maPhong
            && x.tiet == tiet) {
            return true;
        }
    }
    return false;
}
inline bool kiemTraTrungGV(
    const vector<LichHoc>& lich,
    const string& maGV,
    const TietHoc& tiet)
{
    for (const auto& x : lich) {
        if (x.lop->getMaGV() == maGV
            && x.tiet == tiet) {
            return true;
        }
    }
    return false;
}
class XepLich {
public:
    virtual void xepLich(
        const vector<unique_ptr<LopHocPhan>>& dsLop,
        const vector<unique_ptr<PhongHoc>>& dsPhong,
        vector<LichHoc>& lich
    ) = 0;
    virtual ~XepLich() {}
};
class UuTienPhong : public XepLich {
public:
    void xepLich(
        const vector<unique_ptr<LopHocPhan>>& dsLop,
        const vector<unique_ptr<PhongHoc>>& dsPhong,
        vector<LichHoc>& lich
    ) override {
        lich.clear();
        for (const auto& lop : dsLop) {
            const PhongHoc* phongTotNhat = nullptr;
            TietHoc tietTotNhat;
            int minDu = numeric_limits<int>::max();
            for (const auto& phong : dsPhong) {
                // Kiem tra suc chua va loai phong
                if (!lop->kiemTraXep(*phong))
                    continue;
                for (const auto& tiet : lop->getDsTiet()) {
                    if (kiemTraTrungPhong(
                        lich,
                        phong->getMaPhong(),
                        tiet))
                        continue;
                    if (kiemTraTrungGV(
                        lich,
                        lop->getMaGV(),
                        tiet))
                        continue;
                    // Tinh so cho ngoi con thua
                    int du = phong->sucChua()
                           - lop->getSoSV();
                    // Chon phong it cho thua nhat
                    if (du < minDu) {
                        minDu = du;
                        phongTotNhat = phong.get();
                        tietTotNhat = tiet;
                    }
                }
            }
            if (phongTotNhat != nullptr) {
                lich.emplace_back(
                    lop.get(),
                    phongTotNhat,
                    tietTotNhat
                );
            }
            else {
                cout << "Khong xep duoc lop: "
                     << lop->getMaLop() << endl;
            }
        }
    }
};
class UuTienGiangVien : public XepLich {
public:
    void xepLich(
        const vector<unique_ptr<LopHocPhan>>& dsLop,
        const vector<unique_ptr<PhongHoc>>& dsPhong,
        vector<LichHoc>& lich
    ) override {
        lich.clear();
        for (const auto& lop : dsLop) {
            bool daXep = false;
            // Uu tien tiet hoc kha dung cua giang vien
            for (const auto& tiet : lop->getDsTiet()) {
                if (kiemTraTrungGV(
                    lich,
                    lop->getMaGV(),
                    tiet))
                    continue;
                const PhongHoc* phongTotNhat = nullptr;
                int minDu = numeric_limits<int>::max();
                for (const auto& phong : dsPhong) {
                    // Kiem tra phong phu hop
                    if (!lop->kiemTraXep(*phong))
                        continue;
                    // Kiem tra trung phong
                    if (kiemTraTrungPhong(
                        lich,
                        phong->getMaPhong(),
                        tiet))
                        continue;
                    int du = phong->sucChua()
                           - lop->getSoSV();
                    if (du < minDu) {
                        minDu = du;
                        phongTotNhat = phong.get();
                    }
                }
                if (phongTotNhat != nullptr) {
                    lich.emplace_back(
                        lop.get(),
                        phongTotNhat,
                        tiet
                    );
                    daXep = true;
                    break;
                }
            }
            if (!daXep) {
                cout << "Khong xep duoc lop: "
                     << lop->getMaLop() << endl;
            }
        }
    }
};
inline void hienThiLich(const vector<LichHoc>& lich) {
    cout << "\n===== KET QUA XEP LICH =====\n";
    if (lich.empty()) {
        cout << "Chua co lich hoc!\n";
        return;
    }
    for (const auto& x : lich) {
        cout << "\nMa lop: "
             << x.lop->getMaLop();
        cout << "\nTen lop: "
             << x.lop->getTenLop();
        cout << "\nGiang vien: "
             << x.lop->getMaGV();
        cout << "\nPhong: "
             << x.phong->getMaPhong();
        cout << "\nThu: "
             << x.tiet.getThu();
        cout << "\nTiet: "
             << x.tiet.getTiet();
        cout << "\n-----------------------\n";
    }
}

#endif
