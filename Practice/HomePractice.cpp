//#include <cmath>
//#include <string>
//#include <iostream>
//#include <iomanip>
//using namespace std;
//
//int main()
//{
	//double n = 3.141653;
	//cout << setprecision(2);
	//cout << n;

	//with fixed it displays 2 digits after decimal
		//without it; displays only first 2 digits

	//cout << setw(10) << 25 << 30;  gives 10 width space then displays
	

	//cout << left << setw(10) << 25;  space on left
	//cout << right << setw(10) << 25; space on right


	//cout << setfill('*') << setw(10) << 25;   fills unknown space with '*'




		//double negative_decimal = -45.67;
		//int negative_integer = -12;

		//// Using std::abs from <cmath>
		//cout << "Absolute of " << negative_decimal << " is " << abs(negative_decimal) << "\n"; // Output: 45.67
		//cout << "Absolute of " << negative_integer << " is " << abs(negative_integer) << "\n"; // Output: 12

		//// Using std::fabs for floating-point explicitly
		//cout << "Using fabs: " << fabs(negative_decimal) << "\n"; // Output: 45.67

	//int x = 7;
	//int y = 2;

	//cout << x / y << endl;
	//cout << x % y << endl;
	//cout << static_cast<double>(x) / y;
	

	//string word = "Computer";
	//cout << word.length();
	//cout << word.size();


	//int x = 10;
	//cout << sizeof(x);


	//void bubbleSort(int arr[], int size)
	//{
	//	for (int i = 0; i < size - 1; i++)
	//	{
	//		for (int j = 0; j < size - i - 1; j++)
	//		{
	//			if (arr[j] > arr[j + 1])
	//			{
	//				int temp = arr[j];

	//				arr[j] = arr[j + 1];

	//				arr[j + 1] = temp;
	//			}
	//		}
	//	}
	//}

	//recursive
	//returnType functionName(parameters)
	//{
	//	if (baseCondition)
	//	{
	//		return baseValue;
	//	}

	//	return functionName(smallerInput);
	//}




#include <iostream>
#include <string>
#include <iomanip>
    using namespace std;

    const int MAX_STUDENTS = 20;
    const int COURSES = 6;

    string courseCodes[COURSES] =
    {
        "CS101", "CS102", "MATH101",
        "ENG101", "CS201", "STAT101"
    };

    string courseNames[COURSES] =
    {
        "Programming I", "Programming II", "Calculus I",
        "Academic English", "Data Structures", "Statistics"
    };

    int credits[COURSES] = { 3, 4, 3, 2, 4, 3 };
    int capacity[COURSES] = { 3, 3, 4, 4, 2, 3 };
    int timeSlot[COURSES] = { 1, 2, 1, 3, 2, 3 };

    // -1 means no prerequisite
    int prerequisite[COURSES] = { -1, 0, -1, -1, 1, -1 };

    int studentIDs[MAX_STUDENTS];
    string studentNames[MAX_STUDENTS];

    bool registered[MAX_STUDENTS][COURSES];
    int marks[MAX_STUDENTS][COURSES];

    int studentCount = 0;


    // ---------- Search Functions ----------

    int findStudent(int id)
    {
        for (int s = 0; s < studentCount; s++)
        {
            if (studentIDs[s] == id)
                return s;
        }

        return -1;
    }

    int findCourse(string code)
    {
        for (int c = 0; c < COURSES; c++)
        {
            if (courseCodes[c] == code)
                return c;
        }

        return -1;
    }


    // ---------- Course Enrollment Count ----------

    int enrollmentCount(int courseIndex)
    {
        int count = 0;

        for (int s = 0; s < studentCount; s++)
        {
            if (registered[s][courseIndex])
                count++;
        }

        return count;
    }


    // ---------- GPA Functions ----------

    double gradePoint(int mark)
    {
        if (mark >= 85)
            return 4.0;
        else if (mark >= 75)
            return 3.0;
        else if (mark >= 65)
            return 2.0;
        else if (mark >= 50)
            return 1.0;
        else
            return 0.0;
    }

    double calculateGPA(int studentIndex)
    {
        double weightedPoints = 0;
        int totalCredits = 0;

        for (int c = 0; c < COURSES; c++)
        {
            if (registered[studentIndex][c] &&
                marks[studentIndex][c] != -1)
            {
                weightedPoints +=
                    gradePoint(marks[studentIndex][c]) * credits[c];

                totalCredits += credits[c];
            }
        }

        if (totalCredits == 0)
            return 0.0;

        return weightedPoints / totalCredits;
    }


    // ---------- Display Courses ----------

    void displayCourses()
    {
        cout << "\nAvailable Courses\n";

        for (int c = 0; c < COURSES; c++)
        {
            cout << courseCodes[c] << " - "
                << courseNames[c]
                << " | Credits: " << credits[c]
                << " | Enrolled: " << enrollmentCount(c)
                << "/" << capacity[c]
                << " | Time slot: " << timeSlot[c];

            if (prerequisite[c] != -1)
            {
                cout << " | Prerequisite: "
                    << courseCodes[prerequisite[c]];
            }

            cout << endl;
        }
    }


    // ---------- Add Student ----------

    void addStudent()
    {
        if (studentCount == MAX_STUDENTS)
        {
            cout << "Student capacity is full.\n";
            return;
        }

        int id;
        cout << "Enter student ID: ";
        cin >> id;

        if (findStudent(id) != -1)
        {
            cout << "That student ID already exists.\n";
            return;
        }

        int s = studentCount;

        studentIDs[s] = id;

        cout << "Enter student name (one word): ";
        cin >> studentNames[s];

        for (int c = 0; c < COURSES; c++)
        {
            registered[s][c] = false;
            marks[s][c] = -1;
        }

        studentCount++;

        cout << "Student added.\n";
    }


    // ---------- Register Student ----------

    void registerCourse()
    {
        int id;
        string code;

        cout << "Enter student ID: ";
        cin >> id;

        int s = findStudent(id);

        if (s == -1)
        {
            cout << "Student not found.\n";
            return;
        }

        displayCourses();

        cout << "Enter course code: ";
        cin >> code;

        int c = findCourse(code);

        if (c == -1)
        {
            cout << "Course not found.\n";
            return;
        }

        if (registered[s][c])
        {
            cout << "Student is already registered in this course.\n";
            return;
        }

        if (enrollmentCount(c) >= capacity[c])
        {
            cout << "Course is full.\n";
            return;
        }

        // Check timetable conflict
        for (int other = 0; other < COURSES; other++)
        {
            if (registered[s][other] &&
                timeSlot[other] == timeSlot[c])
            {
                cout << "Timetable conflict with "
                    << courseCodes[other] << ".\n";
                return;
            }
        }

        // Check prerequisite
        int pre = prerequisite[c];

        if (pre != -1)
        {
            if (!registered[s][pre] ||
                marks[s][pre] == -1 ||
                marks[s][pre] < 50)
            {
                cout << "Prerequisite not completed with a passing mark.\n";
                return;
            }
        }

        registered[s][c] = true;
        marks[s][c] = -1;

        cout << "Registration successful.\n";
    }


    // ---------- Drop Course ----------

    void dropCourse()
    {
        int id;
        string code;

        cout << "Enter student ID: ";
        cin >> id;

        int s = findStudent(id);

        if (s == -1)
        {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter course code to drop: ";
        cin >> code;

        int c = findCourse(code);

        if (c == -1)
        {
            cout << "Course not found.\n";
            return;
        }

        if (!registered[s][c])
        {
            cout << "Student is not registered in that course.\n";
            return;
        }

        registered[s][c] = false;
        marks[s][c] = -1;

        cout << "Course dropped.\n";
    }


    // ---------- Enter Marks ----------

    void enterMark()
    {
        int id;
        string code;
        int mark;

        cout << "Enter student ID: ";
        cin >> id;

        int s = findStudent(id);

        if (s == -1)
        {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter course code: ";
        cin >> code;

        int c = findCourse(code);

        if (c == -1)
        {
            cout << "Course not found.\n";
            return;
        }

        if (!registered[s][c])
        {
            cout << "Student is not registered in this course.\n";
            return;
        }

        cout << "Enter mark (0-100): ";
        cin >> mark;

        if (mark < 0 || mark > 100)
        {
            cout << "Invalid mark.\n";
            return;
        }

        marks[s][c] = mark;

        cout << "Mark saved.\n";
    }


    // ---------- Student Transcript ----------

    void displayTranscript()
    {
        int id;

        cout << "Enter student ID: ";
        cin >> id;

        int s = findStudent(id);

        if (s == -1)
        {
            cout << "Student not found.\n";
            return;
        }

        cout << "\nTranscript for " << studentNames[s] << endl;

        int totalCredits = 0;

        for (int c = 0; c < COURSES; c++)
        {
            if (registered[s][c])
            {
                cout << courseCodes[c] << " - "
                    << courseNames[c] << " | ";

                if (marks[s][c] == -1)
                    cout << "Mark pending";
                else
                    cout << "Mark: " << marks[s][c];

                cout << " | Credits: " << credits[c] << endl;

                totalCredits += credits[c];
            }
        }

        cout << "Registered credits: " << totalCredits << endl;
        cout << fixed << setprecision(2);
        cout << "GPA: " << calculateGPA(s) << endl;
    }


    // ---------- Sort Students by GPA ----------

    void sortStudentsByGPA()
    {
        for (int pass = 0; pass < studentCount - 1; pass++)
        {
            for (int s = 0; s < studentCount - 1 - pass; s++)
            {
                if (calculateGPA(s) < calculateGPA(s + 1))
                {
                    // Swap student ID
                    int tempID = studentIDs[s];
                    studentIDs[s] = studentIDs[s + 1];
                    studentIDs[s + 1] = tempID;

                    // Swap name
                    string tempName = studentNames[s];
                    studentNames[s] = studentNames[s + 1];
                    studentNames[s + 1] = tempName;

                    // Swap all course registrations and marks
                    for (int c = 0; c < COURSES; c++)
                    {
                        bool tempReg = registered[s][c];
                        registered[s][c] = registered[s + 1][c];
                        registered[s + 1][c] = tempReg;

                        int tempMark = marks[s][c];
                        marks[s][c] = marks[s + 1][c];
                        marks[s + 1][c] = tempMark;
                    }
                }
            }
        }

        cout << "Students sorted by GPA, highest first.\n";
    }


    // ---------- Course with Highest Enrollment ----------

    void displayMostEnrolledCourse()
    {
        int highestCourse = 0;

        for (int c = 1; c < COURSES; c++)
        {
            if (enrollmentCount(c) > enrollmentCount(highestCourse))
                highestCourse = c;
        }

        cout << "Most enrolled course: "
            << courseCodes[highestCourse] << " - "
            << courseNames[highestCourse] << endl;

        cout << "Enrollment: "
            << enrollmentCount(highestCourse) << endl;
    }


    // ---------- Main ----------

    int main()
    {
        int choice;

        do
        {
            cout << "\n===== UNIVERSITY REGISTRATION =====\n";
            cout << "1. Add student\n";
            cout << "2. Display courses\n";
            cout << "3. Register for course\n";
            cout << "4. Drop course\n";
            cout << "5. Enter mark\n";
            cout << "6. Search/display transcript\n";
            cout << "7. Sort students by GPA\n";
            cout << "8. Show most enrolled course\n";
            cout << "9. Exit\n";

            cout << "Choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
                addStudent();
                break;

            case 2:
                displayCourses();
                break;

            case 3:
                registerCourse();
                break;

            case 4:
                dropCourse();
                break;

            case 5:
                enterMark();
                break;

            case 6:
                displayTranscript();
                break;

            case 7:
                sortStudentsByGPA();
                break;

            case 8:
                displayMostEnrolledCourse();
                break;

            case 9:
                cout << "Exiting.\n";
                break;

            default:
                cout << "Invalid choice.\n";
            }

        } while (choice != 9);

        return 0;
    }





















//}