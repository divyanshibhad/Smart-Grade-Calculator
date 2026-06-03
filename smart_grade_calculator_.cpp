#include <iostream>
using namespace std;
int main() {
    int subjects;
    float marks, total = 0, average;
    char grade;
    cout << "=====smart grade calculator=====" << endl;
    cout << "Enter number of subjects:" << endl;
    cin >> subjects;
    
    for(int i = 1; i <= subjects; i++) {
        cout << " Enter marks for subject " << i << ":";
        cin >> marks;
        if (marks < 0 || marks > 100) {
            cout << "invalid marks!" << endl;
            i--;
            continue;

        } 
        total += marks;
    }
    average = total/subjects;
    if (average >=90)
        grade = 'A';
        else if (average >= 80)
        grade = 'B';
        else if (average >= 70)
        grade = 'C';
        else if (average >= 60)
        grade = 'D';
        else 
        grade = 'F';
        cout << "=======result======" << endl;
        cout << "total marks = " << total << endl;
        cout << "average = " << average << endl;
        cout << "grade = "   << grade << endl;
    
        if (grade == 'F')
        cout << "Fail" << endl;
        else
        cout << "pass" << endl;
        return 0;
 }