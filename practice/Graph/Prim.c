#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

typedef char VertexType;
typedef int EdgeType;

#define MAXSIZE 100
//定义无限大的值
#define MAX 0x7fffffff

//图的结构体定义
typedef struct
{
    VertexType vertex[MAXSIZE];
    EdgeType arc[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}Mat_Grph;

//创建带权图
void Create_Graph(Mat_Grph *G)
{
    G->vertex_num = 9;
    G->edge_num = 15;
    G->vertex[0] = 'A';
    G->vertex[1] = 'B';
    G->vertex[2] = 'C';
    G->vertex[3] = 'D';
    G->vertex[4] = 'E';
    G->vertex[5] = 'F';
    G->vertex[6] = 'G';
    G->vertex[7] = 'H';
    G->vertex[8] = 'I';

    //带权邻接矩阵初始化
    for (int i = 0; i < G->vertex_num; i++)
    {
        for (int j = 0; j < G->vertex_num; j++)
        {
            if (i == j)
            {
                G->arc[i][j] = 0;
            }
            else
            {
                G->arc[i][j] = MAX;
            }
        }
    }

    //输入权值
    // A-B A-F
    G->arc[0][1] = 10;
    G->arc[0][5] = 11;

    // B-C B-G B-I
    G->arc[1][2] = 18;
    G->arc[1][6] = 16;
    G->arc[1][8] = 12;

    // C-D C-I
    G->arc[2][3] = 22;
    G->arc[2][8] = 8;

    // D-E D-G D-H D-I
    G->arc[3][4] = 20;
    G->arc[3][6] = 24;
    G->arc[3][7] = 16;
    G->arc[3][8] = 21;

    // E-F E-H
    G->arc[4][5] = 26;
    G->arc[4][7] = 7;

    // F-G G-H
    G->arc[5][6] = 17;

    //G-H
    G->arc[6][7] = 19;

    //复制粘贴另一边
    for (int i = 0; i < G->vertex_num; i++)
    {
        for (int j = 0; j < G->vertex_num; j++)
        {
            G->arc[j][i] = G->arc[i][j];
        }
    }
}

//最小生成树-普利姆算法
void prim(Mat_Grph *G)
{
    int i, j, k;
    //存放最小权值
    int min;
    //候选边
    int weight[MAXSIZE];
    //值表示出发点，下标表示到的点
    int vex_index[MAXSIZE];

    //先从顶点A开始
    weight[0] = 0;
    vex_index[0] = 0;

    for (i = 1; i < G->vertex_num; i++)
    {
        weight[i] = G->arc[0][i];
        vex_index[i] = 0;
    }

    for (i = 1; i < G->vertex_num; i++)
    {
        min = MAX;
        j = 0;
        //k存储找到的最小权值对应的顶点的下标
        k = 0;
        //寻找最小权值，并连接
        while (j < G->vertex_num)
        {
            if (weight[j] != 0 && weight[j] < min)
            {
                min = weight[j];
                k = j;
            }
            j++;
        }
        printf("(%c, %c)\n", G->vertex[vex_index[k]], G->vertex[k]);
        //连接的标志，说明此顶点无法再被连接
        weight[k] = 0;

        //找新连接顶点的待选路径
        for (j = 0; j < G->vertex_num; j++)
        {
            if (weight[j] != 0 && G->arc[k][j] < weight[j])
            {
                weight[j] = G->arc[k][j];
                vex_index[j] = k;
            }
        }
    }
}

int main()
{
    Mat_Grph G;
    Create_Graph(&G);
    prim(&G);

    system("pause");
    return 0;
}