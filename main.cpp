#include<iostream>
#include<string>
#include<sstream>
using namespace std;

void hienthimenu(){
  cout << "\n===== QUAN LY THOI GIAN BIEU =====\n";
  cout << "1.Them phong hoc\n";
  cout << "2.Them lop hoc phan\n";
  cout << "3.Them giang vien\n";
  cout << "4.Xep lop vao phong\n";
  cout << "5.Kiem tra xung dot\n";
  cout << "6.Xep thoi khoa bieu theo phong\n";
  cout << "7.Xep thoi khoa bieu theo giang vien\n";
  cout << "8.Doi chien luoc xep lich\n";
  cout << "0.Thoat\n";
  cout << "Nhap lua chon: ";
}
int nhapluachon(){
  string dong;
  int luachon;
  char kytuthua;

  while(true){
    if(!getline(cin, dong)){
        return 0;
    }
    stringstream ss(dong);
    if ((ss >> luachon) && !(ss >> kytuthua) && luachon >=0 && luachon <=8){
    return luachon;
    }
    cout << "Nhap sai! Vui long nhap lai:";
  }
}
void themphonghoc(){
  cout << "Them phong hoc\n";
}
void themlophocphan(){
  cout << "Them lop hoc phan\n";
}
void themgiangvien(){
  cout <<"Them giang vien\n";
}
void xeplopvaophong(){
  cout <<"Xep lop vao phong\n";
}
void kiemtraxungdot(){
  cout <<"Kiem tra xung dot\n";
}
void xemlichtheophong(){
  cout <<"Xem lich theo phong\n";
}
void xemlichtheogiangvien(){
  cout <<"Xem lich theo giang vien\n";
}
void doichienluoc(){
  cout <<"Doi chien luoc xep lich\n";
}

int main() {
    int luachon;

    do {
        hienthimenu();
        luachon = nhapluachon();

        switch (luachon) {
            case 1:
                themphonghoc();
                break;
            case 2:
                themlophocphan();
                break;
            case 3:
                themgiangvien();
                break;
            case 4:
                xeplopvaophong();
                break;
            case 5:
                kiemtraxungdot();
                break;
            case 6:
                xemlichtheophong();
                break;
            case 7:
                xemlichtheogiangvien();
                break;
            case 8:
                doichienluoc();
                break;
            case 0:
                cout << "Thoat chuong trinh!\n";
                break;
        }

    } while (luachon != 0);

    return 0;
}
    
     
