#ifndef LICHSANXUAT_H
#define LICHSANXUAT_H

#include "DoThi.h"
#include <vector>
using namespace std;
struct KetQuaLich {
    vector<int> thuTu;
    vector<int> ES;
    vector<int> EF;
    vector<int> duongGang;
    vector<int> LS;      // Thoi diem bat dau muon nhat
    vector<int> LF;      // Thoi diem ket thuc muon nhat
    vector<int> duTru;
    int tongThoiGian;
};

class LichSanXuat {
public:
    bool tinhLich(const DoThi& doThi, KetQuaLich& kq) const;
    void xuatLich(const DoThi& doThi, const KetQuaLich& kq) const;
    bool xuatFile(const DoThi& doThi, const KetQuaLich& kq,
                  const std::string& tenFile) const;
};

#endif
