#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// base class
class Person {
protected:
    string name;

public:
    Person() {}
    Person(string n) : name(n) {}
    virtual ~Person() {}

    string getName() { return name; }
    void setName(string n) { name = n; }

    virtual void display() const = 0;
};

// Student inherits from Person
class Student : public Person {
private:
    int id;
    double gpa;
    set<string> courses; // using set so no duplicates

public:
    Student() : id(0), gpa(0.0) {}

    Student(int id, string name, double gpa) : Person(name), id(id), gpa(gpa) {}

    int getId() const { return id; }
    double getGpa() const { return gpa; }
    set<string> getCourses() const { return courses; }

    void setGpa(double g) { gpa = g; }

    bool enrollCourse(string course) {
        return courses.insert(course).second; // returns false if already exists
    }

    void display() const override {
        cout << left << "| " << setw(6) << id
             << "| " << setw(20) << name
             << "| " << fixed << setprecision(2) << setw(5) << gpa
             << " | Courses: " << courses.size() << " |" << endl;
    }
};

class CourseManager {
private:
    map<int, Student> students; // map because we need to look up by ID

    void printLine() const {
        cout << string(55, '-') << endl;
    }

    void printHeader() const {
        printLine();
        cout << left << "| " << setw(6) << "ID"
             << "| " << setw(20) << "Name"
             << "| " << setw(5) << "GPA"
             << "  | Courses   |" << endl;
        printLine();
    }

public:
    void addStudent() {
        int id;
        string name;
        double gpa;

        cout << "\nEnter Student ID: ";
        if (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            return;
        }
        cin.ignore();

        if (students.count(id) > 0) {
            cout << "A student with ID " << id << " already exists.\n";
            return;
        }

        cout << "Enter Name: ";
        getline(cin, name);
        if (name.empty()) {
            cout << "Name can't be empty.\n";
            return;
        }

        cout << "Enter GPA (0.0 - 4.0): ";
        cin >> gpa;
        if (gpa < 0.0 || gpa > 4.0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "GPA must be between 0.0 and 4.0.\n";
            return;
        }
        cin.ignore();

        students[id] = Student(id, name, gpa);
        cout << "Student added successfully.\n";
    }

    void removeStudent() {
        int id;
        cout << "\nEnter Student ID to remove: ";
        cin >> id;
        cin.ignore();

        if (students.erase(id))
            cout << "Student removed.\n";
        else
            cout << "Student not found.\n";
    }

    void searchStudent() {
        int id;
        cout << "\nEnter Student ID: ";
        cin >> id;
        cin.ignore();

        auto it = students.find(id);
        if (it == students.end()) {
            cout << "No student found with ID " << id << ".\n";
            return;
        }

        printHeader();
        it->second.display();
        printLine();
    }

    void displayAll() {
        if (students.empty()) {
            cout << "\nNo students in the system.\n";
            return;
        }

        printHeader();
        for (auto& entry : students)
            entry.second.display();
        printLine();
        cout << "Total: " << students.size() << " student(s)\n";
    }

    void enrollInCourse() {
        int id;
        string course;

        cout << "\nEnter Student ID: ";
        cin >> id;
        cin.ignore();

        auto it = students.find(id);
        if (it == students.end()) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter Course Name: ";
        getline(cin, course);

        if (it->second.enrollCourse(course))
            cout << it->second.getName() << " enrolled in " << course << ".\n";
        else
            cout << "Already enrolled in that course.\n";
    }

    void showCourses() {
        int id;
        cout << "\nEnter Student ID: ";
        cin >> id;
        cin.ignore();

        auto it = students.find(id);
        if (it == students.end()) {
            cout << "Student not found.\n";
            return;
        }

        Student& s = it->second;
        cout << "\nCourses for " << s.getName() << ":\n";

        if (s.getCourses().empty()) {
            cout << "  Not enrolled in any courses.\n";
            return;
        }

        int i = 1;
        for (string c : s.getCourses())
            cout << "  " << i++ << ". " << c << "\n";
    }

    void sortByGPA() {
        if (students.empty()) {
            cout << "\nNo students to sort.\n";
            return;
        }

        // copy student pointers into vector so we can sort them
        vector<Student*> temp;
        for (auto& entry : students)
            temp.push_back(&entry.second);

        sort(temp.begin(), temp.end(), [](Student* a, Student* b) {
            return a->getGpa() > b->getGpa();
        });

        cout << "\nSorted by GPA (highest first):\n";
        printHeader();
        for (Student* s : temp)
            s->display();
        printLine();

        // count how many are on honors (gpa >= 3.5)
        int honors = count_if(temp.begin(), temp.end(), [](Student* s) {
            return s->getGpa() >= 3.5;
        });
        cout << "Honors students (GPA >= 3.5): " << honors << "\n";
    }
};

void showMenu() {
    cout << "\n==============================\n";
    cout << "  Course Management System\n";
    cout << "==============================\n";
    cout << "1. Add Student\n";
    cout << "2. Remove Student\n";
    cout << "3. Search Student\n";
    cout << "4. Display All Students\n";
    cout << "5. Enroll Student in Course\n";
    cout << "6. Show Student Courses\n";
    cout << "7. Sort Students by GPA\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

int main() {
    CourseManager manager;
    int choice;

    cout << "Student Course Management System\n";

    do {
        showMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: manager.addStudent(); break;
        case 2: manager.removeStudent(); break;
        case 3: manager.searchStudent(); break;
        case 4: manager.displayAll(); break;
        case 5: manager.enrollInCourse(); break;
        case 6: manager.showCourses(); break;
        case 7: manager.sortByGPA(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
