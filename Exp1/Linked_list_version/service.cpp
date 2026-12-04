#include "service.hpp"
#include "LinkList.hpp"
#include "Student.hpp"
#include <iostream>

using namespace std;

void displayMenu() {
  std::cout << "1. 显示所有学生信息" << std::endl;
  std::cout << "2. 录入学生信息" << std::endl;
  std::cout << "3. 查询学生信息" << std::endl;
  std::cout << "4. 删除学生信息" << std::endl;
  std::cout << "5. 更新学生信息" << std::endl;
  std::cout << "6. 统计学生人数" << std::endl;
  std::cout << "7. 按学号或GPA排序" << std::endl;
  std::cout << "8. 清空学生信息" << std::endl;
  std::cout << "9. 退出" << std::endl;
}

void DisplayAllStudents(const LinkList<Student> &L) {
    if(L.IsEmpty())
    {
        cout << "当前没有学生信息" << endl;
        return;
    }
    cout << "所有学生的信息如下：" << endl;
    L.Traverse([](const Student &S) { S.displayStudentInfo(); });   
}

void InsertStudent(LinkList<Student> &L) {
    cout << "请输入学生信息（姓名 GPA 学号）：" << endl;

    string name;
    double GPA;
    string id;

    cout << "请输入姓名："; 
    cin >> name;
    cout << "请输入GPA：";
    cin >> GPA;
    cout << "请输入学号：";
    cin >> id;
    Student S(name, GPA, id);
  
    int index;
    cout << "请输入插入位置（0表示头插）：";
    cin >> index;

    if (L.InsertElem(index, S) == POSITIVE_RESULT) {
        cout << "插入成功" << endl;
    } else {
        cout << "插入失败,索引不合法" << endl;
    }   
}

void QueryStudent(const LinkList<Student> &L) {
  int index;
  cout << "请输入查询位置：";
  cin >> index;
  Student S;
  if (L.GetElem(index, S) == POSITIVE_RESULT) {
    cout << "查询成功，学生信息如下：" << endl;
    S.displayStudentInfo();
  } else {
    cout << "查询失败,索引不合法" << endl;
  }
}

void DeleteStudent(LinkList<Student> &L) {
  int index;
  cout << "请输入删除位置：";
  cin >> index;
  Student S;
  if (L.DeleteElem(index, S) == POSITIVE_RESULT) {
    cout << "删除成功" << endl;
    cout << "被删除的学生信息如下：" << endl;
    S.displayStudentInfo();
  } else {
    cout << "删除失败,索引不合法" << endl;
  }
}

void UpdateStudent(LinkList<Student> &L) {
  int index;
  cout << "请输入更新位置：";
  cin >> index;
  Student S;
  if (L.GetElem(index, S) == NEGATIVE_RESULT) {
    cout << "更新失败,索引不合法" << endl;
    return;
  }

  cout << "请输入更新后的学生信息（姓名 GPA 学号）：" << endl;

  string name;
  double GPA;
  string id;

  cout << "请输入姓名：";
  cin >> name;
  cout << "请输入GPA：";
  cin >> GPA;
  cout << "请输入学号：";
  cin >> id;
  S = Student(name, GPA, id);
  if (L.SetElem(index, S) == POSITIVE_RESULT) {
    cout << "更新成功" << endl;
    cout << "更新后的学生信息如下：" << endl;
    S.displayStudentInfo();
  } else {
    cout << "更新失败,索引不合法" << endl;
  }
}

void CountStudents(const LinkList<Student> &L) {
  cout << "当前学生人数为：" << L.GetLength() << endl;
}

void SortStudents(LinkList<Student> &L) {
  int sort_choice;
  cout << "请输入排序方式（1. 按学号排序 2. 按GPA排序）：";
  cin >> sort_choice;

  // 使用lambda表达式作为比较函数参数，根据sort_choice选择不同的排序方式
  if (sort_choice == 1) {
    L.Sort([](const Student &a, const Student &b) {
      return a.getID() < b.getID();
    });
    cout << "按学号排序后的结果：" << endl;
    DisplayAllStudents(L);
  } else if (sort_choice == 2) {
    L.Sort([](const Student &a, const Student &b) {
      return a.getGPA() > b.getGPA();
    });

    cout << "按GPA降序排序后的结果：" << endl;
    DisplayAllStudents(L);
  } else {
    cout << "没有别的排序方式啦！" << endl;
  }
}

void ClearStudents(LinkList<Student> &L) {
  L.Clear();
  cout << "所有学生信息已清空" << endl;
}