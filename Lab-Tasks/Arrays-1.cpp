//#include<iostream>
//using namespace std;
//
//int main()
//{
//	const int size = 6;
//	double marks[size], max = 0, min = 1000, avg = 0, total = 0;
//	
//	for (int i = 0;i < size;i++)
//	{
//		cout << "\nEnter marks of student:";
//		cin >> marks[i];
//		if (marks[i] > max)
//		{
//			max = marks[i];
//		}
//		if (marks[i] < min)
//		{
//			min = marks[i];
//		}
//		total += marks[i];
//		cout << "\nStudent " << (i+1) << " marks=" << marks[i] << endl;
//	}
//	avg = total / 6;
//	cout << "\nHighest Value = " << max;
//	cout << "\nLowest Value = " << min;
//	cout << "\nTotal = " << total;
//	cout << "\nAverage = " << avg;
//	return 0;
//}



#include<iostream>
using namespace std;

const double TAX = 0.02;
int choice;
double total, bill;

double calculateBill()
{
	if (choice==1)
	{ 
	total += 500;
	return total;
	}
	else if (choice == 2)
	{
		total += 1000;
		return total;
	}
	else if (choice == 3)
	{
		total += 8000;
		return total;
	}
}

int calculateBill(double Tax, int total)
{
	int fee = 250;
	bill = (fee + total) * TAX;
	return bill;
}
void calculateBill(char c)
{
	cout << "Your total is = " << (total + 150) << endl;
}



int main()
{
	int count[3] = { 0,0,0};
	char c;
	while (choice!=0)
	{
		cout << "\nPlease choose your required itmes or press 0 to exit.\n ";
		cout << "1.Bread\n2.Eggs\n3.Honey" << endl;
		cin >> choice;
		switch (choice)
		{
		case 1:
		{
			cout << "\nBread" << endl;
			calculateBill();
			count[0] += 1;
			cout << "Bread Selected." << endl;
			if (count[0] > 1)
			{
				cout << "Bread Selected " << count[0] << " times.";
				total += 500;
			}
			break;
		}
		case 2:
		{
			cout << "\nEggs" << endl;
			calculateBill();
			count[1] += 1;
			cout << "Eggs Selected." << endl;
			if (count[1] > 1)
			{
				cout << "Eggs Selected " << count[1] << " times.";
				total += 1000;
			}
			break;
		}
		case 3:
		{
			cout << "\nHoney" << endl;
			calculateBill();
			count[2] += 1;
			cout << "Honey Selected." << endl;
			if (count[2] > 1)
			{
				cout << "Bread Selected " << count[2] << " times.";
				total += 8000;
			}
			break;
		}
		default:
			cout << "Choose Correct Option" << endl;
			count[3] += 1;
		}
	}
	cout << "Delivery FEE is = 250" << endl;
	cout << "Your total is = " << calculateBill(TAX, total) << endl;
	cout << "Are you a premium member? (P/S)" << endl;
	cin >> c;
	if (c == 'P' || c == 'p')
	{
		calculateBill(c);
	}
	if (c == 'S' || c == 's')
	{
		cout << "You will pay full bill: " << bill << endl;
	}
	cout << "Thank you for using this program." << endl;
	return 0;
}