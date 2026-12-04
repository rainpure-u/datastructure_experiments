#include "LinkList.hpp"
#include "Student.hpp"
#include "service.hpp"
#include <cstdlib>
#include <limits>
#include <iostream>

using namespace std;

int main() {

  cout << "欢迎使用学生信息管理系统！" << endl;
  LinkList<Student> L; // 创建一个空的单链表，模板填入Student类作为数据域
  int choice = -1;     // 操作选择
  while (choice != 0) {
    displayMenu(); // 显示菜单选项
    cout << "请输入您的选择：" << endl;

    cin >> choice; // 读取用户选择
    switch (choice) {
    case 1:
      DisplayAllStudents(L);
      break;
    case 2:
      InsertStudent(L);
      break;
    case 3:
      QueryStudent(L);
      break;
    case 4:
      DeleteStudent(L);
      break;
    case 5:
      UpdateStudent(L);
      break;
    case 6:
      CountStudents(L);
      break;
    case 7:
      SortStudents(L);
      break;
    case 8:
      ClearStudents(L);
      break;
    case 9:
      cout << "谢谢使用！" << endl;
      choice = 0;
      break;
    default:
      cout << "无效选择！" << endl;
      break;
    }
  }

  cout << "按回车键退出..." << endl;
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cin.get();

  return 0;
}