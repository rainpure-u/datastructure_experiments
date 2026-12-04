#ifndef LINEARLIST_HPP
#define LINEARLIST_HPP
#include <iostream>
using namespace std;
template <class T>
class SqList
{
    private:
        T *elem;  // 存储元素的数组,nullptr表示空表
        int length; // 实际元素个数
        int listsize ; // 表的存储容量

    public:
        SqList();  // 构造函数（零容量空表）
        SqList(int capacity);  // 预留 capacity 容量，length 仍为 0
        ~SqList();  // 析构函数
        void InputList(int n, T x[]); // 初始化线性表（手动传参，n 为元素个数）
        void InputList(); // 初始化线性表(提示用户输入)
        void OutputList(); // 输出线性表
        bool Insert(int i, T x); // 在位置i插入元素x，返回成功和失败值
        bool Delete(int i,T* x); // 删除位置i的元素x，返回成功和失败值
        bool Update(int i,T x); // 更新位置i的元素x，返回成功和失败值
        int Locate(T x); // 根据元素查找在线性表中的位置
        
        int GetLength() const { return length; } // 当前表长
        int GetListSize() const { return listsize; } // 表的存储容量

        T* GetElem() { return elem; }             // 访问内部数组（非 const 视图）
        const T* GetElem() const { return elem; } // const 视图
};

template <class T>
SqList<T>::SqList()
{
    elem = nullptr;
    length = 0;
    listsize = 0;
}

template <class T>
SqList<T>::SqList(int capacity)
{
    if(capacity <= 0)
    {
        elem = nullptr;
        length = 0;
        listsize = 0;
    }
    else
    {
        elem = new T[capacity];
        length = 0;
        listsize = capacity;
    }
}

template <class T>
SqList<T>::~SqList()
{
    if(elem != nullptr)
    {
        delete[] elem;
        elem = nullptr;
    }
}

template <class T>
void SqList<T>::InputList(int n, T x[])
{
    elem = new T[n];
    for(int i = 0; i < n; i++)
    {
        elem[i] = x[i];
    }
    length = n;
    listsize = n;
}

template <class T>
void SqList<T>::InputList()
{
    T x;
    cout << "请输入线性表的元素(以0结束)：" << endl; //输入有待优化

    while(cin >> x && x != 0)
    {
        Insert(length,x);
        length++; 
    }
}

template <class T>
void SqList<T>::OutputList()
{
    for(int i = 0; i < length; i++)
    {
        cout << elem[i] << " ";
    }
    cout << endl;
}

template <class T>
bool SqList<T>::Insert(int i, T x)
{
    if(i < 0 || i > length)
    {
        return false;
    }
    if(length >= listsize)
    {
        return false;
    }

    for(int j = length; j >= i; j--)
    {
        elem[j] = elem[j-1]; // 后续元素逐个后移
    }
    elem[i] = x;
    length++; // 表长增加
    return true;
}

template <class T>
bool SqList<T>::Delete(int i,T* x)
{
    if(i < 0 || i >= length)
    {
        return false;
    }

    *x = elem[i];
    for(int j = i+1; j < length; j++)
    {
        elem[j-1] = elem[j]; // 原来位置的元素逐个前移
    }
    length--; // 表长减少
    return true;
}

template <class T>
bool SqList<T>::Update(int i,T x)
{
    if(i < 0 || i >= length)
    {
        return false;
    }
    elem[i] = x;
    return true;
}

template <class T>
int SqList<T>::Locate(T x)
{
    for(int i = 0; i < length; i++)
    {
        if(elem[i] == x)
        {
            return i;
        }
    }
    return -1; // 查找失败
}


#endif