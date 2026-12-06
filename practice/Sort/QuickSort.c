#include <stdio.h>
#include <stdlib.h>

int partition(int *data, int low, int high)
{
    int pivot = data[low];
    while (low < high)
    {
        while (low < high && data[high] >= pivot)
        {
            high--;
        }
        data[low] = data[high];

        while (low < high && data[low] <= pivot)
        {
            low++;
        }
        data[high] = data[low];
    }

    //low = high的时候
    data[low] = pivot;
    return low;
}

void quickSort(int *data, int low, int high)
{
    int pivot;
    if (low < high)
    {
        //对当前区间进行划分，并获取pivot的位置
        pivot = partition(data, low, high);
        //对pivot左边的部分进行快速排序
        quickSort(data, low, pivot - 1);
        //对pivot右边的部分进行快速排序
        quickSort(data, pivot + 1, high);
    }
}

int main()
{
    int data[] = {47, 35, 60, 95, 77, 15, 28};
    int len = sizeof(data) / sizeof(data[0]);
    quickSort(data, 0, len - 1);

    for (int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    system("pause");
    return 0;
}