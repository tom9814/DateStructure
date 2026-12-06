#include <stdio.h>
#include <stdlib.h>

void swap(int *data, int m, int n)
{
    int temp = data[m];
    data[m] = data[n];
    data[n] = temp;
}

void adjust(int *data, int root, int len)
{
    int child;
    int temp = data[root];
    child = 2 * root;  //左孩子的下标

    while (child <= len)
    {
        //child指向孩子里大的那一个
        if (child < len && data[child] < data[child + 1])
        {
            child++;
        }
        //如果节点比孩子大，则不需要调整
        if (temp > data[child])
        {
            break;
        }
        //子节点的值上移
        data[child / 2] = data[child];
        //继续向下调整
        child = child * 2;
    }
    //原来root的值放到最后的位置
    data[child/2] = temp;
}

void heapSort(int *data, int len)
{
    //建堆的过程
    for (int i = len / 2; i > 0; i--)
    {
        adjust(data, i, len);
    }
    //排序过程，堆顶最大值依次交换到数组末尾，并调整剩下的部分为大根堆
    for (int i = len; i > 1; i--)
    {
        swap(data, 1, i);
        adjust(data, 1, i - 1);
    }
}

int main()
{
    int data[] = {-1, 47, 35, 60, 95, 77, 15, 28};
    int len = sizeof(data) / sizeof(data[0]);

    heapSort(data,len - 1);

    for (int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    system("pause");
    return 0;
}