#include "DoThi.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <algorithm>
#include <iomanip>

using namespace std;

int DoThi::timViTri(const string& ma) const {
    for (int i = 0; i < (int)dsCongDoan.size(); ++i) {
        if (dsCongDoan[i].ma == ma) return i;
    }
    return -1;
}

bool DoThi::themCongDoan(const CongDoan& cd) {
    if (cd.ma.empty() || cd.ten.empty() || cd.thoiLuong <= 0) return false;
    if (timViTri(cd.ma) != -1) return false;
    dsCongDoan.push_back(cd);
    adj.push_back(vector<int>());
    return true;
}

bool DoThi::suaCongDoan(const string& ma, const string& tenMoi,
                        int thoiLuongMoi) {
    int i = timViTri(ma);
    if (i == -1 || tenMoi.empty() || thoiLuongMoi <= 0) return false;
    dsCongDoan[i].ten = tenMoi;
    dsCongDoan[i].thoiLuong = thoiLuongMoi;
    return true;
}

bool DoThi::xoaCongDoan(const string& ma) {
    int viTri = timViTri(ma);
    if (viTri == -1) return false;

    dsCongDoan.erase(dsCongDoan.begin() + viTri);
    adj.erase(adj.begin() + viTri);

    for (int i = 0; i < (int)adj.size(); ++i) {
        vector<int> moi;
        for (int j = 0; j < (int)adj[i].size(); ++j) {
            int v = adj[i][j];
            if (v == viTri) continue;
            if (v > viTri) --v;
            moi.push_back(v);
        }
        adj[i] = moi;
    }
    return true;
}

bool DoThi::themQuanHe(const string& maTruoc, const string& maSau) {
    int u = timViTri(maTruoc);
    int v = timViTri(maSau);
    if (u == -1 || v == -1 || u ==     v) return false;

    for (int x : adj[u]) {
        if (x == v) return false; // Khong them canh trung
    }
    adj[u].push_back(v);
    return true;
}

bool DoThi::xoaQuanHe(const string& maTruoc, const string& maSau) {
    int u = timViTri(maTruoc);
    int v = timViTri(maSau);
    if (u == -1 || v == -1) return false;

    for (int i = 0; i < (int)adj[u].size(); ++i) {
        if (adj[u][i] == v) {
            adj[u].erase(adj[u].begin() + i);
            return true;
        }
    }
    return false;
}

int DoThi::soCongDoan() const { return (int)dsCongDoan.size(); }

int DoThi::soQuanHe() const {
    int dem = 0;
    for (const auto& ds : adj) dem += (int)ds.size();
    return dem;
}

const vector<CongDoan>& DoThi::layDanhSach() const { return dsCongDoan; }
const vector<vector<int> >& DoThi::layDanhSachKe() const { return adj; }

void DoThi::hienThiCongDoan() const {
    if (dsCongDoan.empty()) {
        cout << "Danh sach cong doan dang rong.\n";
        return;
    }
    cout << left << setw(12) << "Ma" << setw(32) << "Ten cong doan"
         << "Thoi luong\n";
    cout << string(58, '-') << "\n";
    for (const auto& cd : dsCongDoan) {
        cout << left << setw(12) << cd.ma << setw(32) << cd.ten
             << cd.thoiLuong << "\n";
    }
}

void DoThi::hienThiQuanHe() const {
    bool co = false;
    for (int u = 0; u < (int)adj.size(); ++u) {
        for (int v : adj[u]) {
            cout << dsCongDoan[u].ma << " -> " << dsCongDoan[v].ma << "\n";
            co = true;
        }
    }
    if (!co) cout << "Chua co quan he phu thuoc nao.\n";
}

bool DoThi::topoKahn(vector<int>& thuTu) const {
    thuTu.clear();
    int n = soCongDoan();
    vector<int> bacVao(n, 0);

    for (int u = 0; u < n; ++u)
        for (int v : adj[u]) ++bacVao[v];

    queue<int> q;
    for (int i = 0; i < n; ++i)
        if (bacVao[i] == 0) q.push(i);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        thuTu.push_back(u);

        for (int v : adj[u]) {
            --bacVao[v];
            if (bacVao[v] == 0) q.push(v);
        }
    }
    if ((int)thuTu.size() != n) {
        thuTu.clear();
        return false;
    }
    return true;
}

void DoThi::dfsTopo(int u, vector<int>& trangThai,
                    vector<int>& thuTu, bool& coCT) const {
    trangThai[u] = 1;
    for (int v : adj[u]) {
        if (trangThai[v] == 1) {
            coCT = true;
        }
        if (trangThai[v] == 0) {
            dfsTopo(v, trangThai, thuTu, coCT);
            if (coCT) return;
        }
    }
    trangThai[u] = 2;
    thuTu.push_back(u);
}

bool DoThi::topoDFS(vector<int>& thuTu) const {
    thuTu.clear();
    int n = soCongDoan();
    vector<int> trangThai(n, 0);
    bool coCT = false;

    for (int i = 0; i < n; ++i) {
        if (trangThai[i] == 0)
            dfsTopo(i, trangThai, thuTu, coCT);
    }

    if (coCT) {
        thuTu.clear();
        return false;
    }
    reverse(thuTu.begin(), thuTu.end());
    return true;
}

bool DoThi::coChuTrinh() const {
    vector<int> thuTu;
    return !topoDFS(thuTu);
}

bool DoThi::luuFile(const string& tenFile) const {
    ofstream out(tenFile.c_str());
    if (!out) return false;

    out << dsCongDoan.size() << "\n";
    for (const auto& cd : dsCongDoan)
        out << cd.ma << "\n" << cd.ten << "\n" << cd.thoiLuong << "\n";

    out << soQuanHe() << "\n";
    for (int u = 0; u < (int)adj.size(); ++u)
        for (int v : adj[u])
            out << dsCongDoan[u].ma << " " << dsCongDoan[v].ma << "\n";

    return true;
}

bool DoThi::docFile(const string& tenFile) {
    ifstream in(tenFile.c_str());
    if (!in) return false;

    int n;
    if (!(in >> n) || n < 0) return false;
    in.ignore(10000, '\n');

    DoThi tam;
    for (int i = 0; i < n; ++i) {
        string ma, ten;
        int thoiLuong;
        if (!getline(in, ma) || !getline(in, ten) || !(in >> thoiLuong))
            return false;
        in.ignore(10000, '\n');
        if (!tam.themCongDoan(CongDoan(ma, ten, thoiLuong)))
            return false;
    }

    int m;
    if (!(in >> m) || m < 0) return false;
    for (int i = 0; i < m; ++i) {
        string a, b;
        if (!(in >> a >> b)) return false;
        if (!tam.themQuanHe(a, b)) return false;
    }

    *this = tam;
    return true;
}
