#include<string>
#include <iostream>
using namespace std;

int main()
{
	const int STUDENT_SIZE = 5, SUBJ = 3;
	string student_name[STUDENT_SIZE], grade[STUDENT_SIZE];
	int student_mark[STUDENT_SIZE][SUBJ];
	int total[STUDENT_SIZE] = { 0,0,0,0,0 }, avg[STUDENT_SIZE] = { 0,0,0,0,0 };
	int dist = 0, merit = 0, pass = 0, fail = 0;

	for (int i = 0;i < STUDENT_SIZE;i++)
	{
		cout << "\nPlease enter student "<< (i+1) <<" name:" << endl;
		cin >> student_name[i];
		for (int j = 0;j < SUBJ;j++)
		{
			cout << "Please enter marks of " << (j+1) << " subject:" << endl;
			cin >> student_mark[i][j];
			total[i] += student_mark[i][j];
		}
		avg[i] = total[i] / 3;
		if (avg[i] >= 70)
		{
			grade[i] = "Distinction\n";
			dist += 1;
		}
		else if (avg[i] >= 55 && avg[i] < 70)
		{
			grade[i] = "Merit\n";
			merit += 1;
		}
		else if (avg[i] >= 40 && avg[i] < 55)
		{
			grade[i] = "Pass\n";
			pass += 1;
		}
		else
		{
			grade[i] = "Fail\n";
			fail += 1;
		}
	}
	for (int i = 0;i < STUDENT_SIZE;i++)
	{
		cout << student_name[i] << " : " << total[i] << "\nGrade = " << grade[i] << "\n" << endl;
	}
	cout << "Number of Distinction = " << dist << endl;
	cout << "Number of Merit = " << merit << endl;
	cout << "Number of Pass = " << pass << endl;
	cout << "Number of Fail = " << fail << endl;
	return 0;
}
