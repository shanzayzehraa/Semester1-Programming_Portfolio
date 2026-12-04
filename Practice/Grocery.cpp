// ConsoleApplication6.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;
int main()
{
	char ch;
	double num, item,discount = 0, total = 0, final_total = 0;
	cout << "How many items do you want to process: ";
	cin >> num;
	for (int i = 1;i <= num;i++)
	{
		int a=1;
		cout << "Enter price of item" << a++<<":" << endl;
		cin >> item;
		if (item <= 0)
		{
			cout << "Price not valid" << endl;
			cout << "Enter price again" << endl;
			cin >> item;
		}
		total += item;
	}
	cout << "Choose a valid disocunt" << endl;
	cout << "1. No Discount" << endl;
	cout << "2. 20% Discount" << endl;
	cout << "3. 30% Disocunt" << endl;
	cin >> ch;
	while (ch >'3'||ch<1)                  
	{
		cout << "Choose a valid disount" << endl;
		cin >> ch;
	}
	switch (ch)
	{
	case '1':
		cout << "You chose no discount" << endl;
		break;
	case '2':
		cout << "You chose 20% discount" << endl;
		discount = total * 0.2;
		break;
	case'3':
		cout << "You chose 30% discount" << endl;
		discount = total * 0.3;
		break;	
	}
	cout << "Your total items are: " << num << endl;
	cout << "Total: " << total << endl;
	cout << "Discount: " << discount << endl;
	final_total = total - discount;
	cout << "Final total: " << final_total << endl;
	if (final_total > 1000)
		cout << "You are eligible for free delievery";
	else
		cout << "You have to pay full for delievery";



	return 0;









}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
