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
    
    // Mo rong: tinh thoi diem muon nhat (LS, LF) va do du tru.
    // Duyet nguoc thu tu topo: LF[u] = min(LS[v]) voi moi v sau u;
    // cong doan khong co canh ra thi LF = tong thoi gian.
    kq.LS.assign(n, 0);
    kq.LF.assign(n, 0);
    kq.duTru.assign(n, 0);
    for (int i = (int)kq.thuTu.size() - 1; i >= 0; --i) {
        int u = kq.thuTu[i];
        kq.LF[u] = kq.tongThoiGian;
        for (int v : adj[u]) {
            if (kq.LS[v] < kq.LF[u]) kq.LF[u] = kq.LS[v];
        }
        kq.LS[u] = kq.LF[u] - ds[u].thoiLuong;
        kq.duTru[u] = kq.LS[u] - kq.ES[u];
    }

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

    // Thu tu topo chi la thu tu thuc hien hop le, KHONG phai lich thoi gian.
    cout << "\nThu tu topo (Kahn): ";
    for (int i = 0; i < (int)kq.thuTu.size(); ++i) {
        cout << ds[kq.thuTu[i]].ma;
        if (i + 1 < (int)kq.thuTu.size()) cout << " -> ";
    }
    cout << "\n";

    // Lich thoi gian: sap xep theo thoi diem bat dau som nhat.
    vector<int> theoGio = kq.thuTu;
    stable_sort(theoGio.begin(), theoGio.end(),
                [&kq](int a, int b) { return kq.ES[a] < kq.ES[b]; });

    cout << "\n===== LICH SAN XUAT SOM NHAT =====\n";
    cout << left << setw(10) << "Ma" << setw(26) << "Ten cong doan"
         << setw(12) << "Thoi luong" << setw(10) << "Bat dau"
         << setw(10) << "Ket thuc" << setw(12) << "Muon nhat"
         << setw(10) << "Du tru" << "Gang\n";
    cout << string(96, '-') << "\n";

    for (int u : theoGio) {
        cout << left << setw(10) << ds[u].ma << setw(26) << ds[u].ten
             << setw(12) << ds[u].thoiLuong << setw(10) << kq.ES[u]
             << setw(10) << kq.EF[u] << setw(12) << kq.LS[u]
             << setw(10) << kq.duTru[u]
             << (kq.duTru[u] == 0 ? "*" : "") << "\n";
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
    out << "Ma\tTen\tThoiLuong\tBatDau\tKetThuc\tBatDauMuonNhat\tKetThucMuonNhat\tDuTru\n";
     vector<int> theoGio = kq.thuTu;
    stable_sort(theoGio.begin(), theoGio.end(),
                [&kq](int a, int b) { return kq.ES[a] < kq.ES[b]; });
    for (int u : theoGio) {
        out << ds[u].ma << "\t" << ds[u].ten << "\t"
            << ds[u].thoiLuong << "\t" << kq.ES[u] << "\t"
            << kq.EF[u] << "\t" << kq.LS[u] << "\t" << kq.LF[u] << "\t"
            << kq.duTru[u] << "\n";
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
