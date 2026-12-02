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

int treeArr[] = {70, 55, 49, 30, -1, 39, -1, -1, 53, -1, -1, -1, 80, 75, -1, -1, 98, 95, -1, -1, -1};
int idx = 0;

//创建二叉树
void createTree(BiTree *T)
{
    ElemType num;
    num = treeArr[idx++];

    if (num == -1)
    {
        *T = NULL;
    }
    else
    {
        *T = (BiTree)malloc(sizeof(TreeNode));
        (*T)->data = num;
        createTree(&(*T)->lchild);
        createTree(&(*T)->rchild);
    }
}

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

int main()
{
    BiTree T;
    createTree(&T);
    BiTree searchT;
    search_bst(T, 53, NULL, &searchT);
    Preorder(T);
    printf("\n");
    printf("%d\n", searchT->data);

    system("pause");
    return 0;
}