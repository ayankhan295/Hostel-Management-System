#include <iostream>
using namespace std;

class Date
{
    int day,month ,year;
    public:
    Date():day(1),month(1),year(2024){}
    Date(int d,int m,int y):day(d),month(m),year(y){}
    Date(const Date &o):day(o.day),month(o.month),year(o.year){}

 friend ostream &operator<<(ostream &out, const Date &d)
    {
        out << d.day << "/" << d.month << "/" << d.year;
        return out;
    }
};
int main()
{
    Date d1;
    Date d2(5,10,2025);
    Date d3=d2;
    cout<<d1<<"\n"<<d2<<"\n"<<d3<<"\n";
    return 0;
}