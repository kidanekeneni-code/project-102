#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <climits>
#include <limits>
#include <stdexcept>
#include <functional>
#include <iomanip>
#include <cctype>

using namespace std;

// ================= STRUCTURES =================
struct Course {
    string courseName;
    int creditHour;
};

struct CourseResult {
    string courseName;
    int creditHour;
    float mark;
    float point;
    bool failed;
};

struct SemesterResult {
    int year;
    int semester;
    vector<CourseResult> results;
    float semesterGPA;
    int failedCourses;
    bool repeatSemester;
};

struct Student {
    int id;
    string name;
    string department;
    int year;
    float cgpa;

    vector<SemesterResult> academicResults;

    Student* next;
    Student* prev;
};

struct TreeNode {
    string name;
    vector<TreeNode*> children;
};

// ================= GLOBAL VARIABLES =================
Student* head = NULL;
Student* tail = NULL;
int studentCount = 0;

vector<Student*> recentlyAdded;
vector<Student*> sortedByID;
vector<Student*> sortedByGPA;

const string ADMIN_PASSWORD = "admin123";

map<string, vector<pair<string, int>>> campusGraph;
map<string, map<int, map<int, vector<Course>>>> curriculum;

TreeNode* universityRoot = NULL;

// ================= FUNCTION DECLARATIONS =================
void clearInput();
int getIntInput(string message);
float getFloatInput(string message);

string normalizeDepartment(string department);
string toLowerString(string text);

TreeNode* createTreeNode(string name);
void createAcademicTree();
void displayAcademicTree(TreeNode* root, int level);
void academicTreeMenu();

void mainMenu();

string getGradeLetter(float mark);

void addStudent();
void traverseMenu();
void navigateStudents(Student* start);

void searchMenu();
void searchByID();
void searchByName();
void searchByDepartment();

void adminMenu();
void addAcademicResult();
void updateStudent();
void deleteStudent();

void viewSortedMenu();
void displaySortedByID();
void displaySortedByGPA();
void displayRecentlyAdded();

void rebuildSortedVersions();

void mergeSortByID(vector<Student*>& arr, int left, int right);
void mergeByID(vector<Student*>& arr, int left, int mid, int right);
void mergeSortByCGPA(vector<Student*>& arr, int left, int right);
void mergeByCGPA(vector<Student*>& arr, int left, int mid, int right);

bool idExists(int id);
Student* binarySearchByID(int id);

void displayStudent(Student* s, int number);
void removeFromRecentlyAdded(Student* target);

void createCurriculum();
float markToPoint(float mark);
bool isFailed(float mark);
float calculateSemesterGPA(vector<CourseResult>& results);
void updateCGPA(Student* student);
bool semesterAlreadyExists(Student* student, int year, int semester);

void createCampusMap();
void addPath(string a, string b, int weight);
void campusNavigationMenu();
void displayCampusMap();
void findShortestWeightedPath();
void reversePath(vector<string>& path);
bool buildingExists(string name);

// ================= INPUT HANDLING =================
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getIntInput(string message) {
    int value;

    while (true) {
        try {
            cout << message;
            cin >> value;

            if (cin.fail()) {
                throw invalid_argument("Invalid input");
            }

            return value;
        }
        catch (...) {
            cout << "Please enter a valid integer.\n";
            clearInput();
        }
    }
}

float getFloatInput(string message) {
    float value;

    while (true) {
        try {
            cout << message;
            cin >> value;

            if (cin.fail()) {
                throw invalid_argument("Invalid input");
            }

            return value;
        }
        catch (...) {
            cout << "Please enter a valid decimal number.\n";
            clearInput();
        }
    }
}

// ================= STRING HELPERS =================
string toLowerString(string text) {
    for (size_t i = 0; i < text.length(); i++) {
        text[i] = tolower(text[i]);
    }

    return text;
}

string normalizeDepartment(string department) {
    string lower = toLowerString(department);

    if (lower == "computer science" || lower == "cs" || lower == "computing science") {
        return "Computer Science";
    }

    return department;
}

// ================= DISPLAY STUDENT =================
void displayStudent(Student* s, int number) {
    if (s == NULL) {
        cout << "Invalid student.\n";
        return;
    }

    cout << "\nStudent #" << number << endl;
    cout << "ID: " << s->id << endl;
    cout << "Name: " << s->name << endl;
    cout << "Department: " << s->department << endl;
    cout << "Year: " << s->year << endl;
    cout << "CGPA: " << fixed << setprecision(2) << s->cgpa << endl;
}

// ================= MERGE SORT BY ID =================
void mergeByID(vector<Student*>& arr, int left, int mid, int right) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;

    vector<Student*> leftArr(leftSize);
    vector<Student*> rightArr(rightSize);

    for (int i = 0; i < leftSize; i++) {
        leftArr[i] = arr[left + i];
    }

    for (int i = 0; i < rightSize; i++) {
        rightArr[i] = arr[mid + 1 + i];
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < leftSize && j < rightSize) {
        if (leftArr[i]->id <= rightArr[j]->id) {
            arr[k] = leftArr[i];
            i++;
        }
        else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    while (i < leftSize) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSize) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

void mergeSortByID(vector<Student*>& arr, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortByID(arr, left, mid);
    mergeSortByID(arr, mid + 1, right);

    mergeByID(arr, left, mid, right);
}

// ================= MERGE SORT BY CGPA =================
void mergeByCGPA(vector<Student*>& arr, int left, int mid, int right) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;

    vector<Student*> leftArr(leftSize);
    vector<Student*> rightArr(rightSize);

    for (int i = 0; i < leftSize; i++) {
        leftArr[i] = arr[left + i];
    }

    for (int i = 0; i < rightSize; i++) {
        rightArr[i] = arr[mid + 1 + i];
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < leftSize && j < rightSize) {
        if (leftArr[i]->cgpa >= rightArr[j]->cgpa) {
            arr[k] = leftArr[i];
            i++;
        }
        else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    while (i < leftSize) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSize) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

void mergeSortByCGPA(vector<Student*>& arr, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortByCGPA(arr, left, mid);
    mergeSortByCGPA(arr, mid + 1, right);

    mergeByCGPA(arr, left, mid, right);
}


// ================= REBUILD SORTED VERSIONS =================
void rebuildSortedVersions() {
    sortedByID.clear();
    sortedByGPA.clear();

    Student* temp = head;

    while (temp != NULL) {
        sortedByID.push_back(temp);
        sortedByGPA.push_back(temp);
        temp = temp->next;
    }

    if (sortedByID.size() > 1) {
        mergeSortByID(sortedByID, 0, static_cast<int>(sortedByID.size()) - 1);
    }

    if (sortedByGPA.size() > 1) {
        mergeSortByCGPA(sortedByGPA, 0, static_cast<int>(sortedByGPA.size()) - 1);
    }
}

// ================= BINARY SEARCH =================
bool idExists(int id) {
    return binarySearchByID(id) != NULL;
}

Student* binarySearchByID(int id) {
    if (sortedByID.empty()) {
        return NULL;
    }

    int left = 0;
    int right = static_cast<int>(sortedByID.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (sortedByID[mid]->id == id) {
            return sortedByID[mid];
        }
        else if (sortedByID[mid]->id < id) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return NULL;
}

// ================= ACADEMIC TREE =================
TreeNode* createTreeNode(string name) {
    TreeNode* newNode = new TreeNode;
    newNode->name = name;
    return newNode;
}

void createAcademicTree() {
    universityRoot = createTreeNode("Haramaya University");

    TreeNode* rvp = createTreeNode("RVP");
    TreeNode* cci = createTreeNode("CCI");
    TreeNode* computerScience = createTreeNode("Computer Science");

    universityRoot->children.push_back(rvp);
    rvp->children.push_back(cci);
    cci->children.push_back(computerScience);
}

void displayAcademicTree(TreeNode* root, int level) {
    if (root == NULL) {
        return;
    }

    for (int i = 0; i < level; i++) {
        cout << "   ";
    }

    cout << "- " << root->name << endl;

    for (size_t i = 0; i < root->children.size(); i++) {
        displayAcademicTree(root->children[i], level + 1);
    }
}

void academicTreeMenu() {
    cout << "\n===== ACADEMIC STRUCTURE TREE =====\n";
    displayAcademicTree(universityRoot, 0);
}

// ================= ADD STUDENT =================
void addStudent() {
    Student* newNode = new Student;

    newNode->id = getIntInput("\nEnter Student ID: ");

    if (idExists(newNode->id)) {
        cout << "This ID already exists.\n";
        delete newNode;
        return;
    }

    clearInput();

    cout << "Enter Student Name: ";
    getline(cin, newNode->name);

    cout << "Enter Department: ";
    getline(cin, newNode->department);

    newNode->department = normalizeDepartment(newNode->department);

    newNode->year = getIntInput("Enter Current Year: ");
    newNode->cgpa = 0.0;

    newNode->next = NULL;
    newNode->prev = NULL;

    if (head == NULL) {
        head = tail = newNode;
    }
    else if (newNode->id < head->id) {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    else if (newNode->id > tail->id) {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    else {
        Student* temp = head;

        while (temp->next != NULL && temp->next->id < newNode->id) {
            temp = temp->next;
        }

        newNode->next = temp->next;
        newNode->prev = temp;

        if (temp->next != NULL) {
            temp->next->prev = newNode;
        }

        temp->next = newNode;
    }

    studentCount++;
    recentlyAdded.push_back(newNode);
    rebuildSortedVersions();

    cout << "\nStudent added successfully.\n";
    cout << "Main list is automatically arranged by ID number.\n";
}

// ================= TRAVERSE MENU =================
void traverseMenu() {
    int choice;

    do {
        cout << "\n===== TRAVERSE THROUGH STUDENTS =====\n";
        cout << "1. Display from First Student\n";
        cout << "2. Display from Last Student\n";
        cout << "0. Back to Main Menu\n";

        choice = getIntInput("Enter choice: ");

        switch (choice) {
            case 1:
                navigateStudents(head);
                break;
            case 2:
                navigateStudents(tail);
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ================= NAVIGATE STUDENTS =================
void navigateStudents(Student* start) {
    if (head == NULL) {
        cout << "No students available.\n";
        return;
    }

    Student* current = start;
    char option;

    do {
        int number = 1;
        Student* temp = head;

        while (temp != NULL && temp != current) {
            number++;
            temp = temp->next;
        }

        displayStudent(current, number);

        cout << "\n[n] Next  [p] Previous  [e] Exit\n";
        cout << "Enter option: ";
        cin >> option;

        if (option == 'n' || option == 'N') {
            if (current->next == NULL) {
                cout << "\nYou are already at the last student.\n";
            }
            else {
                current = current->next;
            }
        }
        else if (option == 'p' || option == 'P') {
            if (current->prev == NULL) {
                cout << "\nYou are already at the first student.\n";
            }
            else {
                current = current->prev;
            }
        }
        else if (option == 'e' || option == 'E') {
            cout << "Exiting traversal...\n";
        }
        else {
            cout << "Invalid option.\n";
        }

    } while (option != 'e' && option != 'E');
}

// ================= SEARCH MENU =================
void searchMenu() {
    int choice;

    do {
        cout << "\n===== SEARCH STUDENT =====\n";
        cout << "1. Search by Name\n";
        cout << "2. Search by ID Number (Recommended)\n";
        cout << "3. Search by Department\n";
        cout << "0. Back to Main Menu\n";

        choice = getIntInput("Enter choice: ");

        switch (choice) {
            case 1:
                searchByName();
                break;
            case 2:
                searchByID();
                break;
            case 3:
                searchByDepartment();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void searchByID() {
    int id = getIntInput("Enter ID: ");

    Student* result = binarySearchByID(id);

    if (result != NULL) {
        cout << "\nStudent found using Binary Search.\n";
        displayStudent(result, 1);
    }
    else {
        cout << "Student not found.\n";
    }
}

void searchByName() {
    if (head == NULL) {
        cout << "No students available.\n";
        return;
    }

    string name;
    clearInput();

    cout << "Enter name: ";
    getline(cin, name);

    bool found = false;
    Student* temp = head;
    int number = 1;

    while (temp != NULL) {
        if (toLowerString(temp->name) == toLowerString(name)) {
            displayStudent(temp, number);
            found = true;
        }

        temp = temp->next;
        number++;
    }

    if (!found) {
        cout << "No student found with that name.\n";
    }
}

void searchByDepartment() {
    if (head == NULL) {
        cout << "No students available.\n";
        return;
    }

    string department;
    clearInput();

    cout << "Enter department: ";
    getline(cin, department);

    department = normalizeDepartment(department);

    bool found = false;
    Student* temp = head;
    int number = 1;

    while (temp != NULL) {
        if (toLowerString(temp->department) == toLowerString(department)) {
            displayStudent(temp, number);
            found = true;
        }

        temp = temp->next;
        number++;
    }

    if (!found) {
        cout << "No students found in that department.\n";
    }
}

// ================= CURRICULUM =================
void createCurriculum() {
    curriculum["Computer Science"][1][1] = {
        {"Natural Mathematics", 3},
        {"Introduction to Programming", 4},
        {"Communicative English", 3},
        {"Logic", 3}
    };

    curriculum["Computer Science"][1][2] = {
        {"Object Oriented Programming", 4},
        {"Discrete Mathematics", 3},
        {"Database Fundamentals", 3},
        {"Writing Skills", 2}
    };

    curriculum["Computer Science"][2][1] = {
        {"Data Structures and Algorithms", 4},
        {"Computer Organization", 3},
        {"Statistics", 3},
        {"Operating Systems", 3}
    };

    curriculum["Computer Science"][2][2] = {
        {"Advanced Database", 3},
        {"Computer Networks", 3},
        {"Software Engineering", 3},
        {"Numerical Analysis", 3}
    };

    curriculum["Computer Science"][3][1] = {
        {"Artificial Intelligence", 3},
        {"Web Programming", 3},
        {"Compiler Design", 3},
        {"Cyber Security", 3}
    };
}

float markToPoint(float mark) {
    if (mark >= 90) return 4.0;
    else if (mark >= 85) return 3.75;
    else if (mark >= 80) return 3.5;
    else if (mark >= 75) return 3.0;
    else if (mark >= 70) return 2.75;
    else if (mark >= 65) return 2.5;
    else if (mark >= 60) return 2.0;
    else if (mark >= 50) return 1.75;
    else if (mark >= 45) return 1.0;
    else return 0.0;
}

bool isFailed(float mark) {
    return mark < 45;
}

string getGradeLetter(float mark) {
    if (mark >= 90) return "A+";
    else if (mark >= 85) return "A";
    else if (mark >= 80) return "A-";
    else if (mark >= 75) return "B+";
    else if (mark >= 70) return "B";
    else if (mark >= 65) return "B-";
    else if (mark >= 60) return "C+";
    else if (mark >= 50) return "C";
    else if (mark >= 45) return "D";
    else return "F";
}

float calculateSemesterGPA(vector<CourseResult>& results) {
    float totalQualityPoints = 0;
    int totalCredits = 0;

    for (size_t i = 0; i < results.size(); i++) {
        totalQualityPoints += results[i].point * results[i].creditHour;
        totalCredits += results[i].creditHour;
    }

    if (totalCredits == 0) {
        return 0;
    }

    return totalQualityPoints / totalCredits;
}

bool semesterAlreadyExists(Student* student, int year, int semester) {
    for (size_t i = 0; i < student->academicResults.size(); i++) {
        if (student->academicResults[i].year == year &&
            student->academicResults[i].semester == semester) {
            return true;
        }
    }

    return false;
}

void updateCGPA(Student* student) {
    float totalQualityPoints = 0;
    int totalCredits = 0;

    for (size_t i = 0; i < student->academicResults.size(); i++) {
        if (!student->academicResults[i].repeatSemester) {
            for (size_t j = 0; j < student->academicResults[i].results.size(); j++) {
                CourseResult cr = student->academicResults[i].results[j];

                totalQualityPoints += cr.point * cr.creditHour;
                totalCredits += cr.creditHour;
            }
        }
    }

    if (totalCredits == 0) {
        student->cgpa = 0;
    }
    else {
        student->cgpa = totalQualityPoints / totalCredits;
    }

    rebuildSortedVersions();
}

// ================= ADMIN MENU =================
void adminMenu() {
    string password;

    cout << "\nEnter Admin Password: ";
    cin >> password;

    if (password != ADMIN_PASSWORD) {
        cout << "Incorrect password. Access denied.\n";
        return;
    }

    int choice;

    do {
        cout << "\n===== ADMIN STUFF =====\n";
        cout << "1. Add Academic Result\n";
        cout << "2. Update Student Basic Info\n";
        cout << "3. Delete Student\n";
        cout << "0. Back to Main Menu\n";

        choice = getIntInput("Enter choice: ");

        switch (choice) {
            case 1:
                addAcademicResult();
                break;
            case 2:
                updateStudent();
                break;
            case 3:
                deleteStudent();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ================= ADD ACADEMIC RESULT =================
void addAcademicResult() {
    int id = getIntInput("Enter student ID: ");

    Student* student = binarySearchByID(id);

    if (student == NULL) {
        cout << "Student not found.\n";
        return;
    }

    string department = normalizeDepartment(student->department);

    int year = getIntInput("Enter academic year: ");
    int semester = getIntInput("Enter semester number: ");

    if (semesterAlreadyExists(student, year, semester)) {
        cout << "Result for this year and semester already exists.\n";
        return;
    }

    if (curriculum.find(department) == curriculum.end() ||
        curriculum[department].find(year) == curriculum[department].end() ||
        curriculum[department][year].find(semester) == curriculum[department][year].end() ||
        curriculum[department][year][semester].empty()) {

        cout << "No curriculum found for this department/year/semester.\n";
        return;
    }

    vector<Course> courses = curriculum[department][year][semester];

    SemesterResult semResult;
    semResult.year = year;
    semResult.semester = semester;
    semResult.failedCourses = 0;
    semResult.repeatSemester = false;

    cout << "\nEntering results for " << department
         << " Year " << year
         << " Semester " << semester << endl;

    for (size_t i = 0; i < courses.size(); i++) {
        CourseResult cr;

        cr.courseName = courses[i].courseName;
        cr.creditHour = courses[i].creditHour;

        cout << "\n----------------------------------\n";
        cout << "Course: " << cr.courseName << endl;
        cout << "Credit Hour: " << cr.creditHour << endl;
        cout << "----------------------------------\n";

        do {
            cr.mark = getFloatInput("Enter mark between 0 and 100: ");

            if (cr.mark < 0 || cr.mark > 100) {
                cout << "Mark must be between 0 and 100.\n";
            }

        } while (cr.mark < 0 || cr.mark > 100);

        cr.point = markToPoint(cr.mark);
        cr.failed = isFailed(cr.mark);

        if (cr.failed) {
            semResult.failedCourses++;
        }

        semResult.results.push_back(cr);
    }

    semResult.semesterGPA = calculateSemesterGPA(semResult.results);

    if (semResult.failedCourses >= 4) {
        semResult.repeatSemester = true;
    }

    student->academicResults.push_back(semResult);
    updateCGPA(student);

    cout << "\n================ COURSE RESULT DETAILS ================\n";
    cout << left
         << setw(30) << "Course Name"
         << setw(10) << "Credit"
         << setw(10) << "Mark"
         << setw(10) << "Point"
         << setw(10) << "Grade"
         << setw(10) << "Status"
         << endl;

    cout << "--------------------------------------------------------\n";

    int totalCredits = 0;

    for (size_t i = 0; i < semResult.results.size(); i++) {
        totalCredits += semResult.results[i].creditHour;

        cout << left
             << setw(30) << semResult.results[i].courseName
             << setw(10) << semResult.results[i].creditHour
             << setw(10) << semResult.results[i].mark
             << setw(10) << semResult.results[i].point
             << setw(10) << getGradeLetter(semResult.results[i].mark)
             << setw(10) << (semResult.results[i].failed ? "Failed" : "Passed")
             << endl;
    }

    cout << "--------------------------------------------------------\n";
    cout << "Total Credit Hours: " << totalCredits << endl;
    cout << "Failed Courses: " << semResult.failedCourses << endl;

    if (semResult.repeatSemester) {
        cout << "Semester Status: Repeat Semester\n";
        cout << "Note: This semester GPA is NOT included in CGPA.\n";
    }
    else {
        cout << "Semester Status: Passed Semester\n";
    }

    cout << fixed << setprecision(2);
    cout << "Semester GPA: " << semResult.semesterGPA << endl;
    cout << "CGPA up to Year " << year
         << " Semester " << semester
         << ": " << student->cgpa << endl;
}

// ================= UPDATE STUDENT =================
void updateStudent() {
    int oldID = getIntInput("Enter student ID to update: ");

    Student* student = binarySearchByID(oldID);

    if (student == NULL) {
        cout << "Student not found.\n";
        return;
    }

    clearInput();

    cout << "Enter new name: ";
    getline(cin, student->name);

    cout << "Enter new department: ";
    getline(cin, student->department);

    student->department = normalizeDepartment(student->department);

    student->year = getIntInput("Enter new current year: ");

    rebuildSortedVersions();

    cout << "Student updated successfully.\n";
}

// ================= DELETE STUDENT =================
void removeFromRecentlyAdded(Student* target) {
    for (size_t i = 0; i < recentlyAdded.size(); i++) {
        if (recentlyAdded[i] == target) {
            for (size_t j = i; j < recentlyAdded.size() - 1; j++) {
                recentlyAdded[j] = recentlyAdded[j + 1];
            }

            recentlyAdded.pop_back();
            return;
        }
    }
}

void deleteStudent() {
    int id = getIntInput("Enter student ID to delete: ");

    Student* target = binarySearchByID(id);

    if (target == NULL) {
        cout << "Student not found.\n";
        return;
    }

    if (target == head && target == tail) {
        head = NULL;
        tail = NULL;
    }
    else if (target == head) {
        head = head->next;

        if (head != NULL) {
            head->prev = NULL;
        }
    }
    else if (target == tail) {
        tail = tail->prev;

        if (tail != NULL) {
            tail->next = NULL;
        }
    }
    else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    removeFromRecentlyAdded(target);

    delete target;
    studentCount--;

    rebuildSortedVersions();

    cout << "Student deleted successfully.\n";
}

// ================= SORTED VIEW =================
void viewSortedMenu() {
    int choice;

    do {
        cout << "\n===== VIEW SORTED STUDENTS =====\n";
        cout << "1. By CGPA\n";
        cout << "2. By ID Number\n";
        cout << "3. By Recently Added Students\n";
        cout << "0. Back to Main Menu\n";

        choice = getIntInput("Enter choice: ");

        switch (choice) {
            case 1:
                displaySortedByGPA();
                break;
            case 2:
                displaySortedByID();
                break;
            case 3:
                displayRecentlyAdded();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void displaySortedByID() {
    if (sortedByID.empty()) {
        cout << "No students available.\n";
        return;
    }

    cout << "\n===== STUDENTS SORTED BY ID =====\n";

    for (size_t i = 0; i < sortedByID.size(); i++) {
        displayStudent(sortedByID[i], static_cast<int>(i) + 1);
    }
}

void displaySortedByGPA() {
    if (sortedByGPA.empty()) {
        cout << "No students available.\n";
        return;
    }

    cout << "\n===== STUDENTS SORTED BY CGPA =====\n";

    for (size_t i = 0; i < sortedByGPA.size(); i++) {
        displayStudent(sortedByGPA[i], static_cast<int>(i) + 1);
    }
}

void displayRecentlyAdded() {
    if (recentlyAdded.empty()) {
        cout << "No recently added students.\n";
        return;
    }

    cout << "\n===== RECENTLY ADDED STUDENTS =====\n";

    int number = 1;

    for (int i = static_cast<int>(recentlyAdded.size()) - 1; i >= 0; i--) {
        displayStudent(recentlyAdded[i], number);
        number++;
    }
}

// ================= CAMPUS GRAPH =================
void addPath(string a, string b, int weight) {
    campusGraph[a].push_back({b, weight});
    campusGraph[b].push_back({a, weight});
}

void createCampusMap() {
    addPath("Main Gate", "Library", 4);
    addPath("Library", "Computer Lab", 5);
    addPath("Library", "Cafeteria", 3);
    addPath("Computer Lab", "Classroom Block", 4);
    addPath("Cafeteria", "Dormitory", 6);
    addPath("Dormitory", "Sports Field", 2);
    addPath("Classroom Block", "Administration", 3);
    addPath("Administration", "Clinic", 3);
}

bool buildingExists(string name) {
    for (auto building : campusGraph) {
        if (toLowerString(building.first) == toLowerString(name)) {
            return true;
        }
    }

    return false;
}

void campusNavigationMenu() {
    int choice;

    do {
        cout << "\n===== CAMPUS NAVIGATION =====\n";
        cout << "1. Display Campus Map\n";
        cout << "2. Find Shortest Path\n";
        cout << "0. Back to Main Menu\n";

        choice = getIntInput("Enter choice: ");

        switch (choice) {
            case 1:
                displayCampusMap();
                break;
            case 2:
                findShortestWeightedPath();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void displayCampusMap() {
    cout << "\n===== CAMPUS MAP =====\n";

    for (auto building : campusGraph) {
        cout << building.first << " is connected to:\n";

        for (size_t i = 0; i < building.second.size(); i++) {
            cout << "  - " << building.second[i].first
                 << " (" << building.second[i].second << " minutes)\n";
        }

        cout << endl;
    }
}

void reversePath(vector<string>& path) {
    int left = 0;
    int right = static_cast<int>(path.size()) - 1;

    while (left < right) {
        string temp = path[left];
        path[left] = path[right];
        path[right] = temp;

        left++;
        right--;
    }
}

void findShortestWeightedPath() {
    string start, destination;

    clearInput();

    cout << "Enter starting building: ";
    getline(cin, start);

    cout << "Enter destination building: ";
    getline(cin, destination);

    if (!buildingExists(start) || !buildingExists(destination)) {
        cout << "One or both buildings do not exist.\n";
        return;
    }

    string realStart = "";
    string realDestination = "";

    for (auto building : campusGraph) {
        if (toLowerString(building.first) == toLowerString(start)) {
            realStart = building.first;
        }

        if (toLowerString(building.first) == toLowerString(destination)) {
            realDestination = building.first;
        }
    }

    start = realStart;
    destination = realDestination;

    map<string, int> distance;
    map<string, string> parent;

    for (auto building : campusGraph) {
        distance[building.first] = INT_MAX;
    }

    distance[start] = 0;

    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;

    pq.push({0, start});

    while (!pq.empty()) {
        int currentDistance = pq.top().first;
        string current = pq.top().second;
        pq.pop();

        if (currentDistance > distance[current]) {
            continue;
        }

        for (size_t i = 0; i < campusGraph[current].size(); i++) {
            string nextBuilding = campusGraph[current][i].first;
            int weight = campusGraph[current][i].second;

            if (distance[current] != INT_MAX &&
                distance[current] + weight < distance[nextBuilding]) {

                distance[nextBuilding] = distance[current] + weight;
                parent[nextBuilding] = current;
                pq.push({distance[nextBuilding], nextBuilding});
            }
        }
    }

    if (distance[destination] == INT_MAX) {
        cout << "No path found.\n";
        return;
    }

    vector<string> path;
    string current = destination;

    while (current != start) {
        path.push_back(current);
        current = parent[current];
    }

    path.push_back(start);
    reversePath(path);

    cout << "\nShortest Path:\n";

    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i];

        if (i != path.size() - 1) {
            cout << " -> ";
        }
    }

    cout << "\nTotal walking time: " << distance[destination] << " minutes\n";
}

// ================= MAIN MENU =================
void mainMenu() {
    int choice;

    do {
        cout << "\n===== STUDENT ACADEMIC RECORD & CAMPUS NAVIGATOR =====\n";
        cout << "Total Students: " << studentCount << endl;
        cout << "======================================================\n";
        cout << "1. Add Student\n";
        cout << "2. Traverse Through Students\n";
        cout << "3. Search Student\n";
        cout << "4. Admin Stuff\n";
        cout << "5. View Sorted Students\n";
        cout << "6. Campus Navigation\n";
        cout << "7. Academic Structure Tree\n";
        cout << "0. Exit\n";

        choice = getIntInput("Enter choice: ");

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                traverseMenu();
                break;
            case 3:
                searchMenu();
                break;
            case 4:
                adminMenu();
                break;
            case 5:
                viewSortedMenu();
                break;
            case 6:
                campusNavigationMenu();
                break;
            case 7:
                academicTreeMenu();
                break;
            case 0:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ================= MAIN =================
int main() {
    createCurriculum();
    createCampusMap();
    createAcademicTree();

    mainMenu();

    return 0;
}