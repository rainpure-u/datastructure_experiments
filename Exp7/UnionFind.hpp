#ifndef UNIONFIND_HPP
#define UNIONFIND_HPP
// 封装并查集类

class UnionFind
{
    private:
        int *parent; // 存储父节点的数组

    public:
        UnionFind(int n); // 构造函数
        ~UnionFind(); // 析构函数
        int Find(int x); // 查找元素x的根节点
        void Union(int x, int y); // 合并集合x和集合y
        bool IsSameSet(int x, int y); // 判断元素x和元素y是否在同一个集合
};

inline UnionFind::UnionFind(int n)
{
    parent = new int[n];
    for(int i = 0; i < n; i++)
    {
        parent[i] = i; // 初始化每个节点的父节点为自身
    }
}

inline UnionFind::~UnionFind()
{
    if(parent != nullptr)
    {
        delete[] parent;
        parent = nullptr; // 逐个释放内存
    }
}

inline int UnionFind::Find(int e)
{
    while(parent[e] != e)
    {
        parent[e] = parent[parent[e]]; // 路径压缩
        e = parent[e]; // 更新当前节点为父节点
    }
    return e; // 返回根节点
}

inline void UnionFind::Union(int x, int y)
{
    x = Find(x); // 查找x的根节点
    y = Find(y); // 查找y的根节点
    if(x != y) // 如果x和y不在同一个集合
    {
        parent[x] = y; // 合并集合x和集合y
    }
}

inline bool UnionFind::IsSameSet(int x, int y)
{
    return Find(x) == Find(y); // 如果x的根节点等于y的根节点，则x和y在同一个集合
}


#endif