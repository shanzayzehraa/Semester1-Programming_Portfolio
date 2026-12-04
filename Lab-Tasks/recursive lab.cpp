#include <iostream>
using namespace std;


int CalculatePower(int base, int exponent);

int main()
{
	int base, power, result;
	cout << "Enter a base no.: " << endl;
	cin >> base;
	cout << "Enter the exponent: " << endl;
	cin >> power;
	result = CalculatePower(base, power);
	cout << "The number " << base << " to the power " << power << " is = " << result << endl;
	return 0;
}

int CalculatePower(int base, int exponent)
{

	if (exponent == 0)
	{
		return 1;
	}
	exponent--;
		return base * CalculatePower(base, exponent);
	
}