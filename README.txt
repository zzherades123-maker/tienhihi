DE TAI 06 - LAP LICH CAC CONG DOAN SAN XUAT BANG DO THI CO HUONG
================================================================

1. CAC FILE TRONG PROJECT
- CongDoan.h: Cau truc luu thong tin cong doan.
- DoThi.h, DoThi.cpp: Quan ly do thi, cong doan, quan he, Kahn, DFS,
  kiem tra chu trinh va doc/ghi du lieu.
- LichSanXuat.h, LichSanXuat.cpp: Tinh ES, EF, tong thoi gian va truy vet
  mot duong gang; xuat lich ra file.
- main.cpp: Menu dieu khien chuong trinh.
- du_lieu_mau.txt: Du lieu mau de kiem thu.

2. YEU CAU BIEN DICH
Can trinh bien ho tro C++11 tro len.
Vi du:
g++ -std=c++11 main.cpp DoThi.cpp LichSanXuat.cpp -o De06

Windows (MinGW):
g++ -std=c++11 main.cpp DoThi.cpp LichSanXuat.cpp -o De06.exe

3. CHAY CHUONG TRINH
- Mo project trong Code::Blocks / Dev-C++ / Visual Studio.
- Them ca 3 file .cpp va cac file .h vao project.
- Bien dich va chay.
- Chon muc 12, nhap: du_lieu_mau.txt de doc du lieu mau.
- Chon muc 6 de xem cong doan va quan he.
- Chon muc 7 hoac 8 de xem thu tu topo.
- Chon muc 10 de tinh lich san xuat va duong gang.
- Chon muc 13 de xuat lich ra file.

& "$env:TEMP\chay_test.exe"

4. Y NGHIA CAC THUAT TOAN
- Kahn: Sap xep topo bang bac vao va queue. O(V + E).
- DFS: Sap xep topo bang DFS va 3 trang thai 0, 1, 2. O(V + E).
- Phat hien chu trinh: Gap canh den dinh dang duoc tham (trang thai 1)
  thi do thi co chu trinh.
- ES[v] = max(EF[u]) voi moi cong doan u phai hoan thanh truoc v.
  Neu khong co cong doan truoc thi ES[v] = 0.
- EF[v] = ES[v] + thoiLuong[v].
- Tong thoi gian san xuat = EF lon nhat trong cac dinh khong co canh ra.
- Duong gang duoc truy vet bang mang dinh truoc; chuong trinh in mot
  duong gang neu co nhieu duong gang cung do dai.

5. CAC LUU Y
- Moi thoi luong phai la so nguyen duong.
- Ma cong doan khong duoc trung.
- Khong cho them canh trung.
- Neu do thi co chu trinh thi khong the lap lich va khong xuat lich.
- Cac cong doan doc lap co the bat dau tai thoi diem 0.
- Cac cong doan co cung dieu kien tien quyet co the chay song song.
- File du lieu mau su dung ten cong doan tren mot dong rieng, do do ten
  cong doan co the chua khoang trang.

6. DO PHUC TAP
- Kahn: O(V + E).
- DFS: O(V + E).
- Tinh ES, EF: O(V + E).
- Truy vet mot duong gang: O(V).
- Luu/nap file: O(V + E), khong tinh chi phi I/O chi tiet.

7. PHAM VI MO RONG
De bai cho phep chon mot trong hai mo rong: tinh thoi diem muon nhat va
do du tru, hoac in mot chu trinh cu the khi phat hien loi.
Ban nay chua cai dat phan mo rong; cac chuc nang bat buoc da duoc cai dat.
