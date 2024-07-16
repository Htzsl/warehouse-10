#include "Date.h"

Date::Date(int year, int month, int day) {
	_year = year;
	_month = month;
	_day = day;

	if (!CheckDate()) {
		cout << "Invalid date:" << endl;
		Print();
		exit(1);
	}
}

void Date::Print() const {
	cout << _year << "-" << _month << "-" << _day << endl;
}

bool Date::CheckDate() {
	if (_month < 1 || _month > 12) return false;
	if (_day < 1 || _day > GetmonthDay(_year, _month)) return false;
	return true;
}

Date& Date::operator+=(int day) {
	if (day < 0) {
		return *this -= (-day);
	}

	_day += day;
	while (_day > GetmonthDay(_year, _month)) {
		_day -= GetmonthDay(_year, _month);
		_month++;
		if (_month > 12) {
			_month = 1;
			_year++;
		}
	}
	return *this;
}

Date Date::operator+(int day) const {
	Date tmp = *this;

	//tmp._day += day;
	//while (tmp._day > GetmonthDay(tmp._year, tmp._month)) {
	//	tmp._day -= GetmonthDay(tmp._year, tmp._month);
	//	tmp._month++;
	//	if (tmp._month > 12) {
	//		tmp._month = 1;
	//		tmp._year++;
	//	}
	//}
	tmp += day;

	return tmp;
}

Date& Date::operator-=(int day) {
	if (day < 0) {
		return *this += (-day);
	}

	_day -= day;
	while (_day <= 0) {
		_month--;
		if (_month < 1) {
			_month = 12;
			_year--;
		}
		_day += GetmonthDay(_year, _month);
	}

	return *this;
}

Date Date::operator-(int day) const {
	Date tmp = *this;
	tmp -= day;
	return tmp;
}

bool Date::operator<(const Date& d) const {
	if (_year < d._year) return true;
	if (_year > d._year) return false;
	if (_month < d._month) return true;
	if (_month > d._month) return false;
	if (_day < d._day) return true;
	return false;
}
bool Date::operator<=(const Date& d) const {
	return *this < d || *this == d;
}
bool Date::operator>(const Date& d) const {
	return !(*this <= d);
}
bool Date::operator>=(const Date& d) const {
	return !(*this < d);
}
bool Date::operator==(const Date& d) const {
	return _year == d._year && _month == d._month && _day == d._day;
}
bool Date::operator!=(const Date& d) const {
	return !(*this == d);
}

Date& Date::operator++() {
	return *this += 1;
}

Date Date::operator++(int) {
	Date tmp = *this;
	*this += 1;
	return tmp;
}

Date& Date::operator--() {
	return *this -= 1;
}

Date Date::operator--(int) {
	Date tmp = *this;
	*this -= 1;
	return tmp;
}

int Date::operator-(const Date& d) const {
	// 确保计算的顺序是从较早的日期到较晚的日期
	const Date* earlierDate;
	const Date* laterDate;
	if (*this < d) {
		earlierDate = this;
		laterDate = &d;
	}
	else {
		earlierDate = &d;
		laterDate = this;
	}

	// 计算两个日期之间的天数差
	int daysDifference = 0;
	Date tempDate = *earlierDate;

	while (tempDate < *laterDate) {
		++tempDate;
		++daysDifference;
	}

	// 如果 earlierDate 是 this，则返回负数差值，否则返回正数差值
	if (earlierDate == this) {
		return -daysDifference;
	}
	else {
		return daysDifference;
	}
}

//void Date::operator<<(ostream& out) {
//	out << _year << "-" << _month << "-" << _day;
//}

ostream& operator<<(ostream& out, const Date& d) {
	out << d._year << "-" << d._month << "-" << d._day;
	return out;
}

istream& operator>>(istream& in, Date& d) {
	while (1) {
		cout << "请依次输入年月日" << endl;
		in >> d._year >> d._month >> d._day;
		if (!d.CheckDate()) {
			cout << "输入日期有误，请重新输入" << endl;
			continue;
		}
		else {
			break;
		}
	}

	return in;
}