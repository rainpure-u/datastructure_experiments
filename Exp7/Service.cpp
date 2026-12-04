#include "Service.hpp"
#include "Graph.hpp"

void Menu()
{
    cout << "1. 创建图"<<endl;
    cout << "2. 添加边"<<endl;
    cout << "3. 修改边"<<endl;
    cout << "4. 删除边"<<endl;
    cout << "5. 输出邻接矩阵"<<endl;
    cout << "6. 输出Prim算法的给出的路径和最小生成树的权值"<<endl;
    cout << "7. 输出Kruskal算法的给出的路径和最小生成树的权值"<<endl;
    cout << "0. 退出"<<endl;
    cout << "请输入您的选择："<<endl;
}

void CreateGraph(Graph &g)
{
    int vexNum,arcNum;

    cout << "请输入图的顶点数和边数："<<endl;
    cin>> vexNum >> arcNum;
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1024, '\n');
        cout << "输入格式错误，请输入整数。" << endl;
        return;
    }
    if(vexNum <= 0 || vexNum > numMAX)
    {
        cout << "顶点数需在 1 ~ " << numMAX << " 之间。" << endl;
        return;
    }
    if(arcNum < 0 || arcNum > numMAX*(numMAX-1)/2)
    {
        cout << "边数需在 0 ~ " << numMAX*(numMAX-1)/2 << " 之间。" << endl;
        return;
    }

    Vex vex[numMAX];
    Arc arc[numMAX*(numMAX-1)/2];

    // 分别提示用户输入顶点表
    cout << "请依次输入" << vexNum << "个顶点的名称："<<endl;
    for(int i = 0; i < vexNum; i++)
    {
        Vex cur_vex;
        cin >> cur_vex.Name;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "输入格式错误。" << endl;
            return;
        }
        cur_vex.Code = to_string(i);  // Code 自动编号
        vex[i]=cur_vex;
    }

    cout << "请输入" << arcNum << "条边的信息（起点名称 终点名称 权值）"<<endl;
    for(int i = 0; i < arcNum; i++)
    {
        Arc cur_arc;
        int w;
        cin >> cur_arc.vex1.Name >> cur_arc.vex2.Name >> w;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "输入格式错误，权值应为整数。" << endl;
            return;
        }
        // Code 不用填，InsertArc 按 Name 查找
        cur_arc.weight=w;
        arc[i]=cur_arc;
    }

    if(!g.Input(vex,vexNum,arc,arcNum))
    {
        cout << "创建失败。"<<endl;
    }
    else
    {
        cout << "创建成功。"<<endl;
    }
}

void CreateGraphByMatrix(Graph &g, int vexNum, int (*adjMatrix)[numMAX])
{
    g.Input(vexNum,adjMatrix);
}

void AddEdge(Graph &g)
{
    Arc a;
    cout << "请输入要添加的边的起点名称、终点名称和权值："<<endl;
    cin >> a.vex1.Name >> a.vex2.Name >> a.weight;
    if(g.InsertArc(a))
    {
        cout << "添加成功"<<endl;
    }
    else
    {
        cout << "添加失败，可能原因：1.顶点不存在或自环 2.边已存在 3.图已满。"<<endl;
    }
}

void ChangeEdge(Graph &g)
{
    Arc a;
    cout << "请输入要修改的边的起点名称、终点名称和新的权值："<<endl;
    cin >> a.vex1.Name >> a.vex2.Name >> a.weight;
    if(g.UpdateArc(a))
    {
        cout << "修改成功"<<endl;
    }
    else
    {
        cout << "修改失败，边不存在。"<<endl;
    }
}

void DeleteEdge(Graph &g)
{
    Arc a;
    cout << "请输入要删除的边的起点名称、终点名称："<<endl;
    cin >> a.vex1.Name >> a.vex2.Name;
    if(g.DeleteArc(a.vex1.Name, a.vex2.Name))
    {
        cout << "删除成功"<<endl;
    }
    else
    {
        cout << "删除失败，边不存在。"<<endl;
    }
}

void OutputGraphByMatrix(Graph &g)
{
    g.OutputMatrix();
}

void OutputPathByPrim(Graph &g)
{
    Arc aPath[numMAX];
    int weight = g.PrimMinTree(aPath);
    if(weight == -1)
    {
        cout << "图为空图或单点图、无边图，无最小生成树。"<<endl;
        return;
    }
    cout << "最小生成树的权值总和为：" << weight << endl;
    
    int pathCount = g.GetVexNum()-1; // 最小生成树的边数为顶点数减一
    cout << "通过Prim算法构建的最小生成树的边集合为："<<endl;
    for(int i = 0; i < pathCount; i++)
    {
        cout << aPath[i].vex1.Name << " -> " << aPath[i].vex2.Name << endl;
    }
}

void OutputPathByKruskal(Graph &g)
{
    Arc aPath[numMAX];
    int weight = g.KruskalMinTree(aPath);
    if(weight == -1)
    {
        cout << "图为空图或单点图、无边图，无最小生成树。"<<endl;
        return;
    }
    cout << "最小生成树的权值总和为：" << weight << endl;

    int pathCount = g.GetVexNum()-1; 
    cout << "通过Kruskal算法构建的最小生成树的边集合为："<<endl;
    for(int i = 0; i < pathCount; i++)
    {
        cout << aPath[i].vex1.Name << " -> " << aPath[i].vex2.Name << endl;
    }
}
