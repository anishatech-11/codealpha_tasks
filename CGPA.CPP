#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of courses taken: ";
    cin >> n;

    vector<string> courseGrades(n);
    vector<double> creditHours(n);

    double totalCredits = 0.0;
    double totalGradePoints = 0.0;

    cout << "\nEnter grade and credit hours for each course:\n";

    for (int i = 0; i < n; i++) {
        cout << "Course " << i + 1 << " grade (e.g., A, B+, C): ";
        cin >> courseGrades[i];
        cout << "Course " << i + 1 << " credit hours: ";
        cin >> creditHours[i];

        double gradePoint;

        // Convert letter grade to grade points
        if (courseGrades[i] == "A" || courseGrades[i] == "a")
            gradePoint = 4.0;
        else if (courseGrades[i] == "A-" || courseGrades[i] == "a-")
            gradePoint = 3.7;
        else if (courseGrades[i] == "B+" || courseGrades[i] == "b+")
            gradePoint = 3.3;
        else if (courseGrades[i] == "B" || courseGrades[i] == "b")
            gradePoint = 3.0;
        else if (courseGrades[i] == "B-" || courseGrades[i] == "b-")
            gradePoint = 2.7;
        else if (courseGrades[i] == "C+" || courseGrades[i] == "c+")
            gradePoint = 2.3;
        else if (courseGrades[i] == "C" || courseGrades[i] == "c")
            gradePoint = 2.0;
        else if (courseGrades[i] == "D" || courseGrades[i] == "d")
            gradePoint = 1.0;
        else // F or invalid
            gradePoint = 0.0;

        totalCredits += creditHours[i];
        totalGradePoints += (gradePoint * creditHours[i]);
    }

    // Calculate CGPA
    double cgpa = 0.0;
    if (totalCredits != 0)
        cgpa = totalGradePoints / totalCredits;

    // Display results
    cout << "\n-----------------------------\n";
    cout << "Course Details:\n";
    for (int i = 0; i < n; i++) {
        cout << "Course " << i + 1 << ": Grade = " << courseGrades[i]
             << ", Credit Hours = " << creditHours[i] << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal Credits: " << totalCredits << "\n";
    cout << "Total Grade Points: " << totalGradePoints << "\n";
    cout << "Final CGPA: " << cgpa << "\n";

    return 0;
}
