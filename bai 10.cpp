#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// =========================
// BAI 10: MENU TONG HOP CAC CHUC NANG DA LAM (BAI 8 + BAI 9)
// - Doc danh sach sinh vien tu file (dinh dang: id|name|gender|year|math|lit|eng)
// - Hien thi danh sach dang bang
// - Tinh diem trung binh ca lop
// - Them sinh vien (kiem tra trung ID)
// - Xoa sinh vien theo ID
// - Sinh 10 sinh vien gia lap de test
// - Menu lap cho den khi chon thoat
// =========================

// Cấu trúc lưu thông tin 1 sinh viên
struct Student {
    string id;
    string fullName;
    string gender;
    int birthYear{};
    double math{};
    double literature{};
    double english{};

    // Tính điểm trung bình 3 môn
    double avg() const { return (math + literature + english) / 3.0; }
};

// =========================
// NHOM HAM TIEN ICH (INPUT/OUTPUT)
// =========================

/**
 * Doc so nguyen tu stdin an toan.
 * - Neu nhap sai (chu), ham se yeu cau nhap lai.
 */
static int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        cout.flush(); // dam bao prompt hien ngay truoc khi cho nhap
        int x;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gia tri khong hop le. Vui long nhap lai.\n";
    }
}

/**
 * Doc so thuc (double) tu stdin an toan.
 * - Neu nhap sai (chu), ham se yeu cau nhap lai.
 */
static double readDouble(const string& prompt) {
    while (true) {
        cout << prompt;
        cout.flush(); // dam bao prompt hien ngay truoc khi cho nhap
        double x;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gia tri khong hop le. Vui long nhap lai.\n";
    }
}

/**
 * Doc 1 dong string (co the co khoang trang).
 * - Neu bat buoc (required=true) thi khong cho phep rong.
 */
static string readLine(const string& prompt, bool required = false) {
    while (true) {
        cout << prompt;
        cout.flush(); // dam bao prompt hien ngay truoc khi cho nhap
        string s;
        getline(cin, s);
        if (!required || !s.empty()) return s;
        cout << "Khong duoc de trong. Vui long nhap lai.\n";
    }
}

// =========================
// NHOM HAM: DOC FILE (TU BAI 8)
// =========================

/**
 * Tach 1 dong theo ky tu '|'.
 * Vi du: "A001|Nguyen Van A|M|2007|8|7|9" -> vector<string> 7 phan tu.
 */
static vector<string> splitByPipe(const string& line) {
    vector<string> parts;
    string token;
    stringstream ss(line);
    while (getline(ss, token, '|')) {
        parts.push_back(token);
    }
    return parts;
}

/**
 * Parse 1 dong du lieu thanh Student.
 * - Tra ve true neu dung dinh dang va chuyen doi kieu thanh cong.
 * - Tra ve false neu thieu cot / sai dinh dang / stod-stoi loi.
 */
static bool parseStudentLine(const string& line, Student& outStudent) {
    const vector<string> cols = splitByPipe(line);
    if (cols.size() != 7) return false;

    outStudent.id = cols[0];
    outStudent.fullName = cols[1];
    outStudent.gender = cols[2];

    try {
        outStudent.birthYear = stoi(cols[3]);
        outStudent.math = stod(cols[4]);
        outStudent.literature = stod(cols[5]);
        outStudent.english = stod(cols[6]);
    } catch (...) {
        return false;
    }

    // ID bat buoc phai co
    if (outStudent.id.empty()) return false;

    return true;
}

/**
 * Doc danh sach sinh vien tu file.
 * - Bo qua dong rong va dong comment bat dau bang '#'.
 * - Neu 1 dong loi: in canh bao va bo qua dong do.
 * - Thanh cong tra ve true, that bai (khong mo duoc file) tra ve false.
 */
static bool readStudentsFromFile(const string& filename, vector<Student>& outStudents) {
    outStudents.clear();

    ifstream fin(filename);
    if (!fin.is_open()) return false;

    string line;
    int lineNo = 0;
    while (getline(fin, line)) {
        lineNo++;
        if (line.empty()) continue;
        if (!line.empty() && line[0] == '#') continue;

        Student st;
        if (!parseStudentLine(line, st)) {
            cerr << "[WARN] Line " << lineNo << " in file '" << filename
                 << "' invalid: " << line << "\n";
            continue;
        }

        outStudents.push_back(st);
    }

    return true;
}

// =========================
// NHOM HAM: QUAN LY DANH SACH (TU BAI 9)
// =========================

/**
 * Tim vi tri (index) cua sinh vien theo ID.
 * - Tra ve index neu tim thay.
 * - Tra ve -1 neu khong tim thay.
 */
static int findStudentIndexById(const vector<Student>& students, const string& id) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

/**
 * Them sinh vien moi vao danh sach.
 * Quy tac: ID phai duy nhat.
 * - Thanh cong: push_back va tra ve true
 * - Trung ID: khong them, tra ve false va (neu co) gan thong bao loi
 */
static bool addStudent(vector<Student>& students, const Student& newStudent, string* outError = nullptr) {
    if (findStudentIndexById(students, newStudent.id) != -1) {
        if (outError) *outError = "Duplicate ID: '" + newStudent.id + "'";
        return false;
    }
    students.push_back(newStudent);
    return true;
}

/**
 * Xoa sinh vien theo ID.
 * - Co: xoa 1 sinh vien dau tien trung ID va tra ve true
 * - Khong: tra ve false
 */
static bool deleteStudentById(vector<Student>& students, const string& id) {
    const int idx = findStudentIndexById(students, id);
    if (idx == -1) return false;
    students.erase(students.begin() + idx);
    return true;
}

// =========================
// NHOM HAM: HIEN THI / TINH TOAN
// =========================

/**
 * In danh sach sinh vien dang bang de de doc.
 */
static void printStudentsTable(const vector<Student>& students) {
    cout << "\n===== DANH SACH SINH VIEN (" << students.size() << ") =====\n";

    cout << left << setw(8) << "ID" << left << setw(22) << "Full name" << left << setw(8)
         << "Gender" << right << setw(8) << "Year" << right << setw(8) << "Math" << right
         << setw(8) << "Lit" << right << setw(8) << "Eng" << right << setw(8) << "Avg" << "\n";

    cout << string(86, '-') << "\n";

    cout << fixed << setprecision(2);
    for (const auto& s : students) {
        cout << left << setw(8) << s.id << left << setw(22) << s.fullName << left << setw(8)
             << s.gender << right << setw(8) << s.birthYear << right << setw(8) << s.math
             << right << setw(8) << s.literature << right << setw(8) << s.english << right
             << setw(8) << s.avg() << "\n";
    }

    cout << "\n";
}

/**
 * Tinh diem trung binh ca lop (trung binh cong avg cua tung sinh vien).
 * Neu danh sach rong -> 0.0
 */
static double classAverage(const vector<Student>& students) {
    if (students.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& s : students) sum += s.avg();
    return sum / (double)students.size();
}

// =========================
// NHOM HAM: GHI FILE
// =========================

/**
 * Ghi danh sach sinh vien ra file theo dung dinh dang bai 8:
 *   id|full_name|gender|birth_year|math|literature|english
 * - Tra ve true neu ghi thanh cong.
 * - Tra ve false neu khong mo duoc file de ghi.
 */
static bool writeStudentsToFile(const string& filename, const vector<Student>& students) {
    ofstream fout(filename);
    if (!fout.is_open()) return false;

    // Ghi header comment de de doc (khong anh huong khi doc vi dong '#' se bi bo qua)
    fout << "# Exported students\n";
    fout << "# Format: <student_id>|<full_name>|<gender>|<birth_year>|<math>|<literature>|<english>\n";

    fout << fixed << setprecision(2);
    for (const auto& s : students) {
        fout << s.id << "|" << s.fullName << "|" << s.gender << "|" << s.birthYear << "|" << s.math
             << "|" << s.literature << "|" << s.english << "\n";
    }

    return true;
}

// =========================
// NHOM HAM: NHAP SINH VIEN TU BAN PHIM
// =========================

/**
 * Nhap thong tin 1 sinh vien tu ban phim.
 * Ghi chu: ham nay KHONG tu kiem tra trung ID (viec do de addStudent xu ly).
 */
static Student inputStudentFromKeyboard() {
    Student s;
    s.id = readLine("Nhap ID: ", true);
    s.fullName = readLine("Nhap ho ten: ", true);
    s.gender = readLine("Nhap gioi tinh (M/F): ", true);
    s.birthYear = readInt("Nhap nam sinh: ");
    s.math = readDouble("Nhap diem Toan: ");
    s.literature = readDouble("Nhap diem Van: ");
    s.english = readDouble("Nhap diem Anh: ");
    return s;
}

/**
 * Nhap N sinh vien tu ban phim.
 * - Ham se tu dong them vao danh sach va bao so luong them thanh cong.
 * - Neu trung ID: bo qua sinh vien do va bao loi.
 */
static void inputManyStudents(vector<Student>& students) {
    const int n = readInt("Nhap so luong sinh vien muon nhap: ");
    if (n <= 0) {
        cout << "So luong khong hop le.\n\n";
        return;
    }

    int added = 0;
    for (int i = 1; i <= n; i++) {
        cout << "\n--- Nhap sinh vien " << i << "/" << n << " ---\n";
        Student s = inputStudentFromKeyboard();

        string err;
        if (addStudent(students, s, &err)) {
            added++;
        } else {
            cout << "Bo qua: " << err << "\n";
        }
    }

    cout << "\nDa them thanh cong " << added << "/" << n << " sinh vien.\n\n";
}

// =========================
// NHOM HAM: SINH DU LIEU GIA LAP DE TEST
// =========================

/**
 * Sinh 10 sinh vien gia lap (fake) de test nhanh.
 * - Dam bao ID duy nhat trong tap fake nay.
 * - Ban co the chon: ghi de danh sach hien tai hoac chen them (menu se hoi).
 */
static vector<Student> generate10FakeStudents() {
    return {
        {"T001", "Nguyen Minh Quan", "M", 2007, 8.5, 7.0, 8.0},
        {"T002", "Tran Ngoc Mai", "F", 2007, 9.0, 8.5, 9.5},
        {"T003", "Le Hoang Nam", "M", 2006, 6.5, 7.0, 6.0},
        {"T004", "Pham Thi Lan", "F", 2006, 7.5, 8.0, 7.0},
        {"T005", "Vo Quoc Huy", "M", 2007, 5.5, 6.0, 6.5},
        {"T006", "Bui Thanh Thao", "F", 2007, 8.0, 7.5, 7.0},
        {"T007", "Doan Gia Kiet", "M", 2006, 9.5, 6.5, 8.5},
        {"T008", "Hoang My Linh", "F", 2006, 6.0, 9.0, 8.0},
        {"T009", "Nguyen Tuan Anh", "M", 2007, 7.0, 6.5, 7.5},
        {"T010", "Trinh Thu Ha", "F", 2007, 8.5, 8.0, 7.5},
    };
}

/**
 * Them nhieu sinh vien vao danh sach, tu dong bo qua nhung sinh vien bi trung ID.
 * - Tra ve so luong them thanh cong.
 */
static int addManyStudentsSkipDuplicates(vector<Student>& students, const vector<Student>& batch) {
    int added = 0;
    for (const auto& s : batch) {
        if (addStudent(students, s)) {
            added++;
        }
    }
    return added;
}

// =========================
// NHOM HAM: TIM KIEM
// =========================

/**
 * Chuyen string ve chu thuong (de tim kiem khong phan biet hoa/thuong).
 */
static string toLowerCopy(string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

/**
 * Tim sinh vien theo ID (chinh xac).
 * - Tra ve true neu tim thay va ghi vao outStudent.
 */
static bool findStudentById(const vector<Student>& students, const string& id, Student& outStudent) {
    const int idx = findStudentIndexById(students, id);
    if (idx == -1) return false;
    outStudent = students[idx];
    return true;
}

/**
 * Tim sinh vien theo ho ten (chua chuoi con).
 * - Tra ve danh sach cac sinh vien co ten chua keyword.
 */
static vector<Student> searchStudentsByNameContains(const vector<Student>& students, const string& keyword) {
    vector<Student> results;
    const string key = toLowerCopy(keyword);
    for (const auto& s : students) {
        if (toLowerCopy(s.fullName).find(key) != string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

// =========================
// NHOM HAM: SAP XEP
// =========================

/**
 * Sap xep danh sach sinh vien theo tieu chi.
 * 1: ID tang dan
 * 2: Ho ten A->Z
 * 3: Diem TB giam dan
 */
static void sortStudents(vector<Student>& students, int sortMode) {
    if (sortMode == 1) {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) { return a.id < b.id; });
    } else if (sortMode == 2) {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) { return a.fullName < b.fullName; });
    } else if (sortMode == 3) {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            if (a.avg() != b.avg()) return a.avg() > b.avg();
            return a.id < b.id;
        });
    }
}

// =========================
// MENU
// =========================

/**
 * In menu chinh.
 */
static void printMenu() {
    cout << "===== Student Manager =====\n\n";
    cout << "1. Nhap sinh vien\n\n";
    cout << "2. In danh sach\n\n";
    cout << "3. Ghi file\n\n";
    cout << "4. Doc file\n\n";
    cout << "5. Tim kiem\n\n";
    cout << "6. Sap xep\n\n";
    cout << "7. Them sinh vien\n\n";
    cout << "8. Xoa sinh vien\n\n";
    cout << "0. Thoat\n\n";
    cout << "===========================\n\n";
    cout.flush(); // dam bao menu hien ngay
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Student> students;

    while (true) {
        printMenu();
        const int choice = readInt("Chon chuc nang: ");

        if (choice == 0) {
            cout << "Ket thuc chuong trinh.\n";
            break;
        }

        if (choice == 1) {
            // 1. Nhap sinh vien (nhap nhieu)
            inputManyStudents(students);
        } else if (choice == 2) {
            // 2. In danh sach
            if (students.empty()) {
                cout << "Danh sach rong.\n\n";
            } else {
                printStudentsTable(students);
            }
        } else if (choice == 3) {
            // 3. Ghi file
            const string filename = readLine("Nhap ten file muon ghi (VD: out.txt): ", true);
            if (!writeStudentsToFile(filename, students)) {
                cout << "Khong ghi duoc file: '" << filename << "'\n\n";
            } else {
                cout << "Ghi thanh cong " << students.size() << " sinh vien ra file.\n\n";
            }
        } else if (choice == 4) {
            // 4. Doc file
            const string filename = readLine("Nhap ten file can doc (VD: classB.txt hoac duong dan day du): ", true);
            vector<Student> loaded;
            if (!readStudentsFromFile(filename, loaded)) {
                cout << "Khong mo duoc file: '" << filename << "'\n\n";
                continue;
            }
            students = loaded; // doc file -> ghi de
            cout << "Doc thanh cong " << students.size() << " sinh vien tu file.\n\n";
        } else if (choice == 5) {
            // 5. Tim kiem
            if (students.empty()) {
                cout << "Danh sach rong.\n\n";
                continue;
            }
            cout << "Tim kiem theo:\n";
            cout << "1) ID (chinh xac)\n";
            cout << "2) Ho ten (chua tu khoa)\n";
            const int mode = readInt("Chon: ");
            if (mode == 1) {
                const string id = readLine("Nhap ID can tim: ", true);
                Student found;
                if (findStudentById(students, id, found)) {
                    vector<Student> one = {found};
                    printStudentsTable(one);
                } else {
                    cout << "Khong tim thay ID: " << id << "\n\n";
                }
            } else if (mode == 2) {
                const string key = readLine("Nhap tu khoa ten: ", true);
                const vector<Student> results = searchStudentsByNameContains(students, key);
                if (results.empty()) {
                    cout << "Khong tim thay sinh vien nao phu hop.\n\n";
                } else {
                    printStudentsTable(results);
                }
            } else {
                cout << "Lua chon khong hop le.\n\n";
            }
        } else if (choice == 6) {
            // 6. Sap xep
            if (students.empty()) {
                cout << "Danh sach rong.\n\n";
                continue;
            }
            cout << "Sap xep theo:\n";
            cout << "1) ID tang dan\n";
            cout << "2) Ho ten A->Z\n";
            cout << "3) Diem TB giam dan\n";
            const int mode = readInt("Chon: ");
            if (mode >= 1 && mode <= 3) {
                sortStudents(students, mode);
                cout << "Da sap xep xong.\n\n";
            } else {
                cout << "Lua chon khong hop le.\n\n";
            }
        } else if (choice == 7) {
            // 7. Them sinh vien (them 1)
            Student s = inputStudentFromKeyboard();
            string err;
            if (addStudent(students, s, &err)) {
                cout << "Them thanh cong.\n\n";
            } else {
                cout << "Them that bai: " << err << "\n\n";
            }
        } else if (choice == 8) {
            // 8. Xoa sinh vien
            const string id = readLine("Nhap ID can xoa: ", true);
            if (deleteStudentById(students, id)) {
                cout << "Xoa thanh cong.\n\n";
            } else {
                cout << "Khong tim thay ID: " << id << "\n\n";
            }
        } else {
            cout << "Lua chon khong hop le.\n\n";
        }
    }

    return 0;
}
