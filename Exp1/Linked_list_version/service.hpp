#ifndef SERVICE_HPP
#define SERVICE_HPP
#include "LinkList.hpp"
#include "Student.hpp"
#include <iostream>
using namespace std;

// 用户端函数设计
// 由于一般用户输入具有临时性，此处函数大多只先传入L，可在函数内设置输入其他参数
void displayMenu();

void DisplayAllStudents(const LinkList<Student> &L);
void InsertStudent(LinkList<Student> &L);
void QueryStudent(const LinkList<Student> &L);
void DeleteStudent(LinkList<Student> &L);
void UpdateStudent(LinkList<Student> &L);
void CountStudents(const LinkList<Student> &L);
void SortStudents(LinkList<Student> &L);
void ClearStudents(LinkList<Student> &L);

#endif