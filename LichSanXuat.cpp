#include "LichSanXuat.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

bool LichSanXuat::tinhLich(const DoThi& doThi, KetQuaLich& kq) const {
    kq = KetQuaLich();
    if (!doThi.topoKahn(kq.thuTu)) return false;

    const vector<CongDoan>& ds = doThi.layDanhSach();
    const vector<vector<int> >& adj = doThi.layDanhSachKe();
    int n = (int)ds.size();

    kq.ES.assign(n, 0);
    kq.EF.assign(n, 0);
    vector<int> dinhTruoc(n, -1);

    // Tinh thoi diem som nhat theo thu tu topo.
    for (int u : kq.thuTu) {
        kq.EF[u] = kq.ES[u] + ds[u].thoiLuong;
        for (int v : adj[u]) {
            if (kq.EF[u] > kq.ES[v]) {
                kq.ES[v] = kq.EF[u];
                dinhTruoc[v] = u;
            }
        }
    }

    // Tim cong doan ket thuc co EF lon nhat.
    int cuoi = -1;
    int maxTime = 0;
    for (int i = 0; i < n; ++i) {
        if (adj[i].empty() && (cuoi == -1 || kq.EF[i] > maxTime)) {
            cuoi = i;
            maxTime = kq.EF[i];
        }
    }
    kq.tongThoiGian = maxTime;

    // Truy vet mot duong gang.
    while (cuoi != -1) {
        kq.duongGang.push_back(cuoi);
        cuoi = dinhTruoc[cuoi];
    }
    reverse(kq.duongGang.begin(), kq.duongGang.end());
    return true;
}

void LichSanXuat::xuatLich(const DoThi& doThi, const KetQuaLich& kq) const {
    const vector<CongDoan>& ds = doThi.layDanhSach();
    cout << "\n===== LICH SAN XUAT SOM NHAT =====\n";
    cout << left << setw(12) << "Ma" << setw(28) << "Ten cong doan"
         << setw(14) << "Thoi luong" << setw(12) << "Bat dau"
         << "Ket thuc\n";
    cout << string(80, '-') << "\n";

    for (int u : kq.thuTu) {
        cout << left << setw(12) << ds[u].ma << setw(28) << ds[u].ten
             << setw(14) << ds[u].thoiLuong << setw(12) << kq.ES[u]
             << kq.EF[u] << "\n";
    }

    cout << "\nTong thoi gian hoan thanh san pham: "
         << kq.tongThoiGian << "\n";
    cout << "Mot duong gang: ";
    for (int i = 0; i < (int)kq.duongGang.size(); ++i) {
        cout << ds[kq.duongGang[i]].ma;
        if (i + 1 < (int)kq.duongGang.size()) cout << " -> ";
    }
    cout << "\n";
}

bool LichSanXuat::xuatFile(const DoThi& doThi, const KetQuaLich& kq,
                           const string& tenFile) const {
    ofstream out(tenFile.c_str());
    if (!out) return false;

    const vector<CongDoan>& ds = doThi.layDanhSach();
    out << "LICH SAN XUAT SOM NHAT\n";
    out << "Ma\tTen\tThoiLuong\tBatDau\tKetThuc\n";
    for (int u : kq.thuTu) {
        out << ds[u].ma << "\t" << ds[u].ten << "\t"
            << ds[u].thoiLuong << "\t" << kq.ES[u] << "\t"
            << kq.EF[u] << "\n";
    }
    out << "Tong thoi gian: " << kq.tongThoiGian << "\n";
    out << "Mot duong gang: ";
    for (int i = 0; i < (int)kq.duongGang.size(); ++i) {
        out << ds[kq.duongGang[i]].ma;
        if (i + 1 < (int)kq.duongGang.size()) out << " -> ";
    }
    out << "\n";
    return true;
}
