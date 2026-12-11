#ifndef LICHSANXUAT_H
#define LICHSANXUAT_H

#include "DoThi.h"
#include <vector>

struct KetQuaLich {
    std::vector<int> thuTu;
    std::vector<int> ES;
    std::vector<int> EF;
    std::vector<int> duongGang;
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
