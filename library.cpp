#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

// ==============================
// Cấu trúc dữ liệu
// ==============================
struct Book {
    string id;
    string title;
    string author;
    int year;
    bool available;
    string borrower;
    string borrowDate;
    string returnDate;
};

// ==============================
// Hàm tiện ích ngày tháng
// ==============================
string currentDate() {
    time_t now = time(0);
    struct tm *t = localtime(&now);
    char buf[20];
    strftime(buf, sizeof(buf), "%d/%m/%Y", t);
    return string(buf);
}

int daysBetween(const string &d1, const string &d2) {
    if (d1.size() != 10 || d2.size() != 10) return 0;
    int d, m, y, d_, m_, y_;
    sscanf(d1.c_str(), "%d/%d/%d", &d, &m, &y);
    sscanf(d2.c_str(), "%d/%d/%d", &d_, &m_, &y_);
    struct tm t1 = {0, 0, 0, d, m - 1, y - 1900};
    struct tm t2 = {0, 0, 0, d_, m_ - 1, y_ - 1900};
    time_t time1 = mktime(&t1);
    time_t time2 = mktime(&t2);
    double diff = difftime(time2, time1) / (60 * 60 * 24);
    return (int)diff;
}

// ==============================
// Lưu & tải dữ liệu từ file
// ==============================
void saveToFile(const vector<Book> &books, const string &filename) {
    ofstream file(filename.c_str());
    if (!file) {
        cout << "Không thể mở file để ghi dữ liệu!\n";
        return;
    }

    for (size_t i = 0; i < books.size(); i++) {
        file << books[i].id << "|"
             << books[i].title << "|"
             << books[i].author << "|"
             << books[i].year << "|"
             << books[i].available << "|"
             << books[i].borrower << "|"
             << books[i].borrowDate << "|"
             << books[i].returnDate << "\n";
    }
    file.close();
}

void loadFromFile(vector<Book> &books, const string &filename) {
    ifstream file(filename.c_str());
    if (!file) return;

    books.clear();
    string line;
    while (getline(file, line)) {
        Book b;
        string parts[8];
        size_t pos;
        int idx = 0;
        while ((pos = line.find("|")) != string::npos && idx < 7) {
            parts[idx++] = line.substr(0, pos);
            line.erase(0, pos + 1);
        }
        parts[idx] = line;

        b.id = parts[0];
        b.title = parts[1];
        b.author = parts[2];
        b.year = atoi(parts[3].c_str());
        b.available = atoi(parts[4].c_str());
        b.borrower = parts[5];
        b.borrowDate = parts[6];
        b.returnDate = parts[7];

        books.push_back(b);
    }
    file.close();
}

// ==============================
// Các chức năng chính
// ==============================
void addBook(vector<Book> &books) {
    Book b;
    cout << "Nhập mã sách: ";
    cin >> b.id;
    cin.ignore();
    cout << "Nhập tên sách: ";
    getline(cin, b.title);
    cout << "Nhập tác giả: ";
    getline(cin, b.author);
    cout << "Năm xuất bản: ";
    cin >> b.year;
    b.available = true;
    b.borrower = "";
    b.borrowDate = "";
    b.returnDate = "";
    books.push_back(b);
    cout << "Đã thêm sách thành công!\n";
}

string getStatus(const Book &b) {
    if (b.available) return "Còn trong kho";
    int diff = daysBetween(b.returnDate, currentDate());
    if (diff < 0) return "Quá hạn";
    return "Đang mượn";
}

void displayBooks(const vector<Book> &books) {
    if (books.empty()) {
        cout << "Thư viện hiện chưa có sách nào.\n";
        return;
    }

    cout << left
         << setw(10) << "Mã"
         << setw(25) << "Tên sách"
         << setw(20) << "Tác giả"
         << setw(8)  << "Năm"
         << setw(25) << "Tình trạng"
         << setw(20) << "Người mượn"
         << setw(20) << "Ngày mượn"
         << setw(20) << "Ngày hẹn trả"
         << endl;

    cout << string(128, '-') << endl;

    for (size_t i = 0; i < books.size(); i++) {
        cout << left
             << setw(10) << books[i].id
             << setw(25) << books[i].title.substr(0, 24)
             << setw(20) << books[i].author.substr(0, 19)
             << setw(8)  << books[i].year
             << setw(25) << getStatus(books[i])
             << setw(20) << (books[i].borrower == "" ? "-" : books[i].borrower)
             << setw(15) << (books[i].borrowDate == "" ? "-" : books[i].borrowDate)
             << setw(15) << (books[i].returnDate == "" ? "-" : books[i].returnDate)
             << endl;
    }
}

void searchBook(const vector<Book> &books) {
    string keyword;
    cin.ignore();
    cout << "Nhập từ khóa (tên hoặc tác giả): ";
    getline(cin, keyword);

    bool found = false;
    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].title.find(keyword) != string::npos ||
            books[i].author.find(keyword) != string::npos) {
            if (!found) {
                cout << "\nKết quả tìm kiếm:\n";
                cout << string(60, '-') << endl;
            }
            cout << "- " << books[i].title << " (Tác giả: " << books[i].author << ")\n";
            found = true;
        }
    }
    if (!found)
        cout << "Không tìm thấy sách nào!\n";
}

void deleteBook(vector<Book> &books) {
    string id;
    cout << "Nhập mã sách cần xóa: ";
    cin >> id;

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            books.erase(books.begin() + i);
            cout << "Đã xóa sách thành công!\n";
            return;
        }
    }
    cout << "Không tìm thấy sách!\n";
}

void updateBook(vector<Book> &books) {
    string id;
    cout << "Nhập mã sách cần cập nhật: ";
    cin >> id;
    cin.ignore();

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            cout << "Tên mới (Enter để bỏ qua): ";
            string tmp;
            getline(cin, tmp);
            if (tmp != "") books[i].title = tmp;

            cout << "Tác giả mới (Enter để bỏ qua): ";
            getline(cin, tmp);
            if (tmp != "") books[i].author = tmp;

            cout << "Năm mới (0 để giữ nguyên): ";
            int y;
            cin >> y;
            if (y != 0) books[i].year = y;

            cout << "Cập nhật thành công!\n";
            return;
        }
    }
    cout << "Không tìm thấy sách!\n";
}

void borrowBook(vector<Book> &books) {
    string id;
    cout << "Nhập mã sách muốn mượn: ";
    cin >> id;
    cin.ignore();

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            if (!books[i].available) {
                cout << "Sách này đã được mượn bởi " << books[i].borrower << endl;
                return;
            }

            cout << "Nhập tên người mượn: ";
            getline(cin, books[i].borrower);

            cout << "Nhập ngày mượn (dd/mm/yyyy): ";
            getline(cin, books[i].borrowDate);

            cout << "Nhập ngày hẹn trả (dd/mm/yyyy): ";
            getline(cin, books[i].returnDate);

            books[i].available = false;

            cout << "Mượn sách thành công!\n";
            return;
        }
    }
    cout << "Không tìm thấy sách!\n";
}

void returnBook(vector<Book> &books) {
    string id;
    cout << "Nhập mã sách muốn trả: ";
    cin >> id;
    cin.ignore();

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            if (books[i].available) {
                cout << "Sách này hiện đang ở trong kho.\n";
                return;
            }

            cout << "Nhập ngày trả thực tế (dd/mm/yyyy): ";
            string actualReturnDate;
            getline(cin, actualReturnDate);

            // So sánh hạn
            int d1, m1, y1, d2, m2, y2;
            if (sscanf(books[i].returnDate.c_str(), "%d/%d/%d", &d1, &m1, &y1) == 3 &&
                sscanf(actualReturnDate.c_str(), "%d/%d/%d", &d2, &m2, &y2) == 3) {
                int totalDue = y1 * 365 + m1 * 30 + d1;
                int totalActual = y2 * 365 + m2 * 30 + d2;
                if (totalActual <= totalDue)
                    cout << "✅ Trả đúng hạn!\n";
                else
                    cout << "⚠️ Trả trễ hạn!\n";
            } else {
                cout << "Không thể kiểm tra hạn do định dạng ngày không hợp lệ.\n";
            }

            books[i].available = true;
            books[i].borrower = "";
            books[i].borrowDate = "";
            books[i].returnDate = "";

            cout << "Trả sách thành công!\n";
            return;
        }
    }

    cout << "Không tìm thấy sách!\n";
}

// ==============================
// MAIN MENU
// ==============================
int main() {
    vector<Book> books;
    string filename = "library_data.txt";
    loadFromFile(books, filename);

    int choice;
    do {
        cout << "\n======= QUẢN LÝ THƯ VIỆN =======\n";
        cout << "1. Thêm sách mới\n";
        cout << "2. Hiển thị danh sách sách\n";
        cout << "3. Tìm kiếm sách\n";
        cout << "4. Xóa sách\n";
        cout << "5. Cập nhật thông tin sách\n";
        cout << "6. Mượn sách\n";
        cout << "7. Trả sách\n";
        cout << "8. Lưu & Thoát\n";
        cout << "Chọn chức năng (1-8): ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(books); break;
            case 2: displayBooks(books); break;
            case 3: searchBook(books); break;
            case 4: deleteBook(books); break;
            case 5: updateBook(books); break;
            case 6: borrowBook(books); break;
            case 7: returnBook(books); break;
            case 8:
                saveToFile(books, filename);
                cout << "Dữ liệu đã được lưu. Tạm biệt!\n";
                break;
            default:
                cout << "Lựa chọn không hợp lệ!\n";
        }

    } while (choice != 8);

    return 0;
}
