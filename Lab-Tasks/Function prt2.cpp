#include<iostream>
using namespace std;

//void displaymssg()
//{
//	cout << "this is being displayed from function\n";
//}
//int total()
//{
//	int total = 5000;
//	//cout <<"total is "<< total<<endl ; 
//	//return total;
//}
//int main()
//{
//	displaymssg();
//	cout << total();
//	return 0;
//}

//int visits;
//
//void increment()
//{
//	visits += 1;
//}
// void display()
//{
//	cout << "Visits are " << visits << endl;
//}
//int main()
//{
//	int visits;
//	cin >> visits;
//
//		increment();
//		increment();
//		increment();
//		increment();
//		display();
//	return 0;
//}


//const int FEE = 500;
//int totalpayable(int a)
//{
//	int total = 0;
//	total = a + FEE;
//	return total;
//}
//int main()
//{
//	int a;
//	cout << "What are your course fee?:";
//		cin >> a;
//		cout << endl<< totalpayable(a);
//		return 0;
//}


//bool isValidMarks(int marks)
//{
//	if (marks > 0 && marks <= 100)
//		marks = true;
//	else marks = false;
//	return marks;
//
//}
//int main()
//{
//	int num;
//	cout << "Enter marks:";
//	cin >> num;
//	cout << isValidMarks(num);
//	return 0;
//}


//bool isPositive(int num)
//{
//	if (num > 0)
//	{
//		num = true;
//	}
//	else
//		num = false;
//	return num;
//}
//int main()
//{
//	int a, count=0,result;
//	cout << "Enter a number i will tell if its positive or not:";
//	for (int i = 1;i <= 5;i++)
//	{
//		cin >> a;
//		result=isPositive(a);
//		if (result == true)
//		{
//			count += 1;
//		}
//	}
//	
//	cout << endl << count << endl;
//	return 0;
//}

//void swap(int& a, int& b)
//{
//	int box;
//	box = a;
//	a = b;
//	b = box;
//	cout << " a is " << a << " \nb is " << b;
//}
//int main()
//{
//	int a, b;
//	cout << "Enter two numbers:";
//		cin >> a >> b;
//		cout << " a is " << a << " \n b is " << b << endl;
//		swap(a, b);
//		return 0;
//}


//int bonusbyvalue(int a)
//{
//	a += 5;
//	return a;
//}
//int bonusbyref(int& b)
//{
//	b += 5;
//	return b;
//}
//int main()
//{
//	int a=70,b=70;
//	cout<<bonusbyvalue(a)<<endl;
//	cout << bonusbyref(b);
//	cout << endl << a;
//	cout << endl << b;
//	return 0;
//}

//const double PI = 3.141527;
//double calculatearea(double a)
//{
//	double area = 0;
//	area=a* a;
//	return area;
//
//}
//double calculatearea(double l, double w)
//{
//	double area = 0;
//	area = l * w;
//	return area;
//
//}
//double calculatearea(double r, char c)
//{
//	double area = 0;
//	if (c == 'y' || c == 'Y')
//	{
//		area = PI * r * r;
//		return area;
//	}
//	else
//		cout << "cant calculate area of cirlcle";
//}
//int main()
//{
//	double a, l, w, r;
//	char c;
//	cout << "Enter value for area of square:";
//	cin >> a;
//	cout << "Enter two values for area of rectangle:";
//	cin >> l >> w;
//	cout << "Is the shape a circle (Y\N)";
//	cin >> c;
//	cout << "Enter circles radius for area:";
//	cin >> r;
//	
//	cout << calculatearea(a) << endl;
//	cout << calculatearea(l, w) << endl;
//	cout << calculatearea(r, c) << endl;
//	return 0;
//}


//int findmax(int a, int b, int c)
//{
//	if (a > b && a > c)
//		return a;
//	else if (b > a && b > c)
//		return b;
//	else
//		return c;
//}
//int findmax(int a, int b)
//{
//	if (a > b)
//		return a;
//	else
//		return b;
//
//}
//int main()
//{
//	int a, b, c;
//	cout << "Enter 3 numbers:";
//	cin >> a >> b >> c;
//	cout<<"Max of three= "<< findmax(a, b, c);
//	cout<<endl<<"Max of two= "<< findmax(a, b);
//	return 0;
//}



#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Global constant
const int REGISTRATION_FEE = 500;

// Function prototypes
void displayWelcome();

bool isValidMarks(int marks);

int calculateTotal(int m1, int m2, int m3);

double calculatePercentage(int total);

bool isPass(double percentage);

char getGrade(double percentage);

int calculateFee(int serviceFee);

double calculateFee(double serviceFee, double discountPercentage);

void updateHighest(int marks, int& highest);

bool isConfirmed(char answer);

void displayReceipt(string name, double totalFee);

void displayReceipt(string name, int id, char grade, double totalFee);

void displayDailySummary(int confirmed, double totalFees, int highest);


int main()
{
    string name;
    int id;
    int m1, m2, m3;
    int serviceChoice;
    int serviceFee;

    int total;
    double percentage;
    double finalFee;
    char grade;
    char answer;

    int highest = 0;
    int confirmed = 0;
    double dailyTotal = 0;

    // Display welcome message
    displayWelcome();

    // Process exactly five students
    for (int i = 1; i <= 5; i++)
    {
        cout << "\n========== STUDENT " << i << " ==========\n";

        // Input student name
        cout << "Enter student name: ";
        getline(cin >> ws, name);

        // Input student ID
        cout << "Enter student ID: ";
        cin >> id;

        // Input and validate three assessment marks
        cout << "Enter marks for Assessment 1: ";
        cin >> m1;

        while (!isValidMarks(m1))
        {
            cout << "Invalid marks. Enter 0-100: ";
            cin >> m1;
        }

        updateHighest(m1, highest);

        cout << "Enter marks for Assessment 2: ";
        cin >> m2;

        while (!isValidMarks(m2))
        {
            cout << "Invalid marks. Enter 0-100: ";
            cin >> m2;
        }

        updateHighest(m2, highest);

        cout << "Enter marks for Assessment 3: ";
        cin >> m3;

        while (!isValidMarks(m3))
        {
            cout << "Invalid marks. Enter 0-100: ";
            cin >> m3;
        }

        updateHighest(m3, highest);

        // Calculate total and percentage
        total = calculateTotal(m1, m2, m3);

        percentage = calculatePercentage(total);

        // Check pass/fail
        if (isPass(percentage))
            cout << "\nResult: PASS\n";
        else
            cout << "\nResult: FAIL\n";

        // Assign grade
        grade = getGrade(percentage);

        cout << "Total marks: " << total << "/300\n";
        cout << "Percentage: " << percentage << "%\n";
        cout << "Grade: " << grade << endl;

        // Display service menu
        cout << "\n----- SERVICE MENU -----\n";
        cout << "1. Library Card (Rs. 300)\n";
        cout << "2. Sports Membership (Rs. 700)\n";
        cout << "3. Computer Lab Access (Rs. 1000)\n";

        cout << "Select a service: ";
        cin >> serviceChoice;

        while (serviceChoice < 1 || serviceChoice > 3)
        {
            cout << "Invalid choice. Select 1, 2 or 3: ";
            cin >> serviceChoice;
        }

        // Assign service fee
        if (serviceChoice == 1)
            serviceFee = 300;

        else if (serviceChoice == 2)
            serviceFee = 700;

        else
            serviceFee = 1000;

        // Calculate fee using appropriate overloaded function
        if (percentage >= 80)
        {
            finalFee = calculateFee(
                static_cast<double>(serviceFee), 10.0);
        }
        else
        {
            finalFee = calculateFee(serviceFee);
        }

        // Display detailed receipt
        displayReceipt(name, id, grade, finalFee);

        // Ask for booking confirmation
        cout << "\nConfirm booking? (Y/N): ";
        cin >> answer;

        while (answer != 'Y' && answer != 'y' &&
            answer != 'N' && answer != 'n')
        {
            cout << "Invalid answer. Enter Y or N: ";
            cin >> answer;
        }

        if (isConfirmed(answer))
        {
            confirmed++;
            dailyTotal += finalFee;

            cout << "Registration confirmed!\n";
        }
        else
        {
            cout << "Registration cancelled.\n";
        }
    }

    // Display final daily summary
    displayDailySummary(confirmed, dailyTotal, highest);

    return 0;
}


// 1. Welcome function
void displayWelcome()
{
    cout << "====================================\n";
    cout << "       ABC COLLEGE\n";
    cout << " Student Service Registration System\n";
    cout << "====================================\n";
}


// 2. Validate marks
bool isValidMarks(int marks)
{
    return (marks >= 0 && marks <= 100);
}


// 3. Calculate total marks
int calculateTotal(int m1, int m2, int m3)
{
    int total = m1 + m2 + m3;

    return total;
}


// 4. Calculate percentage
double calculatePercentage(int total)
{
    double percentage = (total / 300.0) * 100;

    return percentage;
}


// 5. Check pass/fail
bool isPass(double percentage)
{
    if (percentage >= 50)
        return true;
    else
        return false;
}


// 6. Assign grade
char getGrade(double percentage)
{
    if (percentage >= 80)
        return 'A';

    else if (percentage >= 70)
        return 'B';

    else if (percentage >= 60)
        return 'C';

    else if (percentage >= 50)
        return 'D';

    else
        return 'F';
}


// 7. Calculate normal fee
int calculateFee(int serviceFee)
{
    return serviceFee + REGISTRATION_FEE;
}


// 8. Calculate discounted fee
double calculateFee(double serviceFee, double discountPercentage)
{
    double discount = serviceFee * discountPercentage / 100;

    return serviceFee - discount + REGISTRATION_FEE;
}


// 9. Update highest mark using reference
void updateHighest(int marks, int& highest)
{
    if (marks > highest)
        highest = marks;
}


// 10. Validate confirmation
bool isConfirmed(char answer)
{
    if (answer == 'Y' || answer == 'y')
        return true;
    else
        return false;
}


// 11. Basic receipt
void displayReceipt(string name, double totalFee)
{
    cout << "\n----- RECEIPT -----\n";
    cout << "Student: " << name << endl;
    cout << "Total fee: Rs. " << totalFee << endl;
}


// 12. Detailed receipt
void displayReceipt(string name, int id, char grade, double totalFee)
{
    cout << "\n========== RECEIPT ==========\n";
    cout << "Student Name: " << name << endl;
    cout << "Student ID: " << id << endl;
    cout << "Grade: " << grade << endl;
    cout << "Total Fee: Rs. " << fixed
        << setprecision(2) << totalFee << endl;
    cout << "=============================\n";
}


// 13. Daily summary
void displayDailySummary(int confirmed, double totalFees, int highest)
{
    cout << "\n========== DAILY SUMMARY ==========\n";

    cout << "Confirmed registrations: " << confirmed << endl;

    cout << "Total fees collected: Rs. "
        << fixed << setprecision(2) << totalFees << endl;

    cout << "Highest assessment mark: " << highest << endl;

    cout << "===================================\n";
}

































