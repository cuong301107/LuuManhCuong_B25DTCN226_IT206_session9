#include <iostream>   // Thư viện cho cin, cout
#include <fstream>    // Thư viện cho ifstream (làm việc với file)
#include <string>     // Thư viện cho kiểu string
#include <sstream>    // Thư viện cho stringstream (tách chuỗi)

using namespace std;

// Hàm xử lý 1 file lớp bất kỳ
void xuLyFileLop(const string& tenFile) {
    // 1. Khai báo đối tượng ifstream để đọc file văn bản
    ifstream fin(tenFile);

    // 2. Kiểm tra xem việc mở file có thành công không
    if (!fin.is_open()) {
        cout << "Khong the mo file: " << tenFile << endl;
        cout << "Kiem tra lai ten file hoac duong dan!" << endl;
        return; // Thoát khỏi hàm nếu mở file thất bại
    }

    cout << "==============================" << endl;
    cout << "Dang doc du lieu tu file: " << tenFile << endl;
    cout << "==============================" << endl;

    string dong;       // Biến lưu từng dòng đọc được từ file
    int soDong = 0;    // Đếm số dòng (số học sinh)
    double tongDiem = 0.0; // Cộng dồn điểm để tính trung bình

    // 3. Đọc file theo từng dòng cho đến khi hết file
    while (getline(fin, dong)) {
        // Nếu dòng rỗng thì bỏ qua, tránh lỗi khi xử lý
        if (dong.empty()) {
            continue;
        }

        // 4. Dùng stringstream để tách các phần trong dòng
        //    Ví dụ: "Nguyen Van A, 2006, 8.5"
        stringstream ss(dong);

        string hoTen;
        string namSinhStr;
        string diemStr;

        // 5. Dùng getline với dấu phẩy ',' làm delimiter
        //    để tách các trường dữ liệu
        getline(ss, hoTen, ',');      // Lấy họ tên đến dấu phẩy thứ nhất
        getline(ss, namSinhStr, ','); // Lấy năm sinh đến dấu phẩy thứ hai
        getline(ss, diemStr, ',');    // Lấy điểm đến hết dòng

        // 6. Xử lý bỏ khoảng trắng thừa ở đầu mỗi chuỗi (nếu có)
        auto xoaKhoangTrangDau = [](string& s) {
            while (!s.empty() && (s[0] == ' ' || s[0] == '\t')) {
                s.erase(s.begin());
            }
        };

        xoaKhoangTrangDau(hoTen);
        xoaKhoangTrangDau(namSinhStr);
        xoaKhoangTrangDau(diemStr);

        // 7. Chuyển năm sinh và điểm từ string sang số
        int namSinh = 0;
        double diem = 0.0;

        // stoi: string -> int, stod: string -> double
        try {
            namSinh = stoi(namSinhStr);
            diem = stod(diemStr);
        } catch (...) {
            // Nếu chuyển đổi thất bại, báo lỗi và bỏ qua dòng này
            cout << "Loi dinh dang du lieu o dong: " << dong << endl;
            continue;
        }

        // 8. In thông tin từng học sinh ra màn hình
        cout << "Ho ten: " << hoTen
             << " | Nam sinh: " << namSinh
             << " | Diem: " << diem << endl;

        // 9. Cập nhật số lượng học sinh và tổng điểm
        soDong++;
        tongDiem += diem;
    }

    // 10. Sau khi đọc xong file, tính điểm trung bình (nếu có dữ liệu)
    if (soDong > 0) {
        double diemTB = tongDiem / soDong;
        cout << "------------------------------" << endl;
        cout << "So hoc sinh trong lop: " << soDong << endl;
        cout << "Diem trung binh cua lop: " << diemTB << endl;
    } else {
        cout << "File khong co du lieu hop le!" << endl;
    }

    // 11. Đóng file sau khi sử dụng xong (tốt cho quản lý tài nguyên)
    fin.close();
}

int main() {
    // 1. Cho phep nguoi dung nhap ten file can doc
    cout << "Nhap ten file can doc (vd: classA.txt): ";
    string tenFileNguoiDung;
    getline(cin, tenFileNguoiDung);

    // 2. Gọi hàm xử lý file với tên file người dùng nhập
    xuLyFileLop(tenFileNguoiDung);

    // 3. Neu muon xu ly nhieu file lien tiep, co the lap lai
    //    Hoac tu dong goi xuLyFileLop("classA.txt");
    //                       xuLyFileLop("classB.txt");
    //                       xuLyFileLop("classC.txt");
    //    tuy theo yeu cau bai tap.

    return 0;
}