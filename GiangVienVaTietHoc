#ifndef GIANGVIEN_TIETHOC_H
#define GIANGVIEN_TIETHOC_H

#include <iostream>
#include <string>
#include <sstream>
using namespace std;

// ===================================
// 1. LOP GIANG VIEN
// ===================================

class GiangVien {
private:
    string maGV, hoTen, boMon;

public:
    void nhapGV() {
        do {
            cout << "Nhap ma giang vien: ";
            getline(cin, maGV);

            if (maGV.find_first_not_of(" \t") != string::npos)
                break;

            cout << "Ma giang vien khong duoc rong!\n";
        } while (cin);

        do {
            cout << "Nhap ho ten giang vien: ";
            getline(cin, hoTen);

            if (hoTen.find_first_not_of(" \t") != string::npos)
                break;

            cout << "Ho ten khong duoc rong!\n";
        } while (cin);

        do {
            cout << "Nhap bo mon: ";
            getline(cin, boMon);

            if (boMon.find_first_not_of(" \t") != string::npos)
                break;

            cout << "Bo mon khong duoc rong!\n";
        } while (cin);
    }

    string getMaGV() const {
        return maGV;
    }

    string getHoTen() const {
        return hoTen;
    }

    string getBoMon() const {
        return boMon;
    }

    void hienThi() const {
        cout << "Ma giang vien: " << maGV << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "Bo mon: " << boMon << endl;
    }
};

// ===================================
// 2. LOP TIET HOC
// ===================================

class TietHoc {
private:
    int thu, tiet;

public:
    // Ham tao
    TietHoc(int th = 2, int t = 1)
        : thu(th), tiet(t) {}

    // Nhap thong tin tiet hoc
    void nhapTiethoc() {
        string dong;
        char thua;
        int giaTri;

        while (true) {
            cout << "Nhap thu (2-7): ";

            if (!getline(cin, dong))
                return;

            stringstream ss(dong);

            if ((ss >> giaTri) &&
                !(ss >> thua) &&
                giaTri >= 2 && giaTri <= 7) {
                thu = giaTri;
                break;
            }

            cout << "Thu khong hop le. Nhap lai!\n";
        }

        while (true) {
            cout << "Nhap tiet hoc: ";

            if (!getline(cin, dong))
                return;

            stringstream ss(dong);

            if ((ss >> giaTri) &&
                !(ss >> thua) &&
                giaTri >= 1) {
                tiet = giaTri;
                break;
            }

            cout << "Tiet hoc khong hop le. Nhap lai!\n";
        }
    }

    int getThu() const {
        return thu;
    }

    int getTiet() const {
        return tiet;
    }

    // Kiem tra hai tiet hoc trung nhau
    bool operator==(const TietHoc& t) const {
        return thu == t.thu && tiet == t.tiet;
    }

    // So sanh thu tu hai tiet hoc
    bool operator<(const TietHoc& t) const {
        if (thu < t.thu)
            return true;

        if (thu == t.thu && tiet < t.tiet)
            return true;

        return false;
    }

    void hienThi() const {
        cout << "Thu " << thu
             << ", tiet " << tiet << endl;
    }
};

#endif
