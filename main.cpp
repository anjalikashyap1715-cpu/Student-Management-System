
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
using namespace std;

// Structure to store student information
class Student
{
public:
    int rollNo;
    string name;
    string course;
    double marks;
};

// Global vector to store student records
vector<Student> students;

// Function to get valid integer input
int getInteger(string message)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            return value;
        }

        cout << "Invalid input! Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Function to get valid marks
double getMarks()
{
    double marks;

    while (true)
    {
        cout << "Enter marks (0-100): ";

        if (cin >> marks && marks >= 0 && marks <= 100)
        {
            return marks;
        }

        cout << "Invalid marks! Please enter between 0 and 100.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Function to get text input
string getText(string message)
{
    string value;

    cout << message;
    getline(cin >> ws, value);

    return value;
}

// Function to save records in a file
void saveStudents()
{
    ofstream file("students.txt");

    if (!file)
    {
        cout << "Error saving student records!\n";
        return;
    }

    for (const Student &s : students)
    {
        file << s.rollNo << " "
             << quoted(s.name) << " "
             << quoted(s.course) << " "
             << s.marks << "\n";
    }

    file.close();
}

// Function to load records from a file
void loadStudents()
{
    ifstream file("students.txt");

    if (!file)
    {
        return;
    }

    Student s;

    while (file >> s.rollNo
                >> quoted(s.name)
                >> quoted(s.course)
                >> s.marks)
    {
        students.push_back(s);
    }

    file.close();
}

// Function to calculate grade
string calculateGrade(double marks)
{
    if (marks >= 90)
        return "A+";
    else if (marks >= 80)
        return "A";
    else if (marks >= 70)
        return "B";
    else if (marks >= 60)
        return "C";
    else if (marks >= 50)
        return "D";
    else
        return "F";
}

// Function to add a student
void addStudent()
{
    Student s;

    cout << "\n========== ADD STUDENT ==========\n";

    s.rollNo = getInteger("Enter Roll Number: ");

    if (s.rollNo <= 0)
    {
        cout << "Roll number must be positive!\n";
        return;
    }

    for (const Student &student : students)
    {
        if (student.rollNo == s.rollNo)
        {
            cout << "Roll number already exists!\n";
            return;
        }
    }

    s.name = getText("Enter Student Name: ");
    s.course = getText("Enter Course Name: ");
    s.marks = getMarks();

    students.push_back(s);

    saveStudents();

    cout << "\nStudent added successfully!\n";
}

// Function to display all students
void viewStudents()
{
    cout << "\n========== ALL STUDENTS ==========\n";

    if (students.empty())
    {
        cout << "No student records found!\n";
        return;
    }

    cout << left
         << setw(12) << "Roll No"
         << setw(22) << "Name"
         << setw(20) << "Course"
         << setw(12) << "Marks"
         << "Grade\n";

    cout << string(75, '-') << "\n";

    for (const Student &s : students)
    {
        cout << left
             << setw(12) << s.rollNo
             << setw(22) << s.name
             << setw(20) << s.course
             << setw(12) << fixed << setprecision(2) << s.marks
             << calculateGrade(s.marks) << "\n";
    }
}

// Function to search for a student
void searchStudent()
{
    cout << "\n========== SEARCH STUDENT ==========\n";

    int roll = getInteger("Enter Roll Number: ");

    for (const Student &s : students)
    {
        if (s.rollNo == roll)
        {
            cout << "\nStudent Found!\n";
            cout << "Roll Number: " << s.rollNo << "\n";
            cout << "Name: " << s.name << "\n";
            cout << "Course: " << s.course << "\n";
            cout << "Marks: " << s.marks << "\n";
            cout << "Grade: " << calculateGrade(s.marks) << "\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// Function to update student details
void updateStudent()
{
    cout << "\n========== UPDATE STUDENT ==========\n";

    int roll = getInteger("Enter Roll Number: ");

    for (Student &s : students)
    {
        if (s.rollNo == roll)
        {
            cout << "\nEnter New Details:\n";

            s.name = getText("Enter New Name: ");
            s.course = getText("Enter New Course: ");
            s.marks = getMarks();

            saveStudents();

            cout << "\nStudent updated successfully!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// Function to delete a student
void deleteStudent()
{
    cout << "\n========== DELETE STUDENT ==========\n";

    int roll = getInteger("Enter Roll Number: ");

    auto it = find_if(students.begin(), students.end(),
        [roll](const Student &s)
        {
            return s.rollNo == roll;
        });

    if (it != students.end())
    {
        students.erase(it);
        saveStudents();

        cout << "Student deleted successfully!\n";
    }
    else
    {
        cout << "Student not found!\n";
    }
}

// Function to calculate percentage and grade
void calculateStudentGrade()
{
    cout << "\n========== GRADE CALCULATOR ==========\n";

    int roll = getInteger("Enter Roll Number: ");

    for (const Student &s : students)
    {
        if (s.rollNo == roll)
        {
            cout << "\nStudent Name: " << s.name << "\n";
            cout << "Marks: " << s.marks << "/100\n";
            cout << "Percentage: " << s.marks << "%\n";
            cout << "Grade: " << calculateGrade(s.marks) << "\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// Main function
int main()
{
    loadStudents();

    int choice;

    do
    {
        cout << "\n";
        cout << "========================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "========================================\n";

        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Calculate Grade\n";
        cout << "7. Exit\n";

        cout << "========================================\n";

        choice = getInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                calculateStudentGrade();
                break;

            case 7:
                cout << "\nThank you for using Student Management System!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 7);

    return 0;
}
