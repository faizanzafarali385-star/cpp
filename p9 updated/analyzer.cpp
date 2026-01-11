#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*
-------------------------------------------------
STUDENT CLASS
-------------------------------------------------
This class represents a single student.
It stores roll number, name and attendance count.
This follows OOP Encapsulation principle.
-------------------------------------------------
*/
class Student {
private:
    int rollNo;
    string name;
    int attendanceCount;

public:
    // Constructor
    Student(int r = 0, string n = "", int a = 0) {
        rollNo = r;
        name = n;
        attendanceCount = a;
    }

    // Getter functions
    int getRollNo() {
        return rollNo;
    }

    string getName() {
        return name;
    }

    int getAttendance() {
        return attendanceCount;
    }

    // Setter functions
    void markPresent() {
        attendanceCount++;
    }

    // Display student data
    void display() {
        cout << rollNo << "\t" << name << "\t\t" << attendanceCount << endl;
    }

    // Save student to file
    void saveToFile(ofstream &out) {
        out << rollNo << endl;
        out << name << endl;
        out << attendanceCount << endl;
    }

    // Load student from file
    void loadFromFile(ifstream &in) {
        in >> rollNo;
        in.ignore();
        getline(in, name);
        in >> attendanceCount;
    }
};

/*
-------------------------------------------------
ATTENDANCE SYSTEM CLASS
-------------------------------------------------
This class manages all students.
It uses vector to store student objects.
-------------------------------------------------
*/
class AttendanceSystem {
private:
    vector<Student> students;

public:
    // Add new student
    void addStudent() {
        int roll;
        string name;

        cout << "Enter Roll Number: ";
        cout << "Enter Roll Number: ";
        while (!(cin >> roll)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter Roll Number: ";
        }
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        Student s(roll, name, 0);
        students.push_back(s);

        cout << "Student Added Successfully!\n";
    }

    // Mark attendance
    void markAttendance() {
        int roll;
        cout << "Enter Roll Number to mark present: ";
        cin >> roll;

        for (int i = 0; i < students.size(); i++) {
            if (students[i].getRollNo() == roll) {
                students[i].markPresent();
                cout << "Attendance Marked!\n";
                return;
            }
        }
        cout << "Student Not Found!\n";
    }

    // Display all students
    void displayStudents() {
        cout << "\nRoll\tName\t\tAttendance\n";
        cout << "--------------------------------\n";

        for (int i = 0; i < students.size(); i++) {
            students[i].display();
        }
    }

    // Save all data to file
    void saveData() {
        ofstream out("attendance.txt");

        for (int i = 0; i < students.size(); i++) {
            students[i].saveToFile(out);
        }

        out.close();
        cout << "Data Saved to File Successfully!\n";
    }

    // Load data from file
    void loadData() {
        ifstream in("attendance.txt");

        if (!in) return;

        students.clear();

        while (!in.eof()) {
            Student s;
            s.loadFromFile(in);

            if (in) students.push_back(s);
        }

        in.close();
        cout << "Data Loaded from File!\n";
    }
};

/*
-------------------------------------------------
MAIN FUNCTION
-------------------------------------------------
Provides menu driven interface
-------------------------------------------------
*/
int main() {
    AttendanceSystem system;
    system.loadData();

    int choice;

    do {
        cout << "\n===== STUDENT ATTENDANCE SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Mark Attendance\n";
        cout << "3. View Students\n";
        cout << "4. Save Data\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cout << "Enter Choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }

        switch (choice) {
        case 1:
            system.addStudent();
            break;

        case 2:
            system.markAttendance();
            break;

        case 3:
            system.displayStudents();
            break;

        case 4:
            system.saveData();
            break;

        case 5:
            system.saveData();
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
