#ifndef SQ_STACK_H
#define SQ_STACK_H

#include <cstring>


#define DEFAULT_SIZE 100  // 默认栈容量
#define NEGATIVE_RESULT 0  // 负结果码
#define POSITIVE_RESULT 1   // 正结果码


template <class Elemtype>
class SqStack
{
protected:
    int top;            // 栈顶指针
    int maxSize;        // 栈的最大容量
    Elemtype *data;     // 元素存储空间

public:
    // 顺序栈的方法声明及重载编译系统默认方法声明：

    SqStack(int size = DEFAULT_SIZE);       // 构造函数 /1
    virtual~SqStack();                      // 析构函数
    int getLength() const;                  // 求栈的长度 /2
    bool isEmpty() const;                  // 判断栈是否为空 /3
    void clear();                          // 清空栈 1
    void traverse(void (*visit)(const Elemtype &e)) const;         // 遍历栈 /5
    int push(const Elemtype &e);           // 入栈 /6
    int getTop(Elemtype &e) const;         // 取顶元素，不实质性出栈/7
    int pop(Elemtype &e);                 // 出栈 /8

    SqStack(const SqStack<Elemtype> &S); // 深拷贝构造函数 /9
    SqStack<Elemtype> &operator=(const SqStack<Elemtype> &S); // 赋值运算符重载 /10
};

// 1.
template <class Elemtype>
SqStack<Elemtype>::SqStack(int size)
{
    top = -1;
    maxSize = size;
    data = new Elemtype[size];
}

// 2.
template <class Elemtype>
int SqStack<Elemtype>::getLength() const
{
    return top + 1;
}

// 3.
template <class Elemtype>
bool SqStack<Elemtype>::isEmpty() const
{
    return top == -1;
}

// 4.
template <class Elemtype>
void SqStack<Elemtype>::clear()
{
    top = -1;
}

// 5.
template <class Elemtype>
void SqStack<Elemtype>::traverse(void (*visit)(const Elemtype &e)) const
{
    for (int i = 0; i <= top; i++)
    {
        visit(data[i]);
    }
}

// 6.
template <class Elemtype>
int SqStack<Elemtype>::push(const Elemtype &e)
{
    if (top >= maxSize - 1)
    {
        return NEGATIVE_RESULT;
    }
    top++;
    data[top] = e;
    return POSITIVE_RESULT;
}

// 7.
template <class Elemtype>
int SqStack<Elemtype>::getTop(Elemtype &e) const
{
    if (top == -1)
    {
        return NEGATIVE_RESULT;
    }
    e = data[top]; // 通过引用返回栈顶元素
    return POSITIVE_RESULT;
}

// 8.
template <class Elemtype>
int SqStack<Elemtype>::pop(Elemtype &e)
{
    if (top == -1)
    {
        return NEGATIVE_RESULT;
    }
    e = data[top]; // 通过引用收取弹出的栈顶元素
    top--; // 栈顶下降
    return POSITIVE_RESULT;
}

// 9.
template <class Elemtype>
SqStack<Elemtype>::SqStack(const SqStack<Elemtype> &S)
{
    top = S.top;
    maxSize = S.maxSize;
    data = new Elemtype[maxSize];
    memcpy(data, S.data, maxSize * sizeof(Elemtype));
}

// 10.
template <class Elemtype>
SqStack<Elemtype> &SqStack<Elemtype>::operator=(const SqStack<Elemtype> &S)
{
    if (this != &S)
    {
        delete[] data; // 先释放原有数组，否则重新分配会泄漏
        top = S.top;
        maxSize = S.maxSize;
        data = new Elemtype[maxSize];
        memcpy(data, S.data, maxSize * sizeof(Elemtype));
    }
    return *this;
}

// 析构函数
template <class Elemtype>
SqStack<Elemtype>::~SqStack()
{
    delete[] data;
}

#endif