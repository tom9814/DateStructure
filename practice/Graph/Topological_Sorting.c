#include <stdio.h>
#include <stdlib.h>

typedef int vertextType;
typedef int EdgeType;

#define MAXSIZE 100

// 邻接矩阵结构体
typedef struct
{
    vertextType vertex[MAXSIZE];
    EdgeType arc[MAXSIZE][MAXSIZE];
    int vartex_num;
    int edge_num;
} Mat_Graph;

// 邻接表中的关联点结构体
typedef struct EdgeNode
{
    int edge_vex;
    struct EdgeNode *next;
} EdgeNode;

// 邻接表中的顶点结构体
typedef struct VertextNode
{
    int in;
    vertextType data;
    EdgeNode *head;
} VertextNode;

// 给VertextNode的数组起了一个别名
typedef VertextNode Adj_List[MAXSIZE];

// 邻接表中的顶点数组结构体
typedef struct
{
    Adj_List adj_list;
    int vertex_num;
    int edge_num;
} Adj_Graph;

typedef Adj_Graph *Adj_List_Graph;

// 栈的简单定义
int top = -1;
int stack[MAXSIZE];

// 进栈
void push(int e)
{
    if (top > MAXSIZE)
    {
        printf("满了\n");
        return;
    }

    top++;
    stack[top] = e;
}

// 出栈
int pop()
{
    if (top == -1)
    {
        printf("空的\n");
        return 0;
    }

    int elem = stack[top];
    top--;
    return elem;
}

// 栈是否为空
int isempty()
{
    if (top == -1)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

// 创建邻接矩阵
void create_graph(Mat_Graph *G)
{
    G->vartex_num = 14;
    G->edge_num = 20;

    for (int i = 0; i < G->vartex_num; i++)
    {
        G->vertex[i] = i;
    }

    for (int i = 0; i < G->vartex_num; i++)
    {
        for (int j = 0; j < G->vartex_num; j++)
        {
            G->arc[i][j] = 0;
        }
    }

    G->arc[0][4] = 1;
    G->arc[0][5] = 1;
    G->arc[0][11] = 1;
    G->arc[1][2] = 1;
    G->arc[1][4] = 1;
    G->arc[1][8] = 1;
    G->arc[2][5] = 1;
    G->arc[2][6] = 1;
    G->arc[2][9] = 1;
    G->arc[3][2] = 1;
    G->arc[3][13] = 1;
    G->arc[4][7] = 1;
    G->arc[5][8] = 1;
    G->arc[5][12] = 1;
    G->arc[6][5] = 1;
    G->arc[8][7] = 1;
    G->arc[9][10] = 1;
    G->arc[9][11] = 1;
    G->arc[10][13] = 1;
    G->arc[12][9] = 1;
}

// 将邻接矩阵转换成邻接表
void create_adj_graph(Mat_Graph G, Adj_List_Graph *ALG)
{
    EdgeNode *e;

    // 邻接表的初始化
    *ALG = (Adj_List_Graph)malloc(sizeof(Adj_Graph));
    (*ALG)->vertex_num = G.vartex_num;
    (*ALG)->edge_num = G.edge_num;

    for (int i = 0; i < G.vartex_num; i++)
    {
        (*ALG)->adj_list[i].in = 0;
        (*ALG)->adj_list[i].data = G.vertex[i];
        (*ALG)->adj_list[i].head = NULL;
    }

    // 邻接表创建链表的过程
    for (int i = 0; i < G.vartex_num; i++)
    {
        for (int j = 0; j < G.vartex_num; j++)
        {
            if (G.arc[i][j] == 1)
            {
                // 链表头插法
                e = (EdgeNode *)malloc(sizeof(EdgeNode));
                e->edge_vex = j;
                e->next = (*ALG)->adj_list[i].head;
                (*ALG)->adj_list[i].head = e;
                (*ALG)->adj_list[j].in++;
            }
        }
    }
}

// 拓扑排序
void Topological_Sort(Adj_List_Graph ALG)
{
    // 存储出栈顶点的下一个与其有关系的节点
    EdgeNode *e;
    // 存储出栈的顶点下标
    int curr;
    // 存储与出栈顶点有关联的顶点的下标
    int k;

    for (int i = 0; i < ALG->vertex_num; i++)
    {
        if (ALG->adj_list[i].in == 0)
        {
            push(i);
        }
    }

    while (isempty() != 0)
    {
        curr = pop();
        printf("V%d ->", ALG->adj_list[curr].data);
        e = ALG->adj_list[curr].head;

        // 处理出栈节点的链表后面的节点
        while (e != NULL)
        {
            k = e->edge_vex;
            ALG->adj_list[k].in--;
            if (ALG->adj_list[k].in == 0)
            {
                push(k);
            }
            e = e->next;
        }
    }
}

int main()
{
    Mat_Graph G;
    Adj_List_Graph ALG;
    create_graph(&G);
    create_adj_graph(G, &ALG);
    Topological_Sort(ALG);

    system("pause");
    return 0;
}