#include <bits/stdc++.h>
using namespace std;
int giaThue[3][2] = {
    {700000, 600000},
    {1000000, 850000},
    {1200000, 1000000}
};
class HopDong {
public:
    string ma;
    string tenKH;
    string sdt;
    string bienSo;
    int loaiXe; 
    int soNgay;
    long thanhTien;
    HopDong() {
        ma = "";
        tenKH = "";
        sdt = "";
        bienSo = "";
        loaiXe = 1;
        soNgay = 1;
        thanhTien = 0;
    }
    void tinhTongTien() {
        int cot = 0;
        if (soNgay >= 3) {
            cot = 1;
        }
        thanhTien = giaThue[loaiXe - 1][cot] * soNgay;
    }
    void nhap() {
        cout << "Nhap ten khach hang: ";
        cin.ignore();
        getline(cin, tenKH);
        cout << "Nhap so dien thoai: ";
        getline(cin, sdt);
        cout << "Nhap bien so xe: ";
        getline(cin, bienSo);
        cout << "Chon loai xe (1-4 cho, 2-7 cho, 3-Ban tai): ";
        cin >> loaiXe;
        if (loaiXe < 1 || loaiXe > 3) {
            cout << "Nhap sai loai xe, tu dong chon xe 4 cho!\n";
            loaiXe = 1;
        }
        cout << "Nhap so ngay thue: ";
        cin >> soNgay;
        if (soNgay <= 0) {
            soNgay = 1;
        }
        tinhTongTien();
    }
    void xuat() {
        cout << ma << "\t| " << tenKH << "\t| " << sdt << "\t| " << bienSo << "\t| ";
        if (loaiXe == 1) cout << "4 cho\t| ";
        else if (loaiXe == 2) cout << "7 cho\t| ";
        else cout << "Ban tai\t| ";
        cout << soNgay << " ngay\t| " << thanhTien << " VND" << endl;
    }
};
class QuanLyXe {
private:
    HopDong *a; 
    int sl;
public:
    QuanLyXe() {
        a = new HopDong[100];
        sl = 0;
    }
    ~QuanLyXe() {
        delete[] a;
    }
    void xemBangGia() {
        cout << "\nBANG GIA THUE XE\n";
        cout << "Loai 1 (4 cho): Duoi 3 ngay =" <<giaThue[0][0]<< " | Tu 3 ngay = "<<giaThue[0][1]<< endl;
        cout << "Loai 2 (7 cho): Duoi 3 ngay =" <<giaThue[1][0]<< " | Tu 3 ngay = "<<giaThue[1][1]<< endl;
        cout << "Loai 3 (Ban tai): Duoi 3 ngay =" <<giaThue[2][0]<< " | Tu 3 ngay = "<<giaThue[2][1]<< endl;
    }
    int timMa(string maCanTim) {
        for (int i = 0; i < sl; i++) {
            if (a[i].ma == maCanTim) {
                return i;
            }
        }
        return -1;
    }
    void them() {
        string maMoi;
        cout << "Nhap ma hop dong: ";
        cin >> maMoi;
        if (timMa(maMoi) != -1) {
            cout << "Ma nay bi trung roi!\n";
            return;
        }
        a[sl].ma = maMoi;
        a[sl].nhap();
        sl++;
        cout << "Them xong!\n";
    }
    void sua() {
        string maSua;
        cout << "Nhap ma hop dong muon sua: ";
        cin >> maSua;
        int vt = timMa(maSua);
        if (vt == -1) {
            cout << "Khong tim thay ma hop dong nay!\n";
            return;
        }
        cout << "Nhap thong tin moi:\n";
        a[vt].nhap();
        cout << "Da sua xong!\n";
    }
    void xoa() {
        string maXoa;
        cout << "Nhap ma hop dong muon xoa: ";
        cin >> maXoa;
        int vt = timMa(maXoa);
        if (vt == -1) {
            cout << "Khong tim t hay ma hop dong!\n";
            return;
        }
        for (int i = vt; i < sl - 1; i++) {
            a[i] = a[i + 1];
        }
        sl--;
        cout << "Da xoa hop dong!\n";
    }
    void inDanhSach() {
        if (sl == 0) {
            cout << "\nChua co hop dong nao ca!\n";
            return;
        }
        cout << "\n--- DANH SACH HOP DONG ---\n";
        cout << "Ma HD\t| Ten Khach\t| SDT\t\t| Bien So\t| Loai Xe\t| Thoi Gian\t| Tong Tien\n";
        for (int i = 0; i < sl; i++) {
            a[i].xuat();
        }
    }
    void luuFile() {
        ofstream fout("hopdong.txt");
        fout << sl << endl;
        for (int i = 0; i < sl; i++) {
            fout << a[i].ma << endl;
            fout << a[i].tenKH << endl;
            fout << a[i].sdt << endl;
            fout << a[i].bienSo << endl;
            fout << a[i].loaiXe << endl;
            fout << a[i].soNgay << endl;
            fout << a[i].thanhTien << endl;
        }
        fout.close();
        cout << "Da luu file thanh cong!\n";
    }
    void docFile() {
        ifstream fin("hopdong.txt");
        if (!fin.is_open()) {
            return;
        }
        fin >> sl;
        fin.ignore();
        for (int i = 0; i < sl; i++) {
            getline(fin, a[i].ma);
            getline(fin, a[i].tenKH);
            getline(fin, a[i].sdt);
            getline(fin, a[i].bienSo);
            fin >> a[i].loaiXe;
            fin >> a[i].soNgay;
            fin >> a[i].thanhTien;
            fin.ignore();
        }
        fin.close();
    }
};
int main() {
    QuanLyXe ql;
    ql.docFile();
    int chon;
    do {
        cout << "\nMENU QUAN LY THUE XE\n";
        cout << "1. Xem bang gia\n";
        cout << "2. Xem danh sach hop dong\n";
        cout << "3. Them hop dong\n";
        cout << "4. Sua hop dong\n";
        cout << "5. Xoa hop dong\n";
        cout << "6. Luu vao file\n";
        cout << "0. Thoat\n";
        cout << "Ban chon so may: ";
        cin >> chon;

        switch (chon) {
            case 1:
                ql.xemBangGia();
                break;
            case 2:
                ql.inDanhSach();
                break;
            case 3:
                ql.them();
                break;
            case 4:
                ql.sua();
                break;
            case 5:
                ql.xoa();
                break;
            case 6:
                ql.luuFile();
                break;
            case 0:
                ql.luuFile();
                cout << "Thoat chuong trinh!\n";
                break;
            default:
                cout << "Chon sai roi, chon lai di!\n";
        }
    } while (chon != 0);

    return 0;
}