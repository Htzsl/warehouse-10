#include "Date.h"

void DateTest1() {
	Date d1(2004, 11, 2);
	Date d2 = d1 + 30000;
	Date d3(d1 + 100);
	d1.Print();
	d2.Print();
	d3.Print();
	d1 -= -100;
	d1.Print();
	d1 -= 100;
	Date d4 = d2 - 100;
	Date d5(d3 - 100);
	d1.Print();
	d4.Print();
	d5.Print();
}

void DateTest2() {
	Date d1;
	Date d2;
	cin >> d1 >> d2;
	cout << d1 << ' ' << d2 << endl;
	cout << d1 - d2 << endl;
	//operator<<(cout, d1);
}


int main() {
	cout << "Hello Htzsl!" << endl;
	DateTest2();

	return 0;
}