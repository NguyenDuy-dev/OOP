#include <iostream>
#include "Circle.h"
#include "DynamicArr.h"
#include "Line.h"
#include "Rectangle.h"
#include "Triangle.h"
#include "Student.h"
#include "Fraction.h"
#include "Date.h"
#include "Time.h"

using namespace std;

int Point::InstanceCount = 0;
int Line::InstanceCount = 0;
int Rectangle::InstanceCount = 0;
int Circle::InstanceCount = 0;
int Triangle::InstanceCount = 0;
int Student::InstanceCount = 0;
int Fraction::InstanceCount = 0;
int Date::InstanceCount = 0;

int main()
{
     //     cout << "===== DIEM =====" << endl;
     //     Point *point = new Point();
     //     cout << "Moi thay nhap toa do diem: ";
     //     cin >> *point;
     //     cout << "Diem vua nhap: " << *point << endl;

     //     Point *anotherPoint = new Point();
     //     cout << "Moi thay nhap toa do diem thu hai: ";
     //     cin >> *anotherPoint;
     //     cout << "Diem thu hai: " << *anotherPoint << endl;
     //     cout << "Khoang cach giua hai diem: " << Point::CalcDistance(point, anotherPoint) << endl;

     //     cout << "===== DOAN THANG =====" << endl;
     //     Line *line = new Line();
     //     cout << "Moi thay nhap diem dau va diem cuoi: ";
     //     cin >> *line;
     //     cout << "Doan thang vua nhap: " << *line << endl;

     //     cout << "===== HINH CHU NHAT =====" << endl;
     //     Rectangle *rectangle = new Rectangle();
     //     cout << "Moi thay nhap diem tren ben trai va diem duoi ben phai: ";
     //     cin >> *rectangle;
     //     cout << "Hinh chu nhat vua nhap: " << *rectangle << endl;

     //     cout << endl
     //          << "===== HINH TRON =====" << endl;
     //     Circle *circle = new Circle();
     //     cout << "Moi thay nhap tam va ban kinh: ";
     //     cin >> *circle;
     //     cout << "Hinh tron vua nhap: " << *circle << endl;

     //     cout << endl
     //          << "===== MANG DONG =====" << endl;
     //     DynamicArray *values = new DynamicArray();
     //     cout << "Moi thay nhap so luong phan tu va cac phan tu: ";
     //     cin >> *values;
     //     cout << "Mang vua nhap: " << *values << endl;

     //     delete values;
     //     delete circle;
     //     delete rectangle;
     //     delete line;
     //     delete anotherPoint;
     //     delete point;

     Line *line = Line::Parse("(3, 4), (5, 9)");
     Rectangle *rect = Rectangle::Parse("(6, 15), (1, 20)");
     Triangle *tri = Triangle::Parse("(6, 15), (1, 20), (61, 92)");
     Circle *cir = Circle::Parse("(4, 3), 1.8");
     Fraction *frac = Fraction::Parse("6/12");
     Student *stu = Student::Parse("Nguyen Viet Long");
     DynamicArray *arr = DynamicArray::Parse("5, 8, 12, 15, 612, 19");
     Time *time = Time::Parse("12:13:46");
     Date *date = Date::Parse("24/12/2018");

     cout << "1. Line:         " << line->ToString() << endl;
     cout << "2. Rectangle:    " << rect->ToString() << endl;
     cout << "3. Triangle:     " << tri->ToString() << endl;
     cout << "4. Circle:       " << cir->ToString() << endl;
     cout << "5. Fraction:     " << frac->ToString() << endl;
     cout << "6. Student:      " << stu->ToString() << endl;
     cout << "7. DynamicArray: " << arr->ToString() << endl;
     cout << "8. Time:         " << time->ToString() << endl;
     cout << "9. Date:         " << date->ToString() << endl;

     // Thu hồi toàn bộ bộ nhớ động
     delete line;
     delete rect;
     delete tri;
     delete cir;
     delete frac;
     delete stu;
     delete arr;
     delete time;
     delete date;

     return 0;
}
