#include "Graph.hpp"
#include "Service.hpp"
#include <iostream>
using namespace std;

int main()
{
    Graph g;
    CreateGraph(g);

    int choice = -1;

    while(choice != 0)
    {
        Menu();
        cin >> choice;
        switch(choice)
        {
            case 1:
                CreateGraph(g);
                break;
            case 2:
                AddEdge(g);
                break;
            case 3:
                ChangeEdge(g);
                break;
            case 4:
                DeleteEdge(g);
                break;
            case 5:
                OutputGraphByMatrix(g);
                break;
            case 6:
                OutputPathByPrim(g);
                break;
            case 7:
                OutputPathByKruskal(g);
                break;
            case 0:
                cout << "感谢测试！"<<endl;
                break;
            default:
                cout << "输入错误"<<endl;
                break;
        }
    }

    return 0;
}
