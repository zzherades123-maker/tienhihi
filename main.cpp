#include "DoThi.h"
#include "LichSanXuat.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int nhapSoNguyen(const string& thongBao) {
    int x;
    while (true) {
        cout << thongBao;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Du lieu khong hop le. Vui long nhap so nguyen!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string nhapChuoi(const string& thongBao) {
    string s;
    cout << thongBao;
    getline(cin, s);
    return s;
}

void menu() {
    cout << "\n========== QUAN LY LICH SAN XUAT ==========\n";
    cout << "1. Them cong doan\n";
    cout << "2. Sua cong doan\n";
    cout << "3. Xoa cong doan\n";
    cout << "4. Them quan he phu thuoc\n";
    cout << "5. Xoa quan he phu thuoc\n";
    cout << "6. Hien thi cong doan va quan he\n";
    cout << "7. Sap xep topo bang Kahn\n";
    cout << "8. Sap xep topo bang DFS\n";
    cout << "9. Kiem tra chu trinh\n";
    cout << "10. Tinh lich va duong gang\n";
    cout << "11. Luu du lieu\n";
    cout << "12. Doc du lieu\n";
    cout << "13. Xuat lich ra file\n";
    cout << "0. Thoat\n";
    cout << "===========================================\n";
}

void inThuTu(const DoThi& dt, const vector<int>& thuTu) {
    const vector<CongDoan>& ds = dt.layDanhSach();
    for (int i = 0; i < (int)thuTu.size(); ++i) {
        cout << ds[thuTu[i]].ma;
        if (i + 1 < (int)thuTu.size()) cout << " -> ";
    }
    cout << "\n";
}

int main() {
    DoThi doThi;
    LichSanXuat boLich;
    KetQuaLich ketQua;
    int chon;

    do {
        menu();
        chon = nhapSoNguyen("Nhap lua chon: ");

        if (chon == 1) {
            string ma = nhapChuoi("Nhap ma cong doan: ");
            string ten = nhapChuoi("Nhap ten cong doan: ");
            int tg = nhapSoNguyen("Nhap thoi luong (so nguyen duong): ");
            if (doThi.themCongDoan(CongDoan(ma, ten, tg)))
                cout << "Them cong doan thanh cong!\n";
            else
                cout << "Them that bai: ma trung, du lieu rong hoac thoi luong khong hop le.\n";
        }
        else if (chon == 2) {
            string ma = nhapChuoi("Nhap ma cong doan can sua: ");
            string ten = nhapChuoi("Nhap ten moi: ");
            int tg = nhapSoNguyen("Nhap thoi luong moi: ");
            if (doThi.suaCongDoan(ma, ten, tg))
                cout << "Cap nhat thanh cong!\n";
            else cout << "Khong the sua. Kiem tra ma va du lieu!\n";
        }
        else if (chon == 3) {
            string ma = nhapChuoi("Nhap ma cong doan can xoa: ");
            if (doThi.xoaCongDoan(ma))
                cout << "Da xoa cong doan va cac quan he lien quan.\n";
            else cout << "Khong tim thay cong doan!\n";
        }
        else if (chon == 4) {
            string a = nhapChuoi("Nhap ma cong doan phai lam truoc: ");
            string b = nhapChuoi("Nhap ma cong doan lam sau: ");
            if (doThi.themQuanHe(a, b))
                cout << "Them quan he thanh cong: " << a << " -> " << b << "\n";
            else cout << "Them that bai: khong ton tai ma hoac canh bi trung.\n";
        }
        else if (chon == 5) {
            string a = nhapChuoi("Nhap ma cong doan truoc: ");
            string b = nhapChuoi("Nhap ma cong doan sau: ");
            if (doThi.xoaQuanHe(a, b)) cout << "Da xoa quan he!\n";
            else cout << "Khong tim thay quan he!\n";
        }
        else if (chon == 6) {
            cout << "\n--- DANH SACH CONG DOAN ---\n";
            doThi.hienThiCongDoan();
            cout << "\n--- CAC QUAN HE PHU THUOC ---\n";
            doThi.hienThiQuanHe();
        }
        else if (chon == 7) {
            vector<int> thuTu;
            if (doThi.topoKahn(thuTu)) {
                cout << "Thu tu topo bang Kahn: ";
                inThuTu(doThi, thuTu);
            } else cout << "Do thi co chu trinh, khong ton tai thu tu topo!\n";
        }
        else if (chon == 8) {
            vector<int> thuTu;
            if (doThi.topoDFS(thuTu)) {
                cout << "Thu tu topo bang DFS: ";
                inThuTu(doThi, thuTu);
            } else cout << "Do thi co chu trinh, khong ton tai thu tu topo!\n";
        }
        else if (chon == 9) {
            if (doThi.coChuTrinh()) cout << "Phat hien chu trinh trong do thi!\n";
            else cout << "Do thi khong co chu trinh.\n";
        }
        else if (chon == 10) {
            if (doThi.soCongDoan() == 0) {
                cout << "Chua co cong doan nao!\n";
            } else if (!boLich.tinhLich(doThi, ketQua)) {
                cout << "Du lieu co chu trinh. Khong the lap lich hoan chinh!\n";
            } else {
                boLich.xuatLich(doThi, ketQua);
            }
        }
        else if (chon == 11) {
            string tenFile = nhapChuoi("Nhap ten file luu (vi du: du_lieu.txt): ");
            if (doThi.luuFile(tenFile)) cout << "Luu du lieu thanh cong!\n";
            else cout << "Khong the mo file de ghi!\n";
        }
        else if (chon == 12) {
            string tenFile = nhapChuoi("Nhap ten file can doc: ");
            if (doThi.docFile(tenFile)) cout << "Doc du lieu thanh cong!\n";
            else cout << "Doc file that bai. Du lieu hien tai duoc giu nguyen.\n";
        }
        else if (chon == 13) {
            if (doThi.soCongDoan() == 0) {
                cout << "Chua co du lieu!\n";
            } else if (!boLich.tinhLich(doThi, ketQua)) {
                cout << "Do thi co chu trinh, khong the xuat lich!\n";
            } else {
                string tenFile = nhapChuoi("Nhap ten file xuat lich (vi du: lich_san_xuat.txt): ");
                if (boLich.xuatFile(doThi, ketQua, tenFile))
                    cout << "Xuat lich thanh cong!\n";
                else cout << "Khong the ghi file!\n";
            }
        }
        else if (chon == 0) {
            cout << "Ket thuc chuong trinh.\n";
        }
        else {
            cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}
