#ifndef GRAPH_HPP
#define GRAPH_HPP
#include <algorithm>
#include <cstring>
#include <iostream>
#include <string>
using namespace std;

#define numMAX 20 // 最大顶点数
#define StrMAX 100 // 最大字符串长度
#define MAX 10000 // 最大权重值
 
#include "SqList.hpp"
#include "UnionFind.hpp"

// 顶点信息
struct Vex
{
    string Code;  // 顶点索引标识（内部编号，用户无感知）
    string Name;  // 顶点名称（用户唯一标识）
};

// 边信息
struct Arc
{ 
    Vex vex1; // 弧头
    Vex vex2; // 弧尾
    int weight; // 弧权重
};

// 无向带权图：邻接矩阵对称写入（建图阶段完成对称化，不在算法里混用反向权重）
class Graph
{
    private:
        int AdjMatrix[numMAX][numMAX]; // 邻接矩阵（无向，上下三角对称）
        SqList<Vex> vexList{numMAX};   // 顶点表，预分配 numMAX 容量
        SqList<Arc> arcList{numMAX*(numMAX-1)/2}; // 边表，无向完全图上界
        int vexNum;                    // 当前顶点数

        // 工具：按顶点 Name 在 vexList 中查找索引，找不到返回 -1（Name 唯一性由实验保证）
        int FindVexIndex(const string &name) const
        {
            for(int i = 0; i < vexNum; i++)
            {
                if(vexList.GetElem()[i].Name == name)
                    return i;
            }
            return -1;
        }

    public:
        Graph(); // 构造函数
        ~Graph(); // 析构函数
        
        bool InsertVex(Vex svex); // 插入顶点
        bool DeleteVex(const string &vexName); // 按 Name 删除顶点
        bool UpdateVex(Vex svex); // 更新顶点信息
        bool InsertArc(Arc sarc); // 插入边（邻接矩阵对称写）
        bool DeleteArc(const string &vex1Name, const string &vex2Name); // 按两端顶点名称删除边
        bool UpdateArc(Arc sarc); // 更新边

        Arc GetArc(const string &vex1Name, const string &vex2Name); // 获取边
        Vex GetVex(const string &vexName); // 获取顶点信息
        void SetVexNum(int vexNum); // 设置顶点数
        int GetVexNum() const { return vexNum; } // 获取当前顶点数
        int GetArcNum() const { return arcList.GetLength(); } // 获取当前边数

        // 三个 Input：交互式 + 参数批量初始化 + 邻接矩阵初始化
        void Input();
        bool Input(Vex vex[], int n, Arc arc[], int m);
        void Input(int vexNum, int (*adjMatrix)[numMAX]); // 从邻接矩阵初始化，顶点名称由索引自动生成

        void OutputMatrix(); // 输出邻接矩阵
        int PrimMinTree(Arc aPath[]); // Prim 构建最小生成树，返回权值总和，aPath[]为最小路径边集合
        int KruskalMinTree(Arc aPath[]); // Kruskal 构建最小生成树，返回权值总和，aPath[]为最小路径边集合
};

// 构造/析构 

inline Graph::Graph()
{
    vexNum = 0;
    // 邻接矩阵初始化：对角线 0，其余 MAX（无穷）；上下三角对称写
    for(int i = 0; i < numMAX; i++)
    {
        AdjMatrix[i][i] = 0;
        for(int j = i + 1; j < numMAX; j++)
        {
            AdjMatrix[i][j] = MAX;
            AdjMatrix[j][i] = MAX;
        }
    }
}

inline Graph::~Graph()
{
    // vexList / arcList 各自调用 SqList 析构释放内存，无需手动处理
}

// 顶点操作 

inline bool Graph::InsertVex(Vex svex)
{
    if(vexNum >= numMAX)
        return false; // 顶点表满
    if(!vexList.Insert(vexNum, svex))
        return false; // 插入失败
    vexNum++;
    return true;
}

inline bool Graph::DeleteVex(const string &vexName)
{
    int i = FindVexIndex(vexName);
    if(i < 0)
        return false; // FindVexIndex返回-1,顶点不存在
    Vex garbage; // 垃圾顶点变量，用于接收删除的顶点信息
    if(!vexList.Delete(i, &garbage))
        return false; // 删除失败
    vexNum--;
    // 清除邻接矩阵该顶点对应的行列
    for(int k = 0; k < numMAX; k++)
    {
        AdjMatrix[i][k] = MAX;
        AdjMatrix[k][i] = MAX;
    }
    AdjMatrix[i][i] = 0;
    return true;
}

inline bool Graph::UpdateVex(Vex svex)
{
    int i = FindVexIndex(svex.Name);
    if(i < 0)
        return false; // FindVexIndex返回-1,顶点不存在
    return vexList.Update(i, svex); // 更新顶点信息
}

inline Vex Graph::GetVex(const string &vexName)
{
    Vex empty;
    empty.Code = "";
    empty.Name = "";
    int i = FindVexIndex(vexName);
    if(i < 0)
        return empty;  // FindVexIndex返回-1,顶点不存在
    return vexList.GetElem()[i]; // 调用顺序表的 GetElem() 方法获取顶点信息
}

// 边操作 

inline bool Graph::InsertArc(Arc sarc)
{
    int u = FindVexIndex(sarc.vex1.Name); // 按弧头顶点名称查找索引
    int v = FindVexIndex(sarc.vex2.Name); // 按弧尾顶点名称查找索引
    if(u < 0 || v < 0 || u == v)
        return false; // 顶点不存在或自环

    // 建图阶段完成对称化，邻接矩阵上下三角同时写
    AdjMatrix[u][v] = sarc.weight;
    AdjMatrix[v][u] = sarc.weight;

    // 检查是否已存在相同边（避免重复插入）
    for(int k = 0; k < arcList.GetLength(); k++)
    {
        Arc cur = arcList.GetElem()[k];
        // cur的弧头顶点和弧尾顶点，分别与v、u同时匹配 或分别与u、v同时匹配，则已存在相同边
        if((cur.vex1.Name == sarc.vex1.Name && cur.vex2.Name == sarc.vex2.Name)
        || (cur.vex1.Name == sarc.vex2.Name && cur.vex2.Name == sarc.vex1.Name))
        {
            return true; // 已存在，幂等返回
        }
    }

    return arcList.Insert(arcList.GetLength(), sarc); // 插入边
}

inline bool Graph::DeleteArc(const string &vex1Name, const string &vex2Name)
{
    int u = FindVexIndex(vex1Name);
    int v = FindVexIndex(vex2Name);
    if(u < 0 || v < 0)
        return false; // 顶点不存在
    // 邻接矩阵对称清除
    AdjMatrix[u][v] = MAX;
    AdjMatrix[v][u] = MAX;
    // 从边表中找并删除
    for(int k = 0; k < arcList.GetLength(); k++)
    {
        Arc cur = arcList.GetElem()[k];
        if((cur.vex1.Name == vex1Name && cur.vex2.Name == vex2Name)
        || (cur.vex1.Name == vex2Name && cur.vex2.Name == vex1Name))
        {
            Arc garbage; // 垃圾边变量，用于接收删除的边信息
            return arcList.Delete(k, &garbage); // 删除边
        }
    }
    return true;
}

inline bool Graph::UpdateArc(Arc sarc)
{
    int u = FindVexIndex(sarc.vex1.Name); // 按弧头顶点名称查找索引
    int v = FindVexIndex(sarc.vex2.Name); // 按弧尾顶点名称查找索引
    if(u < 0 || v < 0)
        return false; // 顶点不存在
    AdjMatrix[u][v] = sarc.weight;
    AdjMatrix[v][u] = sarc.weight;
    // 边表中找并更新权重
    for(int k = 0; k < arcList.GetLength(); k++)
    {
        Arc cur = arcList.GetElem()[k];
        // 边已经存在便更新
        if((cur.vex1.Name == sarc.vex1.Name && cur.vex2.Name == sarc.vex2.Name)
        || (cur.vex1.Name == sarc.vex2.Name && cur.vex2.Name == sarc.vex1.Name))
        {
            cur.weight = sarc.weight;
            return arcList.Update(k, cur); // 更新边权重
        }
    }
    // 边不存在则插入
    return InsertArc(sarc);
}

inline Arc Graph::GetArc(const string &vex1Name, const string &vex2Name)
{
    Arc empty;
    empty.weight = MAX;
    empty.vex1.Code = "";
    empty.vex2.Code = "";
    empty.vex1.Name = "";
    empty.vex2.Name = "";
    int u = FindVexIndex(vex1Name); // 按弧头顶点名称查找索引
    int v = FindVexIndex(vex2Name); // 按弧尾顶点名称查找索引
    if(u < 0 || v < 0)
        return empty; // 顶点不存在
    empty.weight = AdjMatrix[u][v];
    empty.vex1.Code = vexList.GetElem()[u].Code;
    empty.vex2.Code = vexList.GetElem()[v].Code;
    empty.vex1.Name = vex1Name;
    empty.vex2.Name = vex2Name;
    return empty;
}

inline void Graph::SetVexNum(int vexNum)
{
    this->vexNum = vexNum;
}

// Input 三个版本 

inline void Graph::Input()
{
    int n, m;
    cout << "请输入顶点个数（不超过 " << numMAX << "）：";
    cin >> n;
    if(n > numMAX) n = numMAX;
    cout << "请依次输入 " << n << " 个顶点的名称（Name）：" << endl;
    for(int i = 0; i < n; i++)
    {
        Vex v;
        cin >> v.Name;
        v.Code = to_string(i);  // Code 自动编号，用户无感知
        InsertVex(v);
    }
    cout << "请输入边的条数：";
    cin >> m;
    cout << "请依次输入 " << m << " 条边（起点名称 终点名称 权值）：" << endl;
    for(int i = 0; i < m; i++)
    {
        string c1, c2;
        int w;
        cin >> c1 >> c2 >> w;
        int u = FindVexIndex(c1);
        int v = FindVexIndex(c2);
        if(u < 0 || v < 0)
        {
            cout << "警告：顶点 " << c1 << " 或 " << c2 << " 不存在，跳过" << endl;
            continue;
        }
        Arc a;
        a.vex1.Code = vexList.GetElem()[u].Code;
        a.vex2.Code = vexList.GetElem()[v].Code;
        a.vex1.Name = vexList.GetElem()[u].Name;
        a.vex2.Name = vexList.GetElem()[v].Name;
        a.weight = w;
        InsertArc(a);
    }
}

inline bool Graph::Input(Vex vex[], int n, Arc arc[], int m)
{
    for(int i = 0; i < n; i++)
        if(!InsertVex(vex[i]))
            return false;
    for(int i = 0; i < m; i++)
        if(!InsertArc(arc[i]))
            return false;
    return true;
}

inline void Graph::Input(int vexNum, int (*adjMatrix)[numMAX])
{
    this->vexNum = vexNum;

    for(int i = 0; i < vexNum; i++)
    {
        // 设置索引和名称：Code 用索引字符串，Name 用"顶点+索引"
        Vex v;
        v.Code = to_string(i);
        v.Name = "顶点" + to_string(i);
        InsertVex(v);
    }

    // 拷贝邻接矩阵
    for(int i = 0; i < vexNum; i++)
        for(int j = i+1; j < vexNum; j++)
        {
            AdjMatrix[i][j] = adjMatrix[i][j];
            AdjMatrix[j][i] = adjMatrix[i][j];
        }
    
    // 非空边生成边表
    for(int i=0;i<vexNum;i++)
    {
        for(int j=i+1;j<vexNum;j++)
        {
            if(adjMatrix[i][j] != MAX)
            {
                Arc a;
                a.vex1 = vexList.GetElem()[i];
                a.vex2 = vexList.GetElem()[j];
                a.weight = adjMatrix[i][j];
                InsertArc(a);
            }
        }
    }
}

inline void Graph::OutputMatrix()
{
    for(int i = 0; i < vexNum; i++)
    {
        for(int j = 0; j < vexNum; j++)
        {
            string out = "";
            if(AdjMatrix[i][j] == MAX)
            {
                out = "INF"; // 表达空边
            }
            else
            {
                out = to_string(AdjMatrix[i][j]); 
            }
            cout << out << " ";
        }
        cout << endl;
    }
}
// Prim / Kruskal实现 

inline int Graph::PrimMinTree(Arc aPath[])
{
    if(vexNum <= 1) return 0; // 无边图或单点图，权重总和为0,直接返回

    bool inTree[numMAX] = {false}; // 访问标记，记录是否已加入树，初始全部为false
    int Sumweight = 0; // 记录生成树的权重总和

    // 初始化访问标记，vexlist[0]已访问
    inTree[FindVexIndex(vexList.GetElem()[0].Name)] = true;

    // 初始化路径数组，所有边都设为empty空边
    Arc empty;
    empty.weight = MAX;
    empty.vex1.Code = "";
    empty.vex2.Code = "";
    for(int i = 0; i < vexNum; i++)
        aPath[i] = empty;

    int arcCount = 0; // 最小生成树需要n-1条边，作为终止检测；作为aPath的索引
    while(arcCount < vexNum - 1)
    {
        int minWeight = MAX; // 记录当前最小权值
        int u_best =-1, v_best =-1; // 记录当前找到的最小边的起点和终点

        for(int u=0;u<vexNum;u++)
        {
            if(!inTree[u]) continue; // 跳过未访问的行

            for(int v=0;v<vexNum;v++)
            {
                if(inTree[v]) continue; // 跳过已访问的列
                if(AdjMatrix[u][v] == MAX) continue; // 跳过不存在的边

                // 冒泡搜出最小权值，被锁定访问的adj[u][v]于minWeight比较、交换
                if(AdjMatrix[u][v] < minWeight)
                {
                    minWeight = AdjMatrix[u][v];
                    u_best = u;
                    v_best = v;
                }
            }
        }

        if(u_best == -1) return -1; // 无边图，返回-1，表示无最小生成树

        Arc bestArc;
        // 最小边的起终点各项信息赋值
        bestArc.vex1.Code = vexList.GetElem()[u_best].Code;
        bestArc.vex2.Code = vexList.GetElem()[v_best].Code;
        bestArc.vex1.Name = vexList.GetElem()[u_best].Name;
        bestArc.vex2.Name = vexList.GetElem()[v_best].Name;
        bestArc.weight = minWeight; // 赋值最小权值
        aPath[arcCount++] = bestArc; // 将最小边加入路径数组

        Sumweight += minWeight; // 累加最小权值到权重总和
        inTree[v_best] = true; // 标记终点为已访问
    }
    return Sumweight;
}

inline int Graph::KruskalMinTree(Arc aPath[])
{
    // 核心：并查集实现
    UnionFind parent(vexNum);

    struct Edge // 
    {
        int u, v, w; // 边的两个顶点和权值
    }edges[vexNum * (vexNum - 1) / 2]; // 设置为边数组，最大为完全图的边数

    // 遍历邻接矩阵上三角，提取非空边的信息到edges
    int edgeCount = 0;
    for(int i = 0; i < vexNum; i++)
    {
        for(int j = i + 1; j < vexNum; j++)
        {
            if(AdjMatrix[i][j] != MAX)
            {
                edges[edgeCount].u = i;
                edges[edgeCount].v = j;
                edges[edgeCount].w = AdjMatrix[i][j];
                edgeCount++;
            }
        }
    }


    // 初始化路径数组，所有边都设为empty空边
    Arc empty;
    empty.weight = MAX;
    empty.vex1.Code = "";
    empty.vex2.Code = "";
    for(int i = 0; i < vexNum; i++)
        aPath[i] = empty;
    int Sumweight = 0; // 记录生成树的权重总和

    // 对边数组edges按权值排序（升序,或封装为其他排序函数）
    sort(edges, edges + edgeCount, [](Edge a, Edge b) { return a.w < b.w; });

    int arcCount = 0; // 最小生成树需要n-1条边，作为终止检测；作为aPath的索引
    // 遍历边数组edges，待选边的两个顶点：u和v，判断是否形成环，
    // 如果不形成环，则将边加入路径数组
    // 如果形成环，则跳过
    // 直到路径数组aPath填满
    for(int i = 0; i < edgeCount && arcCount < vexNum - 1; i++)
    {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        if(!parent.IsSameSet(u, v))
        {
            parent.Union(u, v); // 合并集合u和集合v
            aPath[arcCount].weight = w; // 将边(u,v)的权值加入路径数组
            aPath[arcCount].vex1.Code = vexList.GetElem()[u].Code; // 赋值边的起点为u
            aPath[arcCount].vex2.Code = vexList.GetElem()[v].Code; // 赋值边的终点为v
            aPath[arcCount].vex1.Name = vexList.GetElem()[u].Name; // 赋值边的起点名称为u
            aPath[arcCount].vex2.Name = vexList.GetElem()[v].Name; // 赋值边的终点名称为v
            arcCount++;
            Sumweight += w; // 累加边(u,v)的权值到权重总和
        }
    }

    if(arcCount < vexNum - 1) return -1; // 无边图，返回-1，表示无最小生成树

    return Sumweight;
}

#endif
