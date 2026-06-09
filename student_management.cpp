/*
 * ============================================================
 *   Student Management System
 *   Console-based | File-persistent | Menu-driven
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

//  Constants 
const string DATA_FILE = "students.dat";

// ANSI colour codes (works on Linux / macOS terminals)
const string RESET  = "\033[0m";
const string BOLD   = "\033[1m";
const string CYAN   = "\033[36m";
const string GREEN  = "\033[32m";
const string YELLOW = "\033[33m";
const string RED    = "\033[31m";
const string MAGENTA= "\033[35m";

//  Student Structure 
struct Student {
    int    id;
    string name;
    int    age;
    string course;
    float  gpa;
    string email;
};

//  Utility helpers 

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pause() {
    cout << "\n" << YELLOW << "  Press Enter to continue..." << RESET;
    clearInput();
}

void printDivider(char c = '-', int w = 70) {
    cout << string(w, c) << "\n";
}

void printHeader(const string& title) {
    cout << "\n" << CYAN;
    printDivider('=');
    int pad = (70 - (int)title.size()) / 2;
    cout << string(pad, ' ') << BOLD << title << RESET << CYAN << "\n";
    printDivider('=');
    cout << RESET;
}

// File I/O 

// Each record on one line: id|name|age|course|gpa|email
vector<Student> loadAll() {
    vector<Student> students;
    ifstream fin(DATA_FILE);
    if (!fin.is_open()) return students;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string token;
        Student s;
        try {
            getline(ss, token, '|'); s.id     = stoi(token);
            getline(ss, s.name,   '|');
            getline(ss, token,    '|'); s.age    = stoi(token);
            getline(ss, s.course, '|');
            getline(ss, token,    '|'); s.gpa    = stof(token);
            getline(ss, s.email,  '|');
            students.push_back(s);
        } catch (...) { /* skip malformed lines */ }
    }
    fin.close();
    return students;
}

void saveAll(const vector<Student>& students) {
    ofstream fout(DATA_FILE, ios::trunc);
    for (const auto& s : students) {
        fout << s.id     << '|'
            << s.name   << '|'
            << s.age    << '|'
            << s.course << '|'
            << fixed << setprecision(2) << s.gpa << '|'
            << s.email  << '\n';
    }
    fout.close();
}

int nextID(const vector<Student>& students) {
    int maxID = 0;
    for (const auto& s : students) maxID = max(maxID, s.id);
    return maxID + 1;
}

//  Display helpers 

void printTableHeader() {
    cout << BOLD << CYAN
        << left
        << setw(6)  << "ID"
        << setw(22) << "Name"
        << setw(5)  << "Age"
        << setw(18) << "Course"
        << setw(7)  << "GPA"
        << setw(25) << "Email"
        << RESET << "\n";
    printDivider();
}

void printRow(const Student& s) {
    cout << left
        << setw(6)  << s.id
        << setw(22) << s.name
        << setw(5)  << s.age
        << setw(18) << s.course
        << setw(7)  << fixed << setprecision(2) << s.gpa
        << setw(25) << s.email
        << "\n";
}

//  Input helpers 

string readLine(const string& prompt) {
    cout << "  " << prompt;
    string val;
    getline(cin, val);
    // trim leading/trailing spaces
    size_t start = val.find_first_not_of(" \t");
    size_t end   = val.find_last_not_of(" \t");
    return (start == string::npos) ? "" : val.substr(start, end - start + 1);
}

int readInt(const string& prompt, int lo = numeric_limits<int>::min(), int hi = numeric_limits<int>::max()) {
    while (true) {
        cout << "  " << prompt;
        int v;
        if (cin >> v && v >= lo && v <= hi) { clearInput(); return v; }
        cout << RED << "  Invalid input. Try again.\n" << RESET;
        clearInput();
    }
}

float readFloat(const string& prompt, float lo = 0.0f, float hi = 10.0f) {
    while (true) {
        cout << "  " << prompt;
        float v;
        if (cin >> v && v >= lo && v <= hi) { clearInput(); return v; }
        cout << RED << "  Invalid input (range " << lo << "–" << hi << "). Try again.\n" << RESET;
        clearInput();
    }
}

//  Core Operations 

void addStudent() {
    printHeader("ADD NEW STUDENT");
    vector<Student> students = loadAll();

    Student s;
    s.id     = nextID(students);
    s.name   = readLine("Full Name   : ");
    if (s.name.empty()) { cout << RED << "  Name cannot be empty.\n" << RESET; pause(); return; }
    s.age    = readInt  ("Age         : ", 1, 120);
    s.course = readLine ("Course      : ");
    s.gpa    = readFloat("GPA (0-10)  : ", 0.0f, 10.0f);
    s.email  = readLine ("Email       : ");

    students.push_back(s);
    saveAll(students);

    cout << GREEN << "\n  ✓ Student added successfully! (ID: " << s.id << ")\n" << RESET;
    pause();
}

void displayAll() {
    printHeader("ALL STUDENTS");
    vector<Student> students = loadAll();

    if (students.empty()) {
        cout << YELLOW << "  No student records found.\n" << RESET;
        pause();
        return;
    }

    printTableHeader();
    for (const auto& s : students) printRow(s);
    printDivider();
    cout << BOLD << "  Total records: " << students.size() << RESET << "\n";
    pause();
}

void searchStudent() {
    printHeader("SEARCH STUDENT");
    cout << "  1. Search by ID\n  2. Search by Name\n";
    int choice = readInt("Select (1-2): ", 1, 2);
    clearInput();

    vector<Student> students = loadAll();
    vector<Student> results;

    if (choice == 1) {
        int id = readInt("Enter Student ID: ", 1);
        for (const auto& s : students)
            if (s.id == id) results.push_back(s);
    } else {
        string name = readLine("Enter Name (partial OK): ");
        string lower = name;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        for (const auto& s : students) {
            string sn = s.name;
            transform(sn.begin(), sn.end(), sn.begin(), ::tolower);
            if (sn.find(lower) != string::npos) results.push_back(s);
        }
    }

    if (results.empty()) {
        cout << YELLOW << "\n  No matching records found.\n" << RESET;
    } else {
        cout << "\n";
        printTableHeader();
        for (const auto& s : results) printRow(s);
        printDivider();
        cout << BOLD << "  Found: " << results.size() << " record(s)\n" << RESET;
    }
    pause();
}

void updateStudent() {
    printHeader("UPDATE STUDENT");
    int id = readInt("Enter Student ID to update: ", 1);
    clearInput();

    vector<Student> students = loadAll();
    bool found = false;

    for (auto& s : students) {
        if (s.id == id) {
            found = true;
            cout << "\n" << YELLOW << "  Current record:\n" << RESET;
            printTableHeader();
            printRow(s);
            printDivider();

            cout << "\n  Leave blank to keep existing value.\n\n";

            string tmp;
            tmp = readLine("New Name   [" + s.name   + "]: "); if (!tmp.empty()) s.name   = tmp;
            tmp = readLine("New Course [" + s.course + "]: "); if (!tmp.empty()) s.course = tmp;
            tmp = readLine("New Email  [" + s.email  + "]: "); if (!tmp.empty()) s.email  = tmp;

            cout << "  New Age    [" << s.age << "] (0 = keep): ";
            int newAge; cin >> newAge; clearInput();
            if (newAge > 0 && newAge <= 120) s.age = newAge;

            cout << "  New GPA    [" << fixed << setprecision(2) << s.gpa << "] (-1 = keep): ";
            float newGPA; cin >> newGPA; clearInput();
            if (newGPA >= 0.0f && newGPA <= 10.0f) s.gpa = newGPA;

            saveAll(students);
            cout << GREEN << "\n  ✓ Student (ID: " << id << ") updated successfully!\n" << RESET;
            break;
        }
    }

    if (!found) cout << RED << "\n  Student with ID " << id << " not found.\n" << RESET;
    pause();
}

void deleteStudent() {
    printHeader("DELETE STUDENT");
    int id = readInt("Enter Student ID to delete: ", 1);
    clearInput();

    vector<Student> students = loadAll();
    auto it = find_if(students.begin(), students.end(),
                    [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << RED << "\n  Student with ID " << id << " not found.\n" << RESET;
        pause();
        return;
    }

    cout << "\n" << YELLOW << "  Record to delete:\n" << RESET;
    printTableHeader();
    printRow(*it);
    printDivider();

    cout << RED << "\n  Confirm delete? (y/n): " << RESET;
    char confirm; cin >> confirm; clearInput();
    if (tolower(confirm) == 'y') {
        students.erase(it);
        saveAll(students);
        cout << GREEN << "  ✓ Student deleted successfully.\n" << RESET;
    } else {
        cout << YELLOW << "  Deletion cancelled.\n" << RESET;
    }
    pause();
}

void showStatistics() {
    printHeader("STATISTICS");
    vector<Student> students = loadAll();

    if (students.empty()) {
        cout << YELLOW << "  No data available.\n" << RESET;
        pause();
        return;
    }

    float sumGPA = 0, maxGPA = students[0].gpa, minGPA = students[0].gpa;
    for (const auto& s : students) {
        sumGPA += s.gpa;
        maxGPA = max(maxGPA, s.gpa);
        minGPA = min(minGPA, s.gpa);
    }
    float avgGPA = sumGPA / students.size();

    cout << "\n"
        << "  Total Students : " << BOLD << students.size() << RESET << "\n"
        << "  Average GPA    : " << BOLD << fixed << setprecision(2) << avgGPA << RESET << "\n"
        << "  Highest GPA    : " << GREEN << maxGPA << RESET << "\n"
        << "  Lowest  GPA    : " << RED   << minGPA << RESET << "\n";

    // GPA distribution
    int ex = 0, go = 0, av = 0, be = 0;
    for (const auto& s : students) {
        if      (s.gpa >= 8.5) ex++;
        else if (s.gpa >= 7.0) go++;
        else if (s.gpa >= 5.0) av++;
        else                   be++;
    }
    cout << "\n  GPA Distribution:\n"
        << "    8.5 – 10.0 (Excellent) : " << ex << "\n"
        << "    7.0 – 8.49 (Good)      : " << go << "\n"
        << "    5.0 – 6.99 (Average)   : " << av << "\n"
        << "    0.0 – 4.99 (Below)     : " << be << "\n";

    pause();
}

//  Main Menu 

void showMenu() {
    cout << "\n" << CYAN;
    printDivider('=');
    cout << BOLD << "        STUDENT MANAGEMENT SYSTEM\n" << RESET << CYAN;
    printDivider('=');
    cout << RESET
        << "  " << GREEN  << "[1]" << RESET << "  Add New Student\n"
        << "  " << CYAN   << "[2]" << RESET << "  Display All Students\n"
        << "  " << YELLOW << "[3]" << RESET << "  Search Student\n"
        << "  " << MAGENTA<< "[4]" << RESET << "  Update Student\n"
        << "  " << RED    << "[5]" << RESET << "  Delete Student\n"
        << "  " << CYAN   << "[6]" << RESET << "  View Statistics\n"
        << "  " << RED    << "[0]" << RESET << "  Exit\n";
    printDivider();
    cout << "  Enter choice: ";
}

//  Entry Point 
int main() {
    while (true) {
        showMenu();
        int choice;
        if (!(cin >> choice)) { clearInput(); continue; }
        clearInput();

        switch (choice) {
            case 1: addStudent();     break;
            case 2: displayAll();     break;
            case 3: searchStudent();  break;
            case 4: updateStudent();  break;
            case 5: deleteStudent();  break;
            case 6: showStatistics(); break;
            case 0:
                cout << GREEN << "\n  Goodbye!\n\n" << RESET;
                return 0;
            default:
                cout << RED << "  Invalid option. Try again.\n" << RESET;
        }
    }
}
