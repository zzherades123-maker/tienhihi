#ifndef CONGDOAN_H
#define CONGDOAN_H

#include <string>
#include <vector>

struct CongDoan {
    std::string ma;
    std::string ten;
    int thoiLuong;

    CongDoan() : thoiLuong(0) {}
    CongDoan(const std::string& ma, const std::string& ten, int thoiLuong)
        : ma(ma), ten(ten), thoiLuong(thoiLuong) {}
};

#endif
