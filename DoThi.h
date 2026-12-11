#ifndef DOTHI_H
#define DOTHI_H

#include "CongDoan.h"
#include <string>
#include <vector>

class DoThi {
private:
    std::vector<CongDoan> dsCongDoan;
    std::vector<std::vector<int> > adj;

    int timViTri(const std::string& ma) const;
    void dfsTopo(int u, std::vector<int>& trangThai,
                 std::vector<int>& thuTu, bool& coChuTrinh) const;

public:
    bool themCongDoan(const CongDoan& cd);
    bool suaCongDoan(const std::string& ma, const std::string& tenMoi,
                     int thoiLuongMoi);
    bool xoaCongDoan(const std::string& ma);

    bool themQuanHe(const std::string& maTruoc, const std::string& maSau);
    bool xoaQuanHe(const std::string& maTruoc, const std::string& maSau);

    int soCongDoan() const;
    int soQuanHe() const;
    const std::vector<CongDoan>& layDanhSach() const;
    const std::vector<std::vector<int> >& layDanhSachKe() const;

    void hienThiCongDoan() const;
    void hienThiQuanHe() const;

    bool topoKahn(std::vector<int>& thuTu) const;
    bool topoDFS(std::vector<int>& thuTu) const;
    bool coChuTrinh() const;

    bool luuFile(const std::string& tenFile) const;
    bool docFile(const std::string& tenFile);
};

#endif
