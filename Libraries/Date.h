#pragma once
#include <chrono>
#include <format>
#include <iomanip>
#include <vector>
#include "ReadInputs.h";
#include "MyLib.h";
using namespace std;
using namespace chrono;

namespace Date {
	enum enCompareDates {
		before = -1, equal = 0, after = 1
	};
	struct sDate {
		short month = 0;
		short day = 0;
		short year = 0;
	};
	struct sPeriod {
		sDate startDate;
		sDate endDate;
	};
	bool IsLeapYear(short year) {
		return (year % 400 == 0 && year % 100 != 0) || (year % 4 == 0);
	}
	short DaysInAYear(short year) {
		return IsLeapYear(year) ? 366 : 365;
	}
	short DaysInAMonth(short year, short month = 1) {
		short arr[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
		if (IsLeapYear(year)) ++arr[1];
		return arr[month - 1];
	}
	string NameOfAMonth(short month) {
		string arr[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
		return arr[month - 1];
	}
	int NumOfHours(short year, short month = 1) {
		return (DaysInAMonth(year, month) * 24);
	}
	int NumOfMins(short year, short month = 1) {
		return (NumOfHours(year, month) * 60);
	}
	int NumOfSecs(short year, short month = 1) {
		return (NumOfMins(year, month) * 60);
	}
	string DateToString(sDate date) {
		return format("{:02}/{:02}/{}", date.month, date.day, date.year);
	}
	sDate StringToDate() {
		string* strDate = new string;
		*strDate = Read::ReadString("Please enter a date mm/dd/yyyy: ");
		vector<string> v = Lib::SplitString(*strDate, "/");
		delete strDate;
		return { static_cast<short>(stoi(v[0])),
				 static_cast<short>(stoi(v[1])),
				 static_cast<short>(stoi(v[2]))
			   };
	}
	short DayOfWeekOrder(sDate date) {
		short a = (14 - date.month) / 12;
		short y = date.year - a;
		short m = date.month + 12 * a - 2;
		short dayOrder = (date.day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
		return dayOrder;
	}
	string DayName(short dayOfWeekOrder) {
		string arr[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
		return arr[dayOfWeekOrder];
	}
	void PrintCalendar(sDate date) {
		cout << "\t" << string(22, '-') << " " << NameOfAMonth(date.month) << " " << string(22, '-') << endl;
		printf("\tSun    Mon    Tue    Wed    Thu    Fri    Sat");
		cout << endl << "\t";
		for (short i = 1; i <= DayOfWeekOrder(date); i++)
			cout << setw(7) << " ";
		for (short i = 1; i <= DaysInAMonth(date.year, date.month); i++) {
			cout << setw(7) << i;
			if ((i + DayOfWeekOrder(date)) % 7 == 0)
				cout << endl << "\t";
		}
		cout << "\n\t" << string(50, '-');
	}
	void PrintCalendar(sDate date, short month) {
		cout << "\t" << string(22, '-') << " " << NameOfAMonth(month) << " " << string(22, '-') << endl;
		printf("\tSun    Mon    Tue    Wed    Thu    Fri    Sat");
		cout << endl << "\t";
		for (short i = 1; i <= DayOfWeekOrder(date); i++)
			cout << setw(7) << " ";
		for (short i = 1; i <= DaysInAMonth(date.year, month); i++) {
			cout << setw(7) << i;
			if ((i + DayOfWeekOrder(date)) % 7 == 0)
				cout << endl << "\t";
		}
		cout << "\n\t" << string(50, '-');
	}
	void CalendarYear(sDate date) {
		cout << "\n\t\t" << string(30, '-') << " " << date.year << " " << string(30, '-') << endl;
		for (short i = 1; i <= 12; i++) {
			PrintCalendar(date, i);
			//cout << setw(4) << " ";
			//if (i % 4 == 0) cout << endl;
		}
	}
	short NumOfDayFromBegYear(sDate date) {
		short res = 0;
		for (short i = 1; i < date.month; i++)
			res += DaysInAMonth(date.year, i);
		res += date.day;
		return res;
	}
	string FromNumOfDaysToDate(short year, short days) {
		string date = "";
		for (short i = 1; i <= 12; i++) {
			if (days > DaysInAMonth(year, i)) {
				days -= DaysInAMonth(year, i);
			}
			else {
				date = to_string(i) + "/" + to_string(days) + "/" + to_string(year);
				break;
			}
		}
		return date;
	}
	sDate AddDaysToDate(sDate date, short howManyDays) {
		short* daysFromBeg = new short;
		*daysFromBeg = NumOfDayFromBegYear(date) + howManyDays;
		short* daysInAMonth = new short;
		date.month = 1;
		while (true) {
			*daysInAMonth = DaysInAMonth(date.year, date.month);
			if (*daysFromBeg > *daysInAMonth) {
				*daysFromBeg -= *daysInAMonth;
				if (date.month >= 12) {
					date.month = 1;
					date.year++;
				}
				else date.month++;
			}
			else {
				date.day = *daysFromBeg;
				break;
			}
		}
		delete daysFromBeg, daysInAMonth;
		return date;
	}
	// Compare Date1 And Date2
	bool IsDate1BeforeDate2(sDate date1, sDate date2) {
		return (date1.year < date2.year) || (date1.month < date2.month) || (date1.day < date2.day);
	}
	bool IsDateEqualDate(sDate date1, sDate date2) {
		return (date1.year == date2.year) && (date1.month == date2.month) && (date1.day == date2.day);
	}
	bool IsDate1AfterDate2(sDate date1, sDate date2) {
		return (!IsDate1BeforeDate2(date1, date2) && !IsDateEqualDate(date1, date2));
	}
	enCompareDates CompareDates(sDate date1, sDate date2) {
		return IsDate1BeforeDate2(date1, date2) ? enCompareDates::before :
			IsDateEqualDate(date1, date2) ? enCompareDates::equal : 
			enCompareDates::after;
	}
	// Compare Date1 And Date2
	bool IsLastDayInAMonth(sDate date) {
		return (date.day == DaysInAMonth(date.year, date.month));
	}
	bool IsLastMonthInAYear(short month) {
		return (month == 12);
	}
	sDate AddingOneDayToDate(sDate date) {
		if (IsLastDayInAMonth(date)) {
			if (IsLastMonthInAYear(date.month)) {
				date.month = 1;
				date.day = 1;
				date.year++;
			}
			else {
				date.month++;
				date.day = 1;
			}
		}
		else date.day++;
		return date;
	}
	pair<int, int> DiffInDays(sDate date1, sDate date2) {
		short days = DaysInAMonth(date1.year, date1.month) - date1.day;
		while (true) {
			date1.month++;
			if (date1.month != date2.month) {
				days += DaysInAMonth(date1.year, date1.month);
				if (date1.month >= 12) {
					date1.month = 0;
					date1.year++;
				}
			}
			else {
				if (date1.day == 1) ++days;
				days += date2.day;
				break;
			}
		}
		return { days - 1, days };
	}
	int DiffInDays(sDate date1, sDate date2, bool includingEndDay) {
		int days = 0;
		short swap = 1;
		sDate* temp = new sDate;
		if (IsDate1AfterDate2(date1, date2)) {
			*temp = date1;
			date1 = date2;
			date2 = *temp;
			swap = -1;
		}
		while (!IsDateEqualDate(date1, date2)) {
			days++;
			date1 = AddingOneDayToDate(date1);
		}
		delete temp;
		return includingEndDay ? ++days * swap : days * swap;
	}
	int DiffInDaysFromMyBirth(sDate date1) {
		sDate* date2 = new sDate;
		auto today = year_month_day{
			floor<days>(system_clock::now())
		};
		date2->day = unsigned(today.day());
		date2->month = unsigned(today.month());
		date2->year = int(today.year());
		int days = DiffInDays(date1, *date2, true);
		delete date2;
		return days;
	}
	sDate IncreaseDateByXDays(sDate date, short days) {
		while (days > 0) {
			date = AddingOneDayToDate(date);
			days--;
		}
		return date;
	}
	sDate IncreaseDateByOneWeek(sDate date) {
		short* daysLeft = new short;
		*daysLeft = DaysInAMonth(date.year, date.month) - date.day;
		if (*daysLeft >= 7) {
			date.day += 7;
		}
		else {
			date.day = 7 - *daysLeft;
			if (IsLastMonthInAYear(date.month)) date.year++;
			date.month++;
		}
		delete daysLeft;
		return date;
	}
	sDate IncreaseDateByXWeeks(sDate date, short weeks) {
		while (weeks > 0) {
			date = IncreaseDateByOneWeek(date);
			weeks--;
		}
		return date;
	}
	sDate IncreaseDateByOneMonth(sDate date) {
		if (IsLastDayInAMonth(date)) {
			if (IsLastMonthInAYear(date.month)) {
				date.month = 1;
				date.year++;
			}
			else {
				date.month++;
			}
			date.day = DaysInAMonth(date.year, date.month);
		}
		else date.month++;
		return date;
	}
	sDate IncreaseDateByXMonths(sDate date, short month) {
		while (month > 0) {
			date = IncreaseDateByOneMonth(date);
			month--;
		}
		return date;
	}
	sDate IncreaseDateByOneYear(sDate date) {
		date.year++;
		return date;
	}
	sDate IncreaseDateByXYear(sDate date, short years) {
		while (years > 0) {
			date = IncreaseDateByOneYear(date);
			years--;
		}
		return date;
	}
	sDate IncreaseDateByXYearFaster(sDate date, short years) {
		date.year += years;
		return date;
	}
	sDate IncreaseDateByOneDecade(sDate date) {
		return IncreaseDateByXYearFaster(date, 10);
	}
	sDate IncreaseDateByXDecades(sDate date, short decade) {
		date.year += (decade * 10);
		return date;
	}
	sDate IncreaseDateByOneCentury(sDate date) {
		return IncreaseDateByXDecades(date, 10);
	}
	sDate IncreaseDateByXCentury(sDate date, short century) {
		date.year = (century * 100);
		return date;
	}
	sDate IncreaseDateByOneMillennium(sDate date) {
		return IncreaseDateByXCentury(date, 10);
	}
	bool IsFirstMonthInAYear(short month) {
		return (month == 1);
	}
	bool IsFirstDayInAMonth(short day) {
		return (day == 1);
	}
	// Decrease Date
	sDate DecreaseOneDayFromDate(sDate date) {
		if (IsFirstDayInAMonth(date.day)) {
			if (IsFirstMonthInAYear(date.month)) {
				date.month = 12;
				date.day = 31;
				date.year--;
			}
			else {
				date.month--;
				date.day = DaysInAMonth(date.year, date.month);
			}
		}
		else date.day--;
		return date;
	}
	sDate DecreaseDateByXDays(sDate date, short days) {
		while (days > 0) {
			date = DecreaseOneDayFromDate(date);
			days--;
		}
		return date;
	}
	sDate DecreaseDateByOneWeek(sDate date) {
		short* daysLeft = new short;
		*daysLeft = 7;
		while (*daysLeft > 0) {
			date = DecreaseOneDayFromDate(date);
			(*daysLeft)--;
		}
		delete daysLeft;
		return date;
	}
	sDate DecreaseDateByXWeeks(sDate date, short weeks) {
		while (weeks > 0) {
			date = DecreaseDateByOneWeek(date);
			weeks--;
		}
		return date;
	}
	sDate DecreaseDateByOneMonth(sDate date) {
		if (IsFirstDayInAMonth(date.day)) {
			if (IsFirstMonthInAYear(date.month)) {
				date.month = 12;
				date.year--;
			}
			else date.month--;
		}
		else if (IsLastDayInAMonth(date)) {
			date.month--;
			date.day = DaysInAMonth(date.year, date.month);
		}
		else date.month--;
		return date;
	}
	sDate DecreaseDateByXMonths(sDate date, short months) {
		while (months > 0) {
			date = DecreaseDateByOneMonth(date);
			months--;
		}
		return date;
	}
	sDate DecreaseDateByOneYear(sDate date) {
		date.year--;
		return date;
	}
	sDate DecreaseDateByXYear(sDate date, short years) {
		date.year -= years;
		return date;
	}
	sDate DecreaseDateByOneDecade(sDate date) {
		date.year -= 10;
		return date;
	}
	sDate DecreaseDateByXDecades(sDate date, short decade) {
		date.year -= (decade * 10);
		return date;
	}
	sDate DecreaseDateByOneCentury(sDate date) {
		date.year -= 100;
		return date;
	}
	sDate DecreaseDateByXCentury(sDate date, short century) {
		date.year -= (century * 100);
		return date;
	}
	sDate DecreaseDateByOneMillennium(sDate date) {
		date.year -= 1000;
		return date;
	}
	//Week
	bool IsEndOfWeek(sDate date) {
		return (DayOfWeekOrder(date) == 0);
	}
	bool IsWeekEnd(sDate date) {
		return (DayOfWeekOrder(date) == 6) || (DayOfWeekOrder(date) == 0);
	}
	bool IsBusinessDay(sDate date) {
		return !IsWeekEnd(date);
	}
	short DaysUntilEndOfWeek(sDate date) {
		short count = 0;
		while (true) {
			date = AddingOneDayToDate(date);
			count++;
			if (IsWeekEnd(date)) break;
		}
		return count;
	}
	short DaysUntilEndOfMonth(sDate date) {
		return DaysInAMonth(date.year, date.month) - date.day;
	}
	short DaysUntilEndOfYear(sDate date) {
		short daysLeft = DaysUntilEndOfMonth(date);
		while (true) {
			date.month++;
			daysLeft += DaysInAMonth(date.year, date.month);
			if (IsLastMonthInAYear(date.month)) break;
		}
		return daysLeft;
	}
	short CalcVacationDays(sDate date1, sDate date2) {
		short count = 0;
		while (!IsDateEqualDate(date1, date2)) {
			if(IsBusinessDay(date1)) count++;
			date1 = AddingOneDayToDate(date1);
		}
		return count;
	}
	sDate DateEndVacation(sDate date, short howManyDays) {
		short daysWeekEnd = 0;
		while (howManyDays + daysWeekEnd > 1) {
			if (IsWeekEnd(date)) daysWeekEnd++;
			howManyDays--;
			date = AddingOneDayToDate(date);
		}
		return date;
	}
	//Overlap Dates
	bool IsOverlap(sPeriod period1, sPeriod period2) {
		if ((CompareDates(period1.startDate, period2.endDate) == enCompareDates::after) ||
			(CompareDates(period1.endDate, period2.startDate) == enCompareDates::before))
			return false;
		else return true;
	}
	//Overlap Dates
	short PeriodLengthInDays(sPeriod period, bool includingEndDay = false) {
		return DiffInDays(period.startDate, period.endDate, includingEndDay);
	}
	//bool IsDateInPeriod(sPeriod period, sDate date) {
	//	sPeriod period2;
	//	period2.startDate = date;
	//	period2.endDate = date;
	//	return IsOverlap(period, period2);
	//}
	bool IsDateInPeriod(sPeriod period, sDate date) {
		return !( CompareDates(period.startDate, date) == enCompareDates::after
				||
			      CompareDates(period.endDate, date) == enCompareDates::before );
	}
	short CountOverlapDays(sPeriod period1, sPeriod period2) {
		if (!IsOverlap(period1, period2)) return 0;
		if (IsDateInPeriod(period1, period2.startDate))
			return DiffInDays(period2.startDate, period1.endDate, false);
		else if (IsDateInPeriod(period1, period2.endDate))
			return DiffInDays(period2.endDate, period1.endDate, false);
	}
	bool IsValidateDate(sDate date) {
		if (date.month <= 0 || date.month > 12) return false;
		if (date.day <= 0 || date.day > DaysInAMonth(date.year, date.month)) return false;
		if (date.year <= 0) return false;
		return true;
	}
	string FormatDate(sDate date, string formatDate) {
		formatDate = Lib::ReplaceWord(formatDate, "mm", format("{:02}", date.month));
		formatDate = Lib::ReplaceWord(formatDate, "dd", format("{:02}", date.day));
		formatDate = Lib::ReplaceWord(formatDate, "yyyy", to_string(date.year));
		return formatDate;
	}
}