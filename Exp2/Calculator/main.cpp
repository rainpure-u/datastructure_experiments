#include "calculate.hpp"
#include <iostream>
#include <limits>
using namespace std;

// 计算器服务层：
//   功能1 输入中缀表达式，直接计算结果
//   功能2 输入中缀表达式，展示等价的后缀表达式
//   功能3 输入后缀表达式，计算结果
// 运算为整数域四则运算（+ - * /），操作数为单个数字（0-9）

int main()
{
    cout << "欢迎使用计算器！" << endl;

    int choice = -1;
    while (choice != 0)
    {
        cout << "请输入您的选择（0.退出，1.中缀直接计算，2.中缀转后缀，3.后缀计算）：" << endl;
        cin >> choice;
        switch (choice)
        {
            case 0:
                cout << "感谢使用计算器！" << endl;
                break;
            case 1:
                Service_InfixToResult();
                break;
            case 2:
                Service_InfixToPostfix();
                break;
            case 3:
                Service_PostfixToResult();
                break;
            default:
                cout << "输入错误！" << endl;
                break;
        }
    }

    cout << "按回车键退出..." << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();

    return 0;
}