/*
 ============================================================
  Student Management System
  Console-based C++ application with file-based persistence
 ============================================================
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

// ─── ANSI color codes ───────────────────────────────────────
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"
#define WHITE   "\033[97m"
#define BG_BLUE "\033[44m"

// ─── Constants ──────────────────────────────────────────────
const std::string DATA_FILE = "students.dat";
const char DELIMITER        = '|';

// ─── Student structure ──────────────────────────────────────
struct Student {
    int         id;
    std::string name;
    int         age;
    std::string course;
    double      gpa;
    std::string email;
    std::string phone;
};

// ─── Utility helpers ────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    std::cout << "\n" << CYAN << "  Press Enter to continue..." << RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void printLine(char c = '─', int width = 60) {
    std::cout << CYAN;
    for (int i = 0; i < width; ++i) std::cout << c;
    std::cout << RESET << "\n";
}

void printHeader(const std::string& title) {
    clearScreen();
    std::cout << "\n";
    printLine('═');
    int pad = (60 - (int)title.size()) / 2;
    std::cout << CYAN << "║" << BOLD << WHITE
              << std::string(pad, ' ') << title
              << std::string(60 - pad - (int)title.size(), ' ')
              << RESET << CYAN << "║" << RESET << "\n";
    printLine('═');
    std::cout << "\n";
}

bool isValidEmail(const std::string& email) {
    return email.find('@') != std::string::npos &&
           email.find('.') != std::string::npos;
}

bool isValidGPA(double gpa) {
    return gpa >= 0.0 && gpa <= 10.0;
}

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of (" \t\r\n");
    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}

// ─── File I/O ───────────────────────────────────────────────
std::vector<Student> loadStudents() {
    std::vector<Student> students;
    std::ifstream file(DATA_FILE);
    if (!file.is_open()) return students;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        Student s;
        std::string token;

        try {
            std::getline(ss, token, DELIMITER); s.id     = std::stoi(token);
            std::getline(ss, s.name,   DELIMITER);
            std::getline(ss, token,    DELIMITER); s.age    = std::stoi(token);
            std::getline(ss, s.course, DELIMITER);
            std::getline(ss, token,    DELIMITER); s.gpa    = std::stod(token);
            std::getline(ss, s.email,  DELIMITER);
            std::getline(ss, s.phone,  DELIMITER);
            students.push_back(s);
        } catch (...) {
            // skip malformed lines
        }
    }
    return students;
}

bool saveStudents(const std::vector<Student>& students) {
    std::ofstream file(DATA_FILE, std::ios::trunc);
    if (!file.is_open()) return false;
    for (const auto& s : students) {
        file << s.id     << DELIMITER
             << s.name   << DELIMITER
             << s.age    << DELIMITER
             << s.course << DELIMITER
             << std::fixed << std::setprecision(2) << s.gpa << DELIMITER
             << s.email  << DELIMITER
             << s.phone  << DELIMITER
             << "\n";
    }
    return true;
}

int generateID(const std::vector<Student>& students) {
    int maxID = 1000;
    for (const auto& s : students)
        if (s.id > maxID) maxID = s.id;
    return maxID + 1;
}

// ─── Display helpers ────────────────────────────────────────
void printTableHeader() {
    std::cout << BOLD << CYAN
              << std::left
              << std::setw(7)  << "ID"
              << std::setw(20) << "Name"
              << std::setw(5)  << "Age"
              << std::setw(15) << "Course"
              << std::setw(7)  << "GPA"
              << std::setw(24) << "Email"
              << std::setw(14) << "Phone"
              << RESET << "\n";
    printLine('─', 92);
}

void printStudent(const Student& s) {
    std::cout << std::left
              << GREEN  << std::setw(7)  << s.id
              << WHITE  << std::setw(20) << s.name.substr(0, 19)
              << YELLOW << std::setw(5)  << s.age
              << CYAN   << std::setw(15) << s.course.substr(0, 14)
              << MAGENTA<< std::setw(7)  << std::fixed << std::setprecision(2) << s.gpa
              << WHITE  << std::setw(24) << s.email.substr(0, 23)
              << WHITE  << std::setw(14) << s.phone
              << RESET  << "\n";
}

void printStudentDetail(const Student& s) {
    printLine();
    std::cout << "  " << BOLD << GREEN  << "Student ID  : " << RESET << s.id     << "\n";
    std::cout << "  " << BOLD << WHITE  << "Name        : " << RESET << s.name   << "\n";
    std::cout << "  " << BOLD << YELLOW << "Age         : " << RESET << s.age    << "\n";
    std::cout << "  " << BOLD << CYAN   << "Course      : " << RESET << s.course << "\n";
    std::cout << "  " << BOLD << MAGENTA<< "GPA         : " << RESET
              << std::fixed << std::setprecision(2) << s.gpa    << "\n";
    std::cout << "  " << BOLD << WHITE  << "Email       : " << RESET << s.email  << "\n";
    std::cout << "  " << BOLD << WHITE  << "Phone       : " << RESET << s.phone  << "\n";
    printLine();
}

// ─── Core operations ────────────────────────────────────────

/* ADD student */
void addStudent() {
    printHeader("  ADD NEW STUDENT  ");
    auto students = loadStudents();

    Student s;
    s.id = generateID(students);
    std::cout << GREEN << "  Auto-generated ID: " << BOLD << s.id << RESET << "\n\n";

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << WHITE << "  Full Name   : " << RESET; std::getline(std::cin, s.name);
    s.name = trim(s.name);
    if (s.name.empty()) { std::cout << RED << "\n  Name cannot be empty.\n" << RESET; pauseScreen(); return; }

    while (true) {
        std::cout << WHITE << "  Age         : " << RESET;
        std::cin >> s.age;
        if (std::cin.fail() || s.age < 5 || s.age > 120) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << RED << "  Invalid age. Enter a value between 5 and 120.\n" << RESET;
        } else break;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << WHITE << "  Course      : " << RESET; std::getline(std::cin, s.course);
    s.course = trim(s.course);
    if (s.course.empty()) { std::cout << RED << "\n  Course cannot be empty.\n" << RESET; pauseScreen(); return; }

    while (true) {
        std::cout << WHITE << "  GPA (0-10)  : " << RESET;
        std::cin >> s.gpa;
        if (std::cin.fail() || !isValidGPA(s.gpa)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << RED << "  Invalid GPA. Enter a value between 0.0 and 10.0.\n" << RESET;
        } else break;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    while (true) {
        std::cout << WHITE << "  Email       : " << RESET; std::getline(std::cin, s.email);
        s.email = trim(s.email);
        if (!isValidEmail(s.email)) std::cout << RED << "  Invalid email format. Try again.\n" << RESET;
        else break;
    }

    std::cout << WHITE << "  Phone       : " << RESET; std::getline(std::cin, s.phone);
    s.phone = trim(s.phone);

    students.push_back(s);
    if (saveStudents(students))
        std::cout << "\n" << GREEN << BOLD << "  ✓ Student added successfully! (ID: " << s.id << ")\n" << RESET;
    else
        std::cout << "\n" << RED << "  ✗ Error saving data.\n" << RESET;

    pauseScreen();
}

/* DISPLAY ALL students */
void displayAllStudents() {
    printHeader("  ALL STUDENTS  ");
    auto students = loadStudents();

    if (students.empty()) {
        std::cout << YELLOW << "  No student records found.\n" << RESET;
        pauseScreen();
        return;
    }

    std::cout << "  Total records: " << BOLD << GREEN << students.size() << RESET << "\n\n";
    printTableHeader();
    for (const auto& s : students) printStudent(s);
    printLine('─', 92);
    pauseScreen();
}

/* SEARCH student */
void searchStudent() {
    printHeader("  SEARCH STUDENT  ");
    auto students = loadStudents();

    std::cout << "  [1] Search by ID\n"
              << "  [2] Search by Name\n"
              << "  [3] Search by Course\n"
              << "\n  Choice: ";
    int choice; std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::vector<Student> results;

    if (choice == 1) {
        std::cout << "\n  Enter Student ID: ";
        int id; std::cin >> id;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        for (const auto& s : students)
            if (s.id == id) results.push_back(s);
    } else if (choice == 2) {
        std::cout << "\n  Enter Name (partial match): ";
        std::string name; std::getline(std::cin, name);
        std::string lname = name;
        std::transform(lname.begin(), lname.end(), lname.begin(), ::tolower);
        for (const auto& s : students) {
            std::string ls = s.name;
            std::transform(ls.begin(), ls.end(), ls.begin(), ::tolower);
            if (ls.find(lname) != std::string::npos) results.push_back(s);
        }
    } else if (choice == 3) {
        std::cout << "\n  Enter Course (partial match): ";
        std::string course; std::getline(std::cin, course);
        std::string lc = course;
        std::transform(lc.begin(), lc.end(), lc.begin(), ::tolower);
        for (const auto& s : students) {
            std::string ls = s.course;
            std::transform(ls.begin(), ls.end(), ls.begin(), ::tolower);
            if (ls.find(lc) != std::string::npos) results.push_back(s);
        }
    } else {
        std::cout << RED << "\n  Invalid choice.\n" << RESET;
        pauseScreen(); return;
    }

    std::cout << "\n";
    if (results.empty()) {
        std::cout << YELLOW << "  No matching records found.\n" << RESET;
    } else {
        std::cout << GREEN << "  Found " << results.size() << " record(s):\n\n" << RESET;
        for (const auto& s : results) printStudentDetail(s);
    }
    pauseScreen();
}

/* UPDATE student */
void updateStudent() {
    printHeader("  UPDATE STUDENT  ");
    auto students = loadStudents();

    std::cout << "  Enter Student ID to update: ";
    int id; std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    auto it = std::find_if(students.begin(), students.end(),
                           [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        std::cout << RED << "\n  Student with ID " << id << " not found.\n" << RESET;
        pauseScreen(); return;
    }

    std::cout << "\n  Current record:\n";
    printStudentDetail(*it);

    std::cout << "\n  Leave blank to keep current value.\n\n";

    auto promptStr = [](const std::string& label, const std::string& cur) -> std::string {
        std::cout << "  " << label << " [" << cur << "]: ";
        std::string val; std::getline(std::cin, val);
        val = trim(val);
        return val.empty() ? cur : val;
    };

    it->name   = promptStr("Name  ", it->name);
    it->course = promptStr("Course", it->course);
    it->email  = promptStr("Email ", it->email);
    it->phone  = promptStr("Phone ", it->phone);

    std::cout << "  Age   [" << it->age << "]: ";
    std::string ageStr; std::getline(std::cin, ageStr);
    ageStr = trim(ageStr);
    if (!ageStr.empty()) {
        try { int a = std::stoi(ageStr); if (a>=5 && a<=120) it->age = a; }
        catch (...) {}
    }

    std::cout << "  GPA   [" << std::fixed << std::setprecision(2) << it->gpa << "]: ";
    std::string gpaStr; std::getline(std::cin, gpaStr);
    gpaStr = trim(gpaStr);
    if (!gpaStr.empty()) {
        try { double g = std::stod(gpaStr); if (isValidGPA(g)) it->gpa = g; }
        catch (...) {}
    }

    if (saveStudents(students))
        std::cout << "\n" << GREEN << BOLD << "  ✓ Student updated successfully!\n" << RESET;
    else
        std::cout << "\n" << RED << "  ✗ Error saving data.\n" << RESET;

    pauseScreen();
}

/* DELETE student */
void deleteStudent() {
    printHeader("  DELETE STUDENT  ");
    auto students = loadStudents();

    std::cout << "  Enter Student ID to delete: ";
    int id; std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    auto it = std::find_if(students.begin(), students.end(),
                           [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        std::cout << RED << "\n  Student with ID " << id << " not found.\n" << RESET;
        pauseScreen(); return;
    }

    std::cout << "\n  Record to delete:\n";
    printStudentDetail(*it);

    std::cout << RED << BOLD << "  Confirm deletion? (y/n): " << RESET;
    char confirm; std::cin >> confirm;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (confirm == 'y' || confirm == 'Y') {
        students.erase(it);
        if (saveStudents(students))
            std::cout << "\n" << GREEN << BOLD << "  ✓ Student deleted successfully.\n" << RESET;
        else
            std::cout << "\n" << RED << "  ✗ Error saving data.\n" << RESET;
    } else {
        std::cout << YELLOW << "\n  Deletion cancelled.\n" << RESET;
    }
    pauseScreen();
}

/* STATISTICS */
void showStats() {
    printHeader("  STATISTICS  ");
    auto students = loadStudents();

    if (students.empty()) {
        std::cout << YELLOW << "  No student records found.\n" << RESET;
        pauseScreen(); return;
    }

    double totalGPA = 0, maxGPA = -1, minGPA = 11;
    std::string topStudent, lowStudent;

    for (const auto& s : students) {
        totalGPA += s.gpa;
        if (s.gpa > maxGPA) { maxGPA = s.gpa; topStudent = s.name; }
        if (s.gpa < minGPA) { minGPA = s.gpa; lowStudent = s.name; }
    }
    double avgGPA = totalGPA / students.size();

    std::cout << "  " << CYAN  << std::setw(30) << std::left << "Total Students"
              << GREEN << students.size() << RESET << "\n";
    std::cout << "  " << CYAN  << std::setw(30) << std::left << "Average GPA"
              << YELLOW << std::fixed << std::setprecision(2) << avgGPA << RESET << "\n";
    std::cout << "  " << CYAN  << std::setw(30) << std::left << "Highest GPA"
              << GREEN << maxGPA << "  (" << topStudent << ")" << RESET << "\n";
    std::cout << "  " << CYAN  << std::setw(30) << std::left << "Lowest GPA"
              << RED   << minGPA << "  (" << lowStudent << ")" << RESET << "\n";

    // GPA distribution
    std::cout << "\n  GPA Distribution:\n";
    int ex=0, gd=0, av=0, bw=0;
    for (const auto& s : students) {
        if      (s.gpa >= 8.5) ex++;
        else if (s.gpa >= 7.0) gd++;
        else if (s.gpa >= 5.0) av++;
        else                   bw++;
    }
    auto bar = [](int count, int total) {
        int w = (total > 0) ? (count * 30 / total) : 0;
        std::string b(w, '█');
        return b;
    };
    int n = (int)students.size();
    std::cout << "\n  " << GREEN  << "Excellent (8.5-10) : " << bar(ex,n) << " " << ex << "\n";
    std::cout << "  " << CYAN   << "Good      (7.0-8.4): " << bar(gd,n) << " " << gd << "\n";
    std::cout << "  " << YELLOW << "Average   (5.0-6.9): " << bar(av,n) << " " << av << "\n";
    std::cout << "  " << RED    << "Below Avg (0.0-4.9): " << bar(bw,n) << " " << bw << RESET << "\n";

    pauseScreen();
}

/* SORT & DISPLAY */
void sortStudents() {
    printHeader("  SORT STUDENTS  ");
    auto students = loadStudents();

    if (students.empty()) {
        std::cout << YELLOW << "  No student records found.\n" << RESET;
        pauseScreen(); return;
    }

    std::cout << "  Sort by:\n"
              << "  [1] Name (A-Z)\n"
              << "  [2] GPA (High to Low)\n"
              << "  [3] ID\n"
              << "  [4] Age\n"
              << "\n  Choice: ";
    int choice; std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    switch (choice) {
        case 1: std::sort(students.begin(), students.end(),
                    [](const Student& a, const Student& b){ return a.name < b.name; }); break;
        case 2: std::sort(students.begin(), students.end(),
                    [](const Student& a, const Student& b){ return a.gpa > b.gpa; }); break;
        case 3: std::sort(students.begin(), students.end(),
                    [](const Student& a, const Student& b){ return a.id < b.id; }); break;
        case 4: std::sort(students.begin(), students.end(),
                    [](const Student& a, const Student& b){ return a.age < b.age; }); break;
        default:
            std::cout << RED << "\n  Invalid choice.\n" << RESET;
            pauseScreen(); return;
    }

    std::cout << "\n";
    printTableHeader();
    for (const auto& s : students) printStudent(s);
    printLine('─', 92);
    pauseScreen();
}

// ─── Main menu ──────────────────────────────────────────────
void printMenu() {
    clearScreen();
    std::cout << "\n";
    printLine('═');
    std::cout << CYAN << "║" << BOLD << WHITE
              << "       STUDENT MANAGEMENT SYSTEM          "
              << RESET << CYAN << "║" << RESET << "\n";
    printLine('═');
    std::cout << "\n"
              << "  " << GREEN  << "[1]" << WHITE << "  Add New Student\n"
              << "  " << CYAN   << "[2]" << WHITE << "  Display All Students\n"
              << "  " << YELLOW << "[3]" << WHITE << "  Search Student\n"
              << "  " << MAGENTA<< "[4]" << WHITE << "  Update Student\n"
              << "  " << RED    << "[5]" << WHITE << "  Delete Student\n"
              << "  " << CYAN   << "[6]" << WHITE << "  Sort & View Students\n"
              << "  " << GREEN  << "[7]" << WHITE << "  Statistics\n"
              << "  " << WHITE  << "[0]" << RED   << "  Exit\n" << RESET
              << "\n";
    printLine();
    std::cout << BOLD << "  Enter choice: " << RESET;
}

int main() {
    int choice;
    do {
        printMenu();
        std::cin >> choice;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: addStudent();       break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();    break;
            case 4: updateStudent();    break;
            case 5: deleteStudent();    break;
            case 6: sortStudents();     break;
            case 7: showStats();        break;
            case 0:
                std::cout << "\n" << GREEN << BOLD
                          << "  Goodbye! Data saved to: " << DATA_FILE
                          << "\n\n" << RESET;
                break;
            default:
                std::cout << RED << "\n  Invalid option. Try again.\n" << RESET;
                pauseScreen();
        }
    } while (choice != 0);

    return 0;
}
