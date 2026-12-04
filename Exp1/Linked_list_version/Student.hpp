#ifndef STUDENT_HPP
#define STUDENT_HPP
#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

// 学生类
class Student {
protected:
    std::string name;       // 姓名
    double GPA;             // 平均学分绩点
    std::string id;         // 学号
public:
    Student() {} // 默认构造函数
    Student(std::string name, double GPA, std::string id) : name(name), GPA(GPA), id(id) {}
    void display_name() const { cout<<"姓名：" << name << " " ;}
    void display_GPA() const { cout<<"GPA：" << fixed << setprecision(3) << GPA << " ";} // 绩点数字保留至3位小数
    void display_id() const { cout<<"学号：" << id << " ";}
    void displayStudentInfo() const { display_name(); display_GPA(); display_id(); cout << endl;}

    std::string getID() const { return id; }
    double getGPA() const { return GPA; }
    std::string getName() const { return name; }
};

#endif