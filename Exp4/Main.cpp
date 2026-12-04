#include "Btree.hpp"
#include <iostream>
#include <limits>
#include <string>
using namespace std;

// 主程序要求：
// 1.以括号表示法输入一个二叉树（右子树代表兄弟），节点名支持多字符人名
// 2.可递归输出后序遍历结果、非递归输出先序遍历结果、非递归输出后序遍历结果
// 3.可指定某个节点输出其所有长辈节点

int main()
{
    string tree_string;
    cout << "请以括号表示法输入一个二叉树：";
    getline(cin, tree_string);

    BTree<string> tree = BTree<string>(tree_string); // 以括号表示法生成一棵树
    cout << "后序遍历递归算法输出：";
    tree.PostOrder();
    cout << endl;
    cout << "先序遍历非递归算法输出：";
    tree.PreOrderRe();
    cout << endl;

    cout << "请输入指定人物名字，以查询其所有长辈：" << endl;
    string node;
    cin >> node;
    cout << node << "的所有长辈节点为：";
    tree.FindAllAncestor(node);

    // 双击运行时暂停，避免结果还没看清窗口就关闭
    cout << "按回车键退出..." << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();

    return 0;
}
