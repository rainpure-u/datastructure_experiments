#ifndef LINKLIST_H
#define LINKLIST_H
#include "Node.hpp" // 引入节点模板类

#define POSITIVE_RESULT 1
#define NEGATIVE_RESULT 0
#define ERROR -1

// 单链表类
template <class Elemtype> class LinkList {
protected:
  // 单链表数据成员：
  Node<Elemtype> *head; // 头节点指针
  int length;           // 单链表长度，初始化为给定长度
public:
  // 单链表函数成员：
  LinkList(); // 默认无参构造函数 /1
  LinkList(Elemtype v[],
           int n);       // 带参构造函数，初始化单链表为v[]数组中的n个元素 /2
  virtual ~LinkList();   // 虚析构函数
  int GetLength() const; // 获取单链表长度 /3
  bool IsEmpty() const;  // 判断单链表是否为空 /4
  void Clear();          // 清空单链表 /5
  void Traverse(void (*Visit)(const Elemtype &e)) const; // 遍历单链表 /6
  int LocateElem(const Elemtype &e) const;   // 查找单链表中元素e的序号 /7
  int GetElem(int index, Elemtype &e) const; // 求指定位置的元素 /8
  int SetElem(int index, const Elemtype &e); // 更新指定位置的元素为e /9
  int DeleteElem(int index, Elemtype &e); // 删除指定位置的元素,通过引用返回 /10
  int InsertElem(int index, const Elemtype &e); // 在指定位置插入元素e /11
  LinkList(const LinkList<Elemtype> &L);        // 复制构造函数 /12
  LinkList<Elemtype> &
  operator=(const LinkList<Elemtype> &L); // 赋值运算符 /13
                                          // 其他功能可添加：...
  template <class Compare>
  void Sort(Compare comp); // 排序,comp为比较函数指针,泛型编程风格 /14
};

// 1.
template <class Elemtype> LinkList<Elemtype>::LinkList() {
  head = nullptr;
  length = 0;
}

// 析构函数
template <class Elemtype> LinkList<Elemtype>::~LinkList() { Clear(); }

// 2.
template <class Elemtype> LinkList<Elemtype>::LinkList(Elemtype v[], int n) {
  head = nullptr;
  length = 0;
  for (int i = 0; i < n; i++) {
    InsertElem(i, v[i]);
  }
}

// 3.
template <class Elemtype> int LinkList<Elemtype>::GetLength() const {
  return length;
}

// 4.
template <class Elemtype> bool LinkList<Elemtype>::IsEmpty() const {
  return length == 0;
}

// 5.
template <class Elemtype> void LinkList<Elemtype>::Clear() {
  while (head != nullptr) {
    // 从前向后释放节点
    Node<Elemtype> *p = head; // 接住当前头节点地址
    head = head->next;        // 头节点后移
    delete p;                 // 释放当前节点
  }
  length = 0; // 长度归零
}

// 6.
template <class Elemtype>
void LinkList<Elemtype>::Traverse(void (*Visit)(const Elemtype &e)) const {
  Node<Elemtype> *p = head;
  while (p != nullptr) {
    Visit(p->data);
    // Visit 是一个函数指针
    // 可以传入任何满足void类型、const Elemtype &e参数的函数（UNKNOWN）地址
    // 套用这个函数，实现效果为“遍历单链表，并对每个元素调用UNKNOWN”
    p = p->next;
  }
}

// 7.
template <class Elemtype>
int LinkList<Elemtype>::LocateElem(const Elemtype &e) const {
  int i = 0;
  Node<Elemtype> *p = head;
  while (p != nullptr) {
    if (p->data == e) {
      return i;
      break;
    }
    i++;
    p = p->next;
  }
  return ERROR; // 未找到元素e
}

// 8.
template <class Elemtype>
int LinkList<Elemtype>::GetElem(int index, Elemtype &e) const {
  if (index < 0 || index >= length) {
    return NEGATIVE_RESULT; // 索引超出范围
  }
  Node<Elemtype> *p = head;
  int i = 0; // 遍历计数器
  while (i < index) {
    p = p->next;
    i++;
  }
  e = p->data; // 通过引用返回

  return POSITIVE_RESULT;
}

// 9.
template <class Elemtype>
int LinkList<Elemtype>::SetElem(int index, const Elemtype &e) {
  if (index < 0 || index >= length) {
    return NEGATIVE_RESULT; // 索引超出范围
  }

  Node<Elemtype> *p = head;
  int i = 0; // 遍历计数器
  while (i < index) {
    p = p->next;
    i++;
  }
  p->data = e;

  return POSITIVE_RESULT;
}

// 10.
template <class Elemtype>
int LinkList<Elemtype>::DeleteElem(int index, Elemtype &e) {
  if (index < 0 || index >= length) {
    return NEGATIVE_RESULT; // 索引超出范围
  }

  if (index == 0) {
    // 删除第一个节点：head 后移，释放原首节点
    Node<Elemtype> *p = head;
    e = p->data;
    head = p->next;
    delete p;
  } else {
    // 找到前驱节点（index-1 位置）
    Node<Elemtype> *pre = head;
    for (int i = 0; i < index - 1; i++) {
      pre = pre->next;
    }
    Node<Elemtype> *p = pre->next; // 待删除节点
    e = p->data;
    pre->next = p->next; // 前驱跳过待删除节点
    delete p;
  }
  length--;

  return POSITIVE_RESULT;
}

// 11.
template <class Elemtype>
int LinkList<Elemtype>::InsertElem(int index, const Elemtype &e) {
  if (index < 0 || index > length) {
    return NEGATIVE_RESULT; // 索引超出范围
  }

  int i = 0; // 遍历计数器
  Node<Elemtype> *cur = head;
  // 特殊情况：index=0，插入为新的第一个节点（不带头节点）
  if (index == 0) {
    Node<Elemtype> *p = new Node<Elemtype>(e, head); // 新节点指向原第一个节点
    head = p;                                        // head 指向新插入的节点
    length++;
    return POSITIVE_RESULT;
  }

  // 游标遍历到index-1位置的节点
  while (i < index - 1) {
    cur = cur->next;
    i++;
  }

  // 使用构造函数开辟新节点
  Node<Elemtype> *p =
      new Node<Elemtype>(e, cur->next); // 新节点接住cur之后的链表
  cur->next = p;
  length++;

  return POSITIVE_RESULT;
}

// 12.
template <class Elemtype>
LinkList<Elemtype>::LinkList(const LinkList<Elemtype> &L) {
  // 深拷贝：尾插法复制 L 的每个结点，新表与 L 不共享任何结点
  head = nullptr;
  length = 0;
  Node<Elemtype> **tail = &head; // 指向"最后一个结点的 next 域"
  for (Node<Elemtype> *p = L.head; p != nullptr; p = p->next) {
    *tail = new Node<Elemtype>(p->data);
    tail = &((*tail)->next);
    length++;
  }
}

// 13.
template <class Elemtype>
LinkList<Elemtype> &LinkList<Elemtype>::operator=(const LinkList<Elemtype> &L) {
  if (this != &L) {
    Clear(); // 先释放原有结点（length 归零），再按尾插法深拷贝
    Node<Elemtype> **tail = &head;
    for (Node<Elemtype> *p = L.head; p != nullptr; p = p->next) {
      *tail = new Node<Elemtype>(p->data);
      tail = &((*tail)->next);
      length++;
    }
  }
  return *this;
}

// 14.
template <class Elemtype>
template <class Compare>
void LinkList<Elemtype>::Sort(Compare comp) {
  // 冒泡排序，用指针直接遍历
  for (int i = 0; i < length - 1; i++) {
    Node<Elemtype> *p = head;
    for (int j = 0; j < length - 1 - i; j++) {
      Node<Elemtype> *q = p->next;
      if (comp(q->data, p->data)) {
        // 交换数据
        Elemtype temp = p->data;
        p->data = q->data;
        q->data = temp;
      }
      p = p->next;
    }
  }
}
#endif