#ifndef STACK_HPP
#define STACK_HPP

#include <stack>
#include <stdio.h>
#include <malloc.h>
#include <iostream>


#ifndef MAXSIZE
#define MAXSIZE 100
#endif
template <class ElemType>
class Stack
{
private:
    typedef struct 
    {
        ElemType* data[MAXSIZE]; // 栈数组
        int Top; // 栈顶指针
    } SqStack;

    SqStack* stack;

public:
    Stack(); // 构造函数
    ~Stack(); // 析构函数
    bool Push(ElemType* e); // 元素e入栈
    bool Pop(ElemType* &e); // 元素e出栈,引用返回其地址
    bool GetTop(ElemType* &e); // 获取栈顶元素e的地址（指针的引用）,引用返回,不进行实质性的出栈操作
    bool StackEmpty(); // 判断栈是否为空
    int GetNum(); // 获取栈顶指针
    ElemType* GetElement(int suf); // 获取栈中栈指针为suf的元素
};

template <class ElemType>
Stack<ElemType>::Stack()
{
    stack = (SqStack*)malloc(sizeof(SqStack));
    stack->Top = -1;
}

template <class ElemType>
Stack<ElemType>::~Stack()
{
    free(stack);
}

template <class ElemType>
bool Stack<ElemType>::Push(ElemType* e)
{
    if(stack->Top >= MAXSIZE - 1)
    {
        return false;
    }
    stack->Top++;
    stack->data[stack->Top] = e;
    return true;
}

template <class ElemType>
bool Stack<ElemType>::Pop(ElemType* &e)
{
    if(stack->Top < 0)
    {
        return false;
    }
    e = stack->data[stack->Top];
    stack->Top--;
    return true;
}

template <class ElemType>
bool Stack<ElemType>::GetTop(ElemType* &e)
{
    if(stack->Top < 0)
    {
        return false;
    }
    e = stack->data[stack->Top];
    return true;
}

template <class ElemType>
bool Stack<ElemType>::StackEmpty()
{
    return stack->Top < 0;
}

template <class ElemType>
int Stack<ElemType>::GetNum()
{
    return stack->Top + 1;
}

template <class ElemType>
ElemType* Stack<ElemType>::GetElement(int suf)
{
    if(stack->Top < 0)
    {
        return NULL;
    }
    return stack->data[stack->Top - suf];
}

#endif // STACK_HPP
