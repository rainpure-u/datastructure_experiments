#ifndef SERVICE_HPP
#define SERVICE_HPP
#include "Graph.hpp"

void Menu(); // 显示菜单
void CreateGraph(Graph& g); // 服务层IO，提示用户输入图的相关信息创建图
void CreateGraphByMatrix(Graph& g,int vexNum, int adjMatrix[numMAX][numMAX]); // 从邻接矩阵创建图

void AddEdge(Graph& g); // 添加边
void ChangeEdge(Graph& g); // 修改边（只能改动权）
void DeleteEdge(Graph& g); // 删除边

void OutputGraphByMatrix(Graph& g); // 输出邻接矩阵
void OutputPathByPrim(Graph& g); // 输出Prim算法的给出的路径和最小生成树的权值
void OutputPathByKruskal(Graph& g); // 输出Kruskal算法的给出的路径和最小生成树的权值

#endif