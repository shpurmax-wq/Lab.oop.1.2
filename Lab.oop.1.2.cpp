#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>

using namespace std;

class Date
{
private:
    unsigned int year;
    unsigned int month;
    unsigned int day;

    bool isValid(unsigned int y, unsigned int m, unsigned int d) const
    {
        if (m < 1 || m > 12) return false;

        unsigned int days = 31;

        if (m == 2)
            days = ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) ? 29 : 28;
        else if (m == 4 || m == 6 || m == 9 || m == 11)
            days = 30;

        if (d < 1 || d > days) return false;

        return true;
    }

public:

    // ===== GET =====
    unsigned int getYear() const { return year; }
    unsigned int getMonth() const { return month; }
    unsigned int getDay() const { return day; }

    // ===== SET =====
    bool setYear(unsigned int y)
    {
        if (y > 0)
        {
            year = y;
            return true;
        }
        return false;
    }

    bool setMonth(unsigned int m)
    {
        if (m >= 1 && m <= 12)
        {
            month = m;
            return true;
        }
        return false;
    }

    bool setDay(unsigned int d)
    {
        if (isValid(year, month, d))
        {
            day = d;
            return true;
        }
        return false;
    }

    // ===== INIT =====
    bool Init(unsigned int y, unsigned int m, unsigned int d)
    {
        if (!isValid(y, m, d))
            return false;

        year = y;
        month = m;
        day = d;
        return true;
    }

    bool Init(string str)
    {
        unsigned int y, m, d;
        char dot1, dot2;

        stringstream ss(str);
        ss >> y >> dot1 >> m >> dot2 >> d;

        if (dot1 != '.' || dot2 != '.')
            return false;

        return Init(y, m, d);
    }

    bool Init(const Date& other)
    {
        return Init(other.year, other.month, other.day);
    }

    // ===== READ =====
    void Read()
    {
        unsigned int y, m, d;
        do
        {
            cout << "Year: "; cin >> y;
            cout << "Month: "; cin >> m;
            cout << "Day: "; cin >> d;
        } while (!Init(y, m, d));
    }

    // ===== DISPLAY =====
    void Display() const
    {
        cout << year << ".";
        if (month < 10) cout << "0";
        cout << month << ".";
        if (day < 10) cout << "0";
        cout << day << endl;
    }

    // ===== LEAP YEAR =====
    bool isLeap() const
    {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    // ===== ADD DAYS =====
    void addDays(int n)
    {
        while (n > 0)
        {
            day++;
            if (!isValid(year, month, day))
            {
                day = 1;
                month++;
                if (month > 12)
                {
                    month = 1;
                    year++;
                }
            }
            n--;
        }
    }

    // ===== SUB DAYS =====
    void subDays(int n)
    {
        while (n > 0)
        {
            if (day > 1)
                day--;
            else
            {
                if (month > 1)
                    month--;
                else
                {
                    month = 12;
                    year--;
                }

                unsigned int tempDay = 31;
                if (month == 2)
                    tempDay = isLeap() ? 29 : 28;
                else if (month == 4 || month == 6 || month == 9 || month == 11)
                    tempDay = 30;

                day = tempDay;
            }
            n--;
        }
    }
};

// ===== makeDate =====
Date makeDate(unsigned int y, unsigned int m, unsigned int d)
{
    Date temp;
    if (!temp.Init(y, m, d))
    {
        cout << "Invalid date!" << endl;
        exit(1);
    }
    return temp;
}

// ===== MAIN =====
int main()
{
    Date d = makeDate(2024, 2, 28);
    d.Display();

    d.addDays(1);
    d.Display();

    d.subDays(2);
    d.Display();

    return 0;
}
