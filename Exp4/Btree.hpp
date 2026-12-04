#ifndef BTREE_HPP
#define BTREE_HPP

#include <cstddef>
#include <iostream>
#include <string>
#include <stdio.h>
#include "Stack.hpp"
#ifndef MAXSIZE
#define MAXSIZE 100
#endif
using namespace std;

// 读出一个节点名：跳过前导空白，直到遇到结构符 '(' ')' ',' 为止
inline std::string ReadBTreeName(const std::string& str, size_t& i)
{
    while(i < str.size() && (str[i] == ' ' || str[i] == '\t' || str[i] == '\r' || str[i] == '\n'))
    {
        i++;
    }
    size_t start = i;
    while(i < str.size() && str[i] != '(' && str[i] != ')' && str[i] != ',')
    {
        i++;
    }
    size_t end = i;
    while(end > start && (str[end - 1] == ' ' || str[end - 1] == '\t'))
    {
        end--;
    }
    return str.substr(start, end - start);
}

template <class ElemType>
class BTree
{
private:
    // 二叉树的结构体定义
    typedef struct BTreeNode
    {
        ElemType data; // 树节点数据域
        struct BTreeNode *lchild, *rchild; // 树节点左右孩
    } BTreeNode;

    BTreeNode *root; // 树根根节点指针

public:
    BTree(const std::string& str);// 构造函数，括号表示法初始化树对象，此处是要使用传入的括号表示法字符串初始化树
    ~BTree();// 析构函数

    void PostOrder(); // 后序遍历，递归算法实现（外部接口）
    void PostOrder(BTreeNode* tree_root); // 带参后序遍历，非递归算法实现

    void PostOrderRe(); // 有参后序遍历，非递归算法实现
    void PreOrderRe(); // 先序遍历，非递归算法实现
    void FindAllAncestor(const ElemType& object); // 输出节点object的所有ancestor
    void ShowAncestor(BTreeNode* ancestor); // 输出某个ancestor节点及其同辈的值
                                            // 孩子兄弟表示法中右子树代表兄弟

    void DestroyBTree(); // 销毁二叉树，释放所有节点（外部接口）
    void DestroyBTree(BTreeNode* &tree_root); // 销毁二叉树，释放所有节点
};

// 
template <class ElemType>
BTree<ElemType>::BTree(const std::string& str)
{
    root = nullptr;

    // 先读出根节点名，根为空则视为空树
    size_t pos = 0;
    std::string rootName = ReadBTreeName(str, pos);
    if(rootName.empty())
    {
        return;
    }

    // 初始化根节点
    root = new BTreeNode;
    root->data = rootName;
    root->lchild = nullptr;
    root->rchild = nullptr;

    // 初始化栈，用于存储访问过的节点
    Stack<BTreeNode> stack;
    BTreeNode* cur = root; // 当前节点指针

    // 设置控制标识符
    int control = 0; // 0表示接入当前节点为左子树，1表示接入当前节点为右子树

    // 1.遇到名字，开辟新节点，赋值
    // 2.遇到"("，当前节点入栈，准备接入左孩子
    // 3.遇到","，准备接入右孩子
    // 4.遇到")"，栈顶节点出栈
    while(pos < str.size())
    {
        char c = str[pos];
        // 准备接入左孩子
        if(c == '(')
        {
            stack.Push(cur);
            control = 0;
            pos++;
        }
        // 准备接入右孩子
        else if(c == ',')
        {
            control = 1;
            pos++;
        }
        // 当前节点处理完毕，出栈，cur更新为出栈后的栈顶节点
        // 最后根节点弹出，结束循环
        else if(c == ')')
        {
            BTreeNode* garbage = nullptr;
            stack.Pop(garbage);
            pos++;
            if(stack.StackEmpty())
            {
                break;
            }
            stack.GetTop(cur);
        }
        // 遇到名字，开辟新节点，赋值，接树
        else
        {
            std::string name = ReadBTreeName(str, pos);
            if(name.empty())
            {
                continue; // 只有空白字符，重新扫描
            }

            // 从栈顶取父节点，接入新节点
            BTreeNode* parent = nullptr;
            if(!stack.GetTop(parent))
            {
                continue; // 没有父节点可接入，忽略该名字
            }

            BTreeNode* newNode = new BTreeNode;
            newNode->data = name;
            newNode->lchild = nullptr;
            newNode->rchild = nullptr;

            if(control == 0)
            {
                parent->lchild = newNode;
            }
            else
            {
                parent->rchild = newNode;
            }
            cur = newNode;
        }
    }
}

template <class ElemType>
BTree<ElemType>::~BTree()
{
    DestroyBTree();
}

template<class ElemType>
void BTree<ElemType>::PostOrder()
{
    PostOrder(root);
}

template<class ElemType>
void BTree<ElemType>::PostOrder(BTreeNode* tree_root)
{
    // 空节点直接返回
    if(tree_root == nullptr)
    {
        return;
    }
    //非空节点，先遍历左子树，再遍历右子树，最后访问根节点数据
    // 输出的部分顺序为：左、右、根
    PostOrder(tree_root->lchild);
    PostOrder(tree_root->rchild);
    cout << tree_root->data;
}

// 非递归算法需要手动出入栈操作

// 非递归后序遍历：双栈法
template <class ElemType> 
void BTree<ElemType>::PostOrderRe()
{
    if(root == nullptr)
    {
        return;
    }

    Stack<BTreeNode> stack1,stack2;

    BTreeNode* cur = root; // 当前节点指针
    stack1.Push(cur); // 根节点入栈
    while(!stack1.StackEmpty())
    {
        stack1.Pop(cur);
        stack2.Push(cur);
        if(cur->lchild != nullptr)
        {
            stack1.Push(cur->lchild);
        }
        if(cur->rchild != nullptr)
        {
            stack1.Push(cur->rchild);
        }
    }
    while(!stack2.StackEmpty())
    {
        BTreeNode* output = NULL;
        stack2.Pop(output);
        cout << output->data;
    }
}

// 非递归先序遍历:
template <class ElemType>
void BTree<ElemType>::PreOrderRe()
{
    if(root == nullptr)
    {
        return;
    }

    Stack<BTreeNode> stack;
    BTreeNode* cur = root; // 当前节点指针
    
    // 扫描遍历
    while(cur != nullptr || !stack.StackEmpty())
    {
        if(cur != nullptr)
        {
            cout << cur->data;
            stack.Push(cur);
            cur = cur->lchild;
        }
        else
        {
            BTreeNode* garbage = nullptr;
            stack.Pop(garbage);
            cur = garbage->rchild;
        }
    }
}

template <class ElemType>
void BTree<ElemType>::FindAllAncestor(const ElemType& object)
{
    if(root == nullptr)
    {
        printf("\n");
        return;
    }

    Stack<BTreeNode> pending; // 待访问节点栈，压入nullptr表示"左子树访问完毕，回溯一层"
    Stack<BTreeNode> ancestors; // 当前节点的真实祖先栈，栈顶为最近的祖先

    pending.Push(root);
    while(!pending.StackEmpty())
    {
        BTreeNode* cur = nullptr;
        pending.Pop(cur);

        // 遇到标记：左子树已访问完，该节点不再是当前路径上的祖先
        if(cur == nullptr)
        {
            BTreeNode* garbage = nullptr;
            ancestors.Pop(garbage);
            continue;
        }

        if(cur->data == object)
        {
            // 由近及远输出每个祖先节点及其所有同辈（兄长和弟幼）
            bool firstGroup = true;
            for(int i = 0; i < ancestors.GetNum(); i++)
            {
                BTreeNode* ancestor = ancestors.GetElement(i);

                if(!firstGroup)
                {
                    cout << "、";
                }
                firstGroup = false;

                // 父节点孩子链中排在ancestor之前的节点，就是它的兄长
                bool firstElder = true;
                if(i + 1 < ancestors.GetNum())
                {
                    BTreeNode* parent = ancestors.GetElement(i + 1);
                    for(BTreeNode* p = parent->lchild; p != nullptr && p != ancestor; p = p->rchild)
                    {
                        if(!firstElder)
                        {
                            cout << "、";
                        }
                        cout << p->data;
                        firstElder = false;
                    }
                }
                if(!firstElder)
                {
                    cout << "、";
                }

                ShowAncestor(ancestor); // 祖先本身及其弟幼
            }
            printf("\n");
            return;
        }

        if(cur->lchild != nullptr)
        {
            // 出栈顺序：左孩子、标记、右兄弟
            if(cur->rchild != nullptr)
            {
                pending.Push(cur->rchild);
            }
            pending.Push(nullptr); // 左子树处理完后回到这里
            ancestors.Push(cur); // 走左孩子，cur是真正的祖先
            pending.Push(cur->lchild);
        }
        else if(cur->rchild != nullptr)
        {
            // 走右孩子代表兄弟，不压祖先栈
            pending.Push(cur->rchild);
        }
    }

    cout << "节点 " << object << " 不存在" << endl;
}

template <class ElemType>
void BTree<ElemType>::ShowAncestor(BTreeNode* ancestor)
{
    bool first = true;
    BTreeNode* cur = ancestor;
    while(cur != nullptr)
    {
        if(!first)
        {
            cout << "、";
        }
        cout << cur->data;
        first = false;
        cur = cur->rchild;
    }
}


template <class ElemType>
void BTree<ElemType>::DestroyBTree()
{
    DestroyBTree(root);
}

template <class ElemType>
void BTree<ElemType>::DestroyBTree(BTreeNode* &tree_root)
{
    if(tree_root != nullptr)
    {
        DestroyBTree(tree_root->lchild);
        DestroyBTree(tree_root->rchild);
        delete tree_root;
        tree_root = nullptr;
    }
    // 通过递归销毁二叉树，从根向下遍历到叶子，再从叶子向上销毁节点
    // 这个调用顺序可以理解为后序遍历销毁，其他两种方法皆可
}

#endif // BTREE_HPP