#pragma once

#include <iostream>
#include <time.h>
using namespace std;

namespace MyDateLib
{
	enum enCompare { Before = -1, Equal = 0, After = 1 };

	struct sDate
	{
		short Day;
		short Month;
		short Year;
	};

	sDate ReadDate()
	{
		sDate Date;

		cout << "Enter a day  : ";
		cin >> Date.Day;

		cout << "Enter a month: ";
		cin >> Date.Month;

		cout << "Enter a year : ";
		cin >> Date.Year;

		return Date;
	}

	struct sPeriod
	{
		sDate StartDate;
		sDate EndDate;
	};

	sPeriod ReadPeriodInformation()
	{
		sPeriod Period;

		cout << "Enter start date: \n\n";
		Period.StartDate = ReadDate();

		cout << "\nEnter end date  :\n\n";
		Period.EndDate = ReadDate();

		return Period;
	}

	bool IsLeapYear(short Year)
	{
		return (Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0);
	}

	short NumberOfDaysInMonth(short Month, short Year)
	{
		short DaysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
		return Month == 2 ? (IsLeapYear(Year) ? 29 : 28) : DaysInMonth[Month - 1];
	}

	bool IsLastDayInMonth(sDate Date)
	{
		return (Date.Day == NumberOfDaysInMonth(Date.Month, Date.Year));
	}

	bool IsLastMonthInYear(short Month)
	{
		return (Month == 12);
	}

	sDate IncreaseDateByOneDay(sDate Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date.Month))
			{
				Date.Year++;
				Date.Month = 1;
				Date.Day = 1;
			}
			else
			{
				Date.Month++;
				Date.Day = 1;
			}
		}
		else
			Date.Day++;

		return Date;
	}

	bool IsDate1BeforeDate2(sDate Date1, sDate Date2)
	{
		return (Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month) ? true : (Date1.Month == Date2.Month) ? (Date1.Day < Date2.Day) ? true : false : false : false;
	}

	bool IsDate1EqualToDate2(sDate Date1, sDate Date2)
	{
		return (Date1.Year == Date2.Year) ? (Date1.Month == Date2.Month) ? (Date1.Day == Date2.Day) ? true : false : false : false;
	}

	bool IsDate1AfterDate2(sDate Date1, sDate Date2)
	{
		return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualToDate2(Date1, Date2));
	}

	enCompare CompareDate(sDate Date1, sDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enCompare::Before;

		if (IsDate1EqualToDate2(Date1, Date2))
			return enCompare::Equal;

		return enCompare::After;
	}

	short GetDifferanceInDays(sDate Date1, sDate Date2, bool IncludeEndDay = false)
	{
		short Days = 0;

		while (CompareDate(Date1, Date2) == enCompare::Before)
		{
			Days++;
			Date1 = IncreaseDateByOneDay(Date1);
		}

		return IncludeEndDay ? ++Days : Days;
	}

	bool IsOverLapPeriod(sPeriod Period1, sPeriod Period2)
	{
		if (CompareDate(Period2.EndDate, Period1.StartDate) == enCompare::Before || CompareDate(Period2.StartDate, Period1.EndDate) == enCompare::After)
			return false;

		return true;
	}

	short PeriodLengthInDays(sPeriod Period, bool IncludeEndDay = false)
	{
		return GetDifferanceInDays(Period.StartDate, Period.EndDate, IncludeEndDay);
	}

	bool IsDateWithinPeriod(sPeriod Period, sDate Date)
	{
		if (CompareDate(Date, Period.StartDate) == enCompare::Before || CompareDate(Date, Period.EndDate) == enCompare::After)
			return false;

		return true;
	}

	int CountOverLapDays(sPeriod Period1, sPeriod Period2)
	{
		int Period1Length = PeriodLengthInDays(Period1, true);
		int Period2Length = PeriodLengthInDays(Period2, true);
		int OverLapDays = 0;

		if (!IsOverLapPeriod(Period1, Period2))
			return OverLapDays;

		if (Period1Length < Period2Length)
		{
			while (IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate))
			{
				if (IsDateWithinPeriod(Period2, Period1.StartDate))
					OverLapDays++;

				Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);
			}
		}
		else
		{
			while (IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate))
			{
				if (IsDateWithinPeriod(Period1, Period2.StartDate))
					OverLapDays++;

				Period2.StartDate = IncreaseDateByOneDay(Period2.StartDate);
			}
		}

		return OverLapDays;
	}

	short DayOfWeekOrder(short Day, short Month, short Year)
	{
		short a, y, m, d;

		a = (14 - Month) / 12;
		y = Year - a;
		m = Month + (12 * a) - 2;

		d = (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;

		return d;
	}

	short DayOfWeekOrder(sDate Date)
	{
		return DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
	}

	string DayShortName(short DayOrder)
	{
		string arrDayName[7] = { "Sun", "Mon", "Tue", "Wed", "Thr", "Fri", "Sat" };
		return arrDayName[DayOrder];
	}

	bool IsWeekend(short DayOrder)
	{
		return (DayOrder == 5 || DayOrder == 6);
	}

	bool IsBusinessDay(short DayOrder)
	{
		return !IsWeekend(DayOrder);
	}

	short CalcActualVacationDays(sDate StartDate, sDate EndDate)
	{
		short ActualVacationDays = 0;

		while (IsDate1BeforeDate2(StartDate, EndDate))
		{
			if (IsBusinessDay(DayOfWeekOrder(StartDate)))
				ActualVacationDays++;

			StartDate = IncreaseDateByOneDay(StartDate);
		}

		return ActualVacationDays;
	}

	sDate CalcVacationReturnDate(sDate StartDate, short VacationDays)
	{
		short i = 1;
		while (i <= VacationDays)
		{
			if (IsBusinessDay(DayOfWeekOrder(StartDate)))
				i++;


			StartDate = IncreaseDateByOneDay(StartDate);
		}

		return StartDate;
	}

	sDate GetSystemDate()
	{
		sDate Date;

		time_t t = time(0);
		tm* Now = localtime(&t);

		Date.Day = Now->tm_mday;
		Date.Month = Now->tm_mon + 1;
		Date.Year = Now->tm_year + 1900;

		return Date;
	}
}