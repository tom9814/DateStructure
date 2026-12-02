#include <stdio.h>
#include <stdlib.h>
typedef int ElemType;

typedef struct TreeNode
{
    ElemType data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;

typedef TreeNode* BiTree;

//前序遍历
void Preorder(BiTree T)
{
    if (T == NULL)
    {
        return;
    }
    printf("%d ", T->data);
    Preorder(T->lchild);
    Preorder(T->rchild);
}

//二叉排序树的查找,parent指的是当前顶点的父顶点
int search_bst(BiTree T, int value, BiTree parent, BiTree *pos)
{
    if (T == NULL)
    {
        *pos = parent;
        return 0;
    }
    if (T->data == value)
    {
        *pos = T;
        return 1;
    }
    if (T->data > value)
    {
        return search_bst(T->lchild, value, T, pos);
    }
    else
    {
        return search_bst(T->rchild, value, T, pos);
    }
}

//二叉排序树的插入
int insert_bst(BiTree *T, int value)
{
    BiTree parent, pos;
    BiTree curr;

    int status = search_bst(*T, value, NULL, &pos);
    if (status == 0)
    {
        curr = (BiTree)malloc(sizeof(TreeNode));
        curr->data = value;
        curr->lchild = NULL;
        curr->rchild = NULL;
        //用于创建二叉排序树
        if (pos == NULL)
        {
            *T = curr;
        }
        else if (value < pos->data)
        {
            pos->lchild = curr;
        }
        else
        {
            pos->rchild = curr;
        }
        return 1;
    }
    //value在树中已经存在的情况
    else
    {
        return 0;
    }
}

int main()
{
    int i = 0;
    BiTree T = NULL;
    int treeArr[] = {70, 55, 49, 30, 39, 53, 80, 75, 98, 95};

    for (int i = 0; i < 10; i++)
    {
        insert_bst(&T, treeArr[i]);
    }

    Preorder(T);
    printf("\n");

    insert_bst(&T, 99);

    Preorder(T);
    printf("\n");

    system("pause");
    return 0;
}