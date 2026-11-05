#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#define MAXSIZE 100

typedef char TreeType;

//二叉树的结构体定义
typedef struct TreeNode
{
    TreeType data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;

typedef TreeNode* ElemType;

//队列的定义
typedef struct
{
    ElemType *data;
    int front;
    int rear;
} Queue;

typedef TreeNode* BiTree;

char str[] = "ABDH#K###E##CFI###G#J##";
int idx = 0;

//创建二叉树
void createTree(BiTree *T)
{
    TreeType ch;
    ch = str[idx];
    idx++;
    if(ch == '#')
    {
        *T = NULL;
    }
    else
    {
        *T = (BiTree)malloc(sizeof(TreeNode));
        (*T)->data = ch;
        createTree(&(*T)->lchild);
        createTree(&(*T)->rchild);
    }
}

// 循环队列初始化
Queue *initqueue()
{
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->data = (ElemType *)malloc(sizeof(ElemType) * MAXSIZE);
    q->front = 0;
    q->rear = 0;
    return q;
}

// 入队
int equeue(Queue *q, ElemType e)
{
    if ((q->rear + 1) % MAXSIZE == q->front) // 如果front移动了，那么循环队列永远满不了
    {
        printf("满了\n");
        return 0;
    }
    q->data[q->rear] = e;
    q->rear = (q->rear + 1) % MAXSIZE;
    return 1;
}

// 出队
int dequeue(Queue *q, ElemType *e)
{
    if (q->front == q->rear)
    {
        printf("空队列\n");
        return 0;
    }
    *e = q->data[q->front];
    q->front = (q->front + 1) % MAXSIZE;
    return 1;
}

// 判断是否为空
int isEmpty(Queue *Q)
{
    if (Q->front == Q->rear)
    {
        printf("空的\n");
        return 1;
    }
    else
    {
        return 0;
    }
}

//获取队列元素数量
int queueSize(Queue *Q)
{
    if (!isEmpty(Q))
    {
        return Q->rear - Q->front;
    }
    else
    {
        return 0;
    }
}

//计算树的深度
int maxdepth(TreeNode* root)
{
    if (root == NULL)
    {
        return 0;
    }
    int depth = 0;
    Queue *q = initqueue();
    equeue(q,root);
    while (!isEmpty(q))
    {
        int count = queueSize(q);
        while (count > 0)
        {
            TreeNode *curr;
            dequeue(q,&curr);
            if (curr->lchild != NULL)
            {
                equeue(q,curr->lchild);
            }
            if (curr->rchild != NULL)
            {
                equeue(q,curr->rchild);
            }
            count--;
        }
        depth++;
    }
    return depth;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    BiTree T;
    createTree(&T);
    printf("%d\n", maxdepth(T));

    system("pause");
    return 0;
}