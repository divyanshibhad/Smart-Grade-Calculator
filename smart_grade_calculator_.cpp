#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

// =====================================================
// STRUCTURE
// =====================================================

struct Subject
{
    string name;
    float marks;
    int credits;
    char grade;
    float gradePoint;
};


// =====================================================
// ABSTRACTION
// =====================================================

class Result
{
public:
    virtual void displayResult() const = 0;

    virtual ~Result()
    {
    }
};


// =====================================================
// BASE CLASS - ENCAPSULATION
// =====================================================

class Student : public Result
{
private:
    string name;
    string rollNo;
    string branch;
    int semester;

protected:
    // Protected members can be accessed by derived class
    float sgpa;
    float cgpa;

public:

    // =================================================
    // CONSTRUCTOR
    // =================================================

    Student()
    {
        name = "";
        rollNo = "";
        branch = "";
        semester = 0;
        sgpa = 0;
        cgpa = 0;
    }

    // =================================================
    // SETTERS - ENCAPSULATION
    // =================================================

    void setName(const string& studentName)
    {
        name = studentName;
    }

    void setRollNo(const string& studentRollNo)
    {
        rollNo = studentRollNo;
    }

    void setBranch(const string& studentBranch)
    {
        branch = studentBranch;
    }

    void setSemester(int studentSemester)
    {
        if (studentSemester <= 0)
        {
            throw invalid_argument(
                "Semester must be greater than 0."
            );
        }

        semester = studentSemester;
    }

    // =================================================
    // GETTERS
    // =================================================

    string getName() const
    {
        return name;
    }

    string getRollNo() const
    {
        return rollNo;
    }

    string getBranch() const
    {
        return branch;
    }

    int getSemester() const
    {
        return semester;
    }

    float getSGPA() const
    {
        return sgpa;
    }

    float getCGPA() const
    {
        return cgpa;
    }

    // =================================================
    // POLYMORPHISM
    // =================================================

    virtual void displayResult() const override
    {
        cout << "\nStudent Name : " << name;
        cout << "\nRoll Number  : " << rollNo;
        cout << "\nBranch       : " << branch;
        cout << "\nSemester     : " << semester;
    }

    // =================================================
    // VIRTUAL DESTRUCTOR
    // =================================================

    virtual ~Student()
    {
    }
};


// =====================================================
// DERIVED CLASS - INHERITANCE
// =====================================================

class CollegeStudent : public Student
{
private:

    // POINTER + DYNAMIC MEMORY
    Subject* subjects;

    int subjectCount;

public:

    // =================================================
    // CONSTRUCTOR
    // =================================================

    CollegeStudent(int count)
    {
        if (count <= 0)
        {
            throw invalid_argument(
                "Number of subjects must be greater than 0."
            );
        }

        subjectCount = count;

        // Dynamic memory allocation
        subjects = new Subject[subjectCount];

        for (int i = 0; i < subjectCount; i++)
        {
            subjects[i].marks = 0;
            subjects[i].credits = 0;
            subjects[i].grade = 'F';
            subjects[i].gradePoint = 0;
        }
    }


    // =================================================
    // DESTRUCTOR
    // =================================================

    ~CollegeStudent()
    {
        // Release dynamic memory
        delete[] subjects;
        subjects = nullptr;
    }


    // =================================================
    // FUNCTION
    // =================================================

    char calculateGrade(float marks)
    {
        if (marks >= 90)
            return 'A';

        else if (marks >= 80)
            return 'B';

        else if (marks >= 70)
            return 'C';

        else if (marks >= 60)
            return 'D';

        else if (marks >= 50)
            return 'E';

        else
            return 'F';
    }


    // =================================================
    // FUNCTION
    // =================================================

    float calculateGradePoint(float marks)
    {
        if (marks >= 90)
            return 10;

        else if (marks >= 80)
            return 9;

        else if (marks >= 70)
            return 8;

        else if (marks >= 60)
            return 7;

        else if (marks >= 50)
            return 6;

        else if (marks >= 40)
            return 5;

        else
            return 0;
    }


    // =================================================
    // REFERENCE
    // =================================================

    void enterSubjectData(Subject& subject, int number)
    {
        cout << "\nSubject " << number << endl;

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        cout << "Enter subject name: ";
        getline(cin, subject.name);

        // MARKS VALIDATION
        while (true)
        {
            cout << "Enter marks (0-100): ";

            if (cin >> subject.marks)
            {
                if (subject.marks >= 0 &&
                    subject.marks <= 100)
                {
                    break;
                }

                cout << "Invalid marks! "
                     << "Enter between 0 and 100.\n";
            }
            else
            {
                cout << "Invalid input! "
                     << "Enter numeric marks.\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
            }
        }


        // CREDIT VALIDATION
        while (true)
        {
            cout << "Enter credits: ";

            if (cin >> subject.credits &&
                subject.credits > 0)
            {
                break;
            }

            cout << "Invalid credits!\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );
        }


        subject.grade =
            calculateGrade(subject.marks);

        subject.gradePoint =
            calculateGradePoint(subject.marks);
    }


    // =================================================
    // ENTER ALL SUBJECTS
    // =================================================

    void enterSubjects()
    {
        for (int i = 0; i < subjectCount; i++)
        {
            enterSubjectData(subjects[i], i + 1);
        }
    }


    // =================================================
    // SGPA CALCULATION
    // =================================================

    void calculateSGPA()
    {
        float totalCreditPoints = 0;
        int totalCredits = 0;

        for (int i = 0; i < subjectCount; i++)
        {
            totalCreditPoints +=
                subjects[i].gradePoint *
                subjects[i].credits;

            totalCredits += subjects[i].credits;
        }

        if (totalCredits == 0)
        {
            throw runtime_error(
                "Total credits cannot be zero."
            );
        }

        sgpa =
            totalCreditPoints /
            totalCredits;
    }


    // =================================================
    // CGPA CALCULATION
    // =================================================

    void calculateCGPA(
        float previousCGPA,
        int previousSemesters)
    {
        if (previousSemesters < 0)
        {
            throw invalid_argument(
                "Invalid number of semesters."
            );
        }

        if (previousSemesters == 0)
        {
            cgpa = sgpa;
        }
        else
        {
            cgpa =
                ((previousCGPA *
                  previousSemesters)
                  + sgpa)
                /
                (previousSemesters + 1);
        }
    }


    // =================================================
    // DISPLAY RESULT
    // =================================================

    void displayResult() const override
    {
        cout << "\n\n";
        cout << "============================================\n";
        cout << "              STUDENT RESULT\n";
        cout << "============================================\n";

        cout << "Name       : " << getName() << endl;
        cout << "Roll No    : " << getRollNo() << endl;
        cout << "Branch     : " << getBranch() << endl;
        cout << "Semester   : " << getSemester() << endl;

        cout << "\n--------------- SUBJECTS ------------------\n";

        cout << left
             << setw(20) << "Subject"
             << setw(10) << "Marks"
             << setw(10) << "Credits"
             << setw(10) << "Grade"
             << setw(12) << "Point"
             << endl;

        cout << "------------------------------------------------------------\n";

        for (int i = 0; i < subjectCount; i++)
        {
            cout << left
                 << setw(20) << subjects[i].name
                 << setw(10) << subjects[i].marks
                 << setw(10) << subjects[i].credits
                 << setw(10) << subjects[i].grade
                 << setw(12) << subjects[i].gradePoint
                 << endl;
        }

        cout << "\nSGPA : "
             << fixed << setprecision(2)
             << sgpa << endl;

        cout << "CGPA : "
             << fixed << setprecision(2)
             << cgpa << endl;

        if (sgpa >= 5.0)
            cout << "Result: PASS\n";
        else
            cout << "Result: FAIL\n";

        cout << "============================================\n";
    }


    // =================================================
    // FILE HANDLING
    // =================================================

    void saveToFile() const
    {
        ofstream file(
            "student_results.txt",
            ios::app
        );

        if (!file)
        {
            throw runtime_error(
                "Unable to open result file."
            );
        }

        file << "============================================\n";

        file << "Name: "
             << getName() << endl;

        file << "Roll Number: "
             << getRollNo() << endl;

        file << "Branch: "
             << getBranch() << endl;

        file << "Semester: "
             << getSemester() << endl;

        file << "\nSubjects:\n";

        for (int i = 0; i < subjectCount; i++)
        {
            file << subjects[i].name
                 << " | Marks: "
                 << subjects[i].marks
                 << " | Credits: "
                 << subjects[i].credits
                 << " | Grade: "
                 << subjects[i].grade
                 << " | Grade Point: "
                 << subjects[i].gradePoint
                 << endl;
        }

        file << "SGPA: "
             << fixed << setprecision(2)
             << sgpa << endl;

        file << "CGPA: "
             << fixed << setprecision(2)
             << cgpa << endl;

        file << "============================================\n\n";

        file.close();
    }
};


// =====================================================
// SEARCH RESULT FROM FILE
// =====================================================

void searchStudent()
{
    string roll;

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    cout << "Enter Roll Number: ";
    getline(cin, roll);

    ifstream file("student_results.txt");

    if (!file)
    {
        cout << "\nNo result history found.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line))
    {
        if (line.find("Roll Number: " + roll)
            != string::npos)
        {
            found = true;

            cout << "\n========== STUDENT FOUND ==========\n";

            cout << line << endl;

            while (getline(file, line))
            {
                cout << line << endl;

                if (line.find("============================================")
                    != string::npos)
                {
                    break;
                }
            }

            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nStudent not found!\n";
    }
}


// =====================================================
// SHOW RESULT HISTORY
// =====================================================

void showHistory()
{
    ifstream file("student_results.txt");

    if (!file)
    {
        cout << "\nNo result history available.\n";
        return;
    }

    string line;

    cout << "\n========== RESULT HISTORY ==========\n\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}


// =====================================================
// MAIN FUNCTION
// =====================================================

int main()
{
    int choice;

    cout << "\n";
    cout << "============================================\n";
    cout << "          SMART GRADE CALCULATOR\n";
    cout << "        STUDENT RESULT MANAGEMENT\n";
    cout << "============================================\n";

    while (true)
    {
        cout << "\n";
        cout << "--------------- MENU ----------------\n";
        cout << "1. Add Student Result\n";
        cout << "2. Search Student\n";
        cout << "3. View Result History\n";
        cout << "4. Exit\n";
        cout << "-------------------------------------\n";

        cout << "Enter choice: ";

        try
        {
            if (!(cin >> choice))
            {
                throw invalid_argument(
                    "Choice must be a number."
                );
            }

            switch (choice)
            {
                case 1:
                {
                    int numberOfSubjects;

                    cout << "\nEnter number of subjects: ";

                    if (!(cin >> numberOfSubjects))
                    {
                        throw invalid_argument(
                            "Number of subjects must be numeric."
                        );
                    }

                    // OBJECT CREATED
                    CollegeStudent student(
                        numberOfSubjects
                    );

                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    string name;
                    string roll;
                    string branch;
                    int semester;

                    cout << "\n========== STUDENT INFORMATION ==========\n";

                    cout << "Enter name: ";
                    getline(cin, name);

                    cout << "Enter roll number: ";
                    getline(cin, roll);

                    cout << "Enter branch: ";
                    getline(cin, branch);

                    cout << "Enter semester: ";
                    cin >> semester;

                    student.setName(name);
                    student.setRollNo(roll);
                    student.setBranch(branch);
                    student.setSemester(semester);

                    student.enterSubjects();

                    student.calculateSGPA();

                    int previousSemesters;
                    float previousCGPA = 0;

                    cout << "\nEnter number of previous semesters: ";
                    cin >> previousSemesters;

                    if (previousSemesters > 0)
                    {
                        cout << "Enter previous CGPA: ";
                        cin >> previousCGPA;

                        if (previousCGPA < 0 ||
                            previousCGPA > 10)
                        {
                            throw invalid_argument(
                                "CGPA must be between 0 and 10."
                            );
                        }
                    }

                    student.calculateCGPA(
                        previousCGPA,
                        previousSemesters
                    );

                    // POLYMORPHISM
                    Result* resultPointer = &student;

                    resultPointer->displayResult();

                    student.saveToFile();

                    cout << "\nResult saved successfully!\n";

                    break;
                }


                case 2:
                {
                    searchStudent();
                    break;
                }


                case 3:
                {
                    showHistory();
                    break;
                }


                case 4:
                {
                    cout << "\nThank you for using "
                         << "Smart Grade Calculator!\n";

                    return 0;
                }


                default:
                {
                    cout << "\nInvalid choice! "
                         << "Please select 1-4.\n";
                }
            }
        }

        catch (const exception& e)
        {
            cout << "\nERROR: "
                 << e.what()
                 << endl;

            cout << "Please try again.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );
        }
    }

    return 0;
}
