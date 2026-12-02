#include <stdio.h>
#include <stdlib.h>

typedef int VertextType;
typedef int EdgeType;

#define MAXSIZE 100
#define MAX 0x7fffffff

//邻接矩阵
typedef struct
{
    VertextType vertex[MAXSIZE];
    EdgeType arc[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}Mat_Graph;

//邻接表节点
typedef struct EdgeNode
{   
    int edge_vex;
    int weight;
    struct EdgeNode *next;
}EdgeNode;

//邻接表顶点
typedef struct VertextNode
{
    int in;
    VertextType data;
    EdgeNode *head;
}VertextNode;

typedef VertextNode Adj_List[MAXSIZE];

//邻接表顶点数组
typedef struct
{
    Adj_List adj_list;
    int vertex_num;
    int edge_num;
}Adj_Graph;

typedef Adj_Graph *Adj_List_Graph;

//创建邻接矩阵
void create_graph(Mat_Graph *G)
{
    G->vertex_num = 10;
    G->edge_num = 13;

    for (int i = 0; i < G->vertex_num; i++)
    {
        G->vertex[i] = i;
    }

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

    G->arc[0][1] = 3;
    G->arc[0][2] = 4;
    G->arc[1][3] = 5;
    G->arc[1][4] = 6;
    G->arc[2][3] = 8;
    G->arc[2][5] = 7;
    G->arc[3][4] = 3;
    G->arc[4][6] = 9;
    G->arc[4][7] = 4;
    G->arc[5][7] = 6;
    G->arc[6][9] = 2;
    G->arc[7][8] = 5;
    G->arc[8][9] = 3;
}

//创建邻接表
void create_adj_graph(Mat_Graph G, Adj_List_Graph *ALG)
{
    EdgeNode *e;

    //初始化邻接表
    *ALG = (Adj_List_Graph)malloc(sizeof(Adj_Graph));
    (*ALG)->vertex_num = G.vertex_num;
    (*ALG)->edge_num = G.edge_num;

    for (int i = 0; i < G.vertex_num; i++)
    {
        (*ALG)->adj_list[i].in = 0;
        (*ALG)->adj_list[i].data = G.vertex[i];
        (*ALG)->adj_list[i].head = NULL;
    }

    for (int i = 0; i < G.vertex_num; i++)
    {
        for (int j = 0; j < G.vertex_num; j++)
        {
            if (G.arc[i][j] != 0 && G.arc[i][j] < MAX)
            {
                e = (EdgeNode*)malloc(sizeof(EdgeNode));
                e->edge_vex = j;
                e->weight = G.arc[i][j];
                e->next = (*ALG)->adj_list[i].head;
                (*ALG)->adj_list[i].head = e;
                (*ALG)->adj_list[j].in++;
            }
        }
    }
}

//关键路径
void critical_path(Adj_List_Graph ALG)
{
    EdgeNode *e;
    int top = -1;
    int top2 = -1;
    //拓扑排序用
    int stack[MAXSIZE];
    //用于反向计算ltv
    int stack2[MAXSIZE];
    //最早发生时间
    int etv[MAXSIZE];
    //最晚发生时间
    int ltv[MAXSIZE];
    //记录出栈顶点下标
    int curr;
    int k;

    for (int i = 0; i < ALG->vertex_num; i++)
    {
        //入度为0的顶点下标入栈
        if (ALG->adj_list[i].in == 0)
        {
            top++;
            stack[top] = i;
        }
    }

    //初始化etv
    for (int i = 0; i < ALG->vertex_num; i++)
    {
        etv[i] = 0;
    }

    while (top != -1)
    {
        //出stack，入stack2
        curr = stack[top];
        top--;
        printf("V%d -> ", ALG->adj_list[curr].data);

        top2++;
        stack2[top2] = curr;

        //处理出栈顶点的节点
        e = ALG->adj_list[curr].head;

        while (e != NULL)
        {
            k = e->edge_vex;
            ALG->adj_list[k].in--;
            if (ALG->adj_list[k].in == 0)
            {
                top++;
                stack[top] = k;
            }

            //计算etv
            if (etv[curr] + e->weight > etv[k])
            {
                etv[k] = etv[curr] + e->weight;
            }
            e = e->next;
        }
    }
    printf("End\n");

    //输出etv数组
    printf("etv: ");
    for (int i = 0; i < ALG->vertex_num; i++)
    {
        printf("%d -> ", etv[i]);
    }
    printf("End\n");

    //初始化ltv数组
    for (int i = 0; i < ALG->vertex_num; i++)
    {
        ltv[i] = etv[ALG->vertex_num - 1];
    }

    //计算ltv
    while (top2 != -1)
    {
        curr = stack2[top2];
        top2--;

        e = ALG->adj_list[curr].head;
        while (e != NULL)
        {
            k = e->edge_vex;

            if (ltv[k] - e->weight < ltv[curr])
            {
                ltv[curr] = ltv[k] - e->weight;
            }
            e = e->next;
        }
    }

    //输出ltv
    printf("ltv: ");
    for (int i = 0; i < ALG->vertex_num; i++)
    {
        printf("%d -> ", ltv[i]);
    }
    printf("End\n");

    for (int i = 0; i < ALG->vertex_num; ++i)
    {
        if (etv[i] == ltv[i])
        {
            printf("V%d -> ", i);
        }
    }
}

int main()
{
    Mat_Graph G;
    Adj_List_Graph ALG;
    create_graph(&G);
    create_adj_graph(G,&ALG);
    critical_path(ALG);

    system("pause");
    return 0;
}