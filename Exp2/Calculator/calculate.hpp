#ifndef CALCULATE_HPP
#define CALCULATE_HPP

#include "SqStack.hpp"
#include <string>
#include <vector>

// 运算符优先级：+ - 为1，* / 为2，其余为0
int SetPriority(char op);

// 单次四则运算核：data1 op data2。出错（除零/不支持运算符）返回 false
bool Calculate_Core(int data1, int data2, char op, int &result);

// 中缀表达式转后缀表达式
std::vector<std::string> InfixToPostfix(const std::string &infix);

// 后缀表达式求值，失败返回 false
bool EvalPostfix(const std::vector<std::string> &tokens, int &result);

// 中缀表达式直接求值，失败返回 false
bool EvalInfix(const std::string &infix, int &result);

// 服务层入口（负责输入输出）
void Service_InfixToResult();     // 功能1：输入中缀，计算结果
void Service_InfixToPostfix();    // 功能2：输入中缀，展示等价后缀
void Service_PostfixToResult();   // 功能3：输入后缀，计算结果

#endif