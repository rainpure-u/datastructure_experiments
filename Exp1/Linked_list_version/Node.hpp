#ifndef NODE_HPP
#define NODE_HPP

// 数据成员：
template <class Elemtype> struct Node {
  Elemtype data;        // 数据域
  Node<Elemtype> *next; // 指针域

  // 构造函数：
  Node() {}; // 默认无参构造函数
  Node(Elemtype e, Node<Elemtype> *link = nullptr) // 此处link默认为nullptr
      : data(e), next(link) {} // 带参构造函数，设置头节点数据为e，指向指针为link
};

#endif
