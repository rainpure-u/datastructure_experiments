#include "calculate.hpp"
#include <iostream>
#include <cctype>
#include <string>
#include <vector>
using namespace std;

int SetPriority(char op)
{
    switch (op)
    {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

bool Calculate_Core(int data1, int data2, char op, int &result)
{
    switch (op)
    {
        case '+':
            result = data1 + data2;
            return true;
        case '-':
            result = data1 - data2;
            return true;
        case '*':
            result = data1 * data2;
            return true;
        case '/':
            if (data2 == 0)
            {
                return false; // 除数为零，表达式错误
            }
            result = data1 / data2;
            return true;
        default:
            return false; // 不支持的运算符
    }
}

std::vector<std::string> InfixToPostfix(const std::string &infix)
{
    std::vector<std::string> postfix;
    SqStack<char> opStack;
    const int n = (int)infix.size();

    // 向后缀追加一个单字符 token
    auto append = [&postfix](char ch) { postfix.emplace_back(1, ch); };

    for (int i = 0; i < n; i++)
    {
        char c = infix[i];
        if (c == '=') break;
        if (c == ' ' || c == '\t') continue;

        // 数字：把连续的数字字符合并成一个多位数（如 12、305）
        if (isdigit(c))
        {
            std::string number;
            while (i < n && isdigit(infix[i]))
            {
                number.push_back(infix[i]);
                i++;
            }
            i--; // 补回外层 for 的自增
            postfix.push_back(number);
        }
        // 左括号入栈
        else if (c == '(')
        {
            opStack.push('(');
        }
        // 右括号：弹出并输出直到左括号，左括号弹出但不输出
        else if (c == ')')
        {
            char top;
            while (opStack.getTop(top) == POSITIVE_RESULT && top != '(')
            {
                append(top);
                opStack.pop(top);
            }
            if (opStack.isEmpty()) return {}; // 右括号多余，表达式非法
            opStack.pop(top);                 // 弹出左括号（不输出）
        }
        // 运算符：按优先级弹出栈顶后入栈
        else
        {
            char top;
            while (opStack.getTop(top) == POSITIVE_RESULT && top != '(' &&
                   SetPriority(c) <= SetPriority(top))
            {
                append(top);
                opStack.pop(top);
            }
            opStack.push(c);
        }
    }

    while (!opStack.isEmpty())
    {
        char top;
        opStack.pop(top);
        if (top == '(') return {}; // 左括号没有闭合，表达式非法
        append(top);
    }

    return postfix;
}

// 弹出栈顶操作数，失败返回 false
static bool PopOperand(SqStack<int> &s, int &value)
{
    if (s.getTop(value) != POSITIVE_RESULT) return false;
    s.pop(value);
    return true;
}

bool EvalPostfix(const std::vector<std::string> &tokens, int &result)
{
    SqStack<int> operandStack;

    for (const std::string &tok : tokens)
    {
        if (isdigit(tok[0]))
        {
            operandStack.push(std::stoi(tok)); // 支持多位数
        }
        else // 运算符
        {
            int op2, op1, temp;
            if (!PopOperand(operandStack, op2)) return false;
            if (!PopOperand(operandStack, op1)) return false;

            if (!Calculate_Core(op1, op2, tok[0], temp)) return false;
            operandStack.push(temp);
        }
    }

    // 求值结束，栈中必须恰好剩一个元素，否则表达式本身不合法
    if (operandStack.getLength() != 1) return false;
    if (operandStack.getTop(result) != POSITIVE_RESULT) return false;
    return true;
}

bool EvalInfix(const std::string &infix, int &result)
{
    std::vector<std::string> postfix = InfixToPostfix(infix);
    return EvalPostfix(postfix, result);
}


// 读取表达式处理
static std::string ReadExpression(const char *prompt)
{
    std::string expr;
    std::cout << prompt;
    std::cin.ignore();      // 丢弃菜单输入残留的换行
    std::getline(std::cin, expr);
    return expr;
}

// 打印结果处理
static void PrintResult(bool ok, int result)
{
    if (ok)
        std::cout << "表达式的结果为：" << result << std::endl;
    else
        std::cout << "表达式错误" << std::endl;
}

// 功能1：输入中缀，计算结果
void Service_InfixToResult()
{
    std::string expr = ReadExpression("请输入一个中缀表达式，以\"=\"结束：");
    int result = 0;
    bool ok = EvalInfix(expr, result);
    PrintResult(ok, result);
}

// 功能2：输入中缀，展示等价后缀
void Service_InfixToPostfix()
{
    std::string expr = ReadExpression("请输入一个中缀表达式，以\"=\"结束：");
    std::vector<std::string> postfix = InfixToPostfix(expr);
    if (postfix.empty()) // 括号不匹配或空表达式
    {
        std::cout << "表达式错误" << std::endl;
        return;
    }

    std::cout << "等价的后缀表达式为：";
    for (size_t i = 0; i < postfix.size(); i++)
    {
        if (i > 0) std::cout << ' ';
        std::cout << postfix[i];
    }
    std::cout << std::endl;
}

// 功能3：输入后缀，计算结果
void Service_PostfixToResult()
{
    std::string expr = ReadExpression("请输入一个后缀表达式，以\"=\"结束：");

    // 切分后缀表达式：数字可以连续多位，运算符单字符，无需分隔符
    std::vector<std::string> tokens;
    for (size_t i = 0; i < expr.size(); i++)
    {
        char c = expr[i];
        if (c == '=') break;
        if (c == ' ' || c == '\t') continue;
        if (isdigit(c))
        {
            std::string number;
            while (i < expr.size() && isdigit(expr[i]))
            {
                number.push_back(expr[i]);
                i++;
            }
            i--;
            tokens.push_back(number);
        }
        else
        {
            tokens.push_back(std::string(1, c));
        }
    }

    int result = 0;
    bool ok = EvalPostfix(tokens, result);
    PrintResult(ok, result);
}

