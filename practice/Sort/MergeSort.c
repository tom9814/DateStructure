#include <stdio.h>
#include <stdlib.h>

void merge(int *data, int left, int mid, int right)
{
    int temp[100];
    int i = left;  //左边部分的起始下标
    int j = mid + 1;  //右边部分的起始下标
    int k = 0;  //temp数组的下标
    while (i <= mid && j <= right)
    {
        //左半部分和右半部分的最小值依次放入temp里
        if (data[i] <= data[j])
        {
            temp[k++] = data[i++];
        }
        else
        {
            temp[k++] = data[j++];
        }
    }
    //左半部分还剩下的部分(如果有)
    while (i <= mid)
    {
        temp[k++] = data[i++];
    }
    //右半部分还剩下的部分(如果有)
    while (j <= right)
    {
        temp[k++] = data[j++];
    }
    //将temp数组的值拷贝回原数组
    for (int t = 0; t < k; t++)
    {
        data[left + t] = temp[t];
    }
}

void mergeSort(int *data, int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;
        //左半部分排序
        mergeSort(data, left, mid);
        //右半部分排序
        mergeSort(data, mid + 1, right);
        //将排好的左右两部分合并
        merge(data, left, mid, right);
    }
}

int main()
{
    int data[] = {47, 35, 60, 95, 77, 15, 28, 52, 80};
    int len = sizeof(data) / sizeof(data[0]);
    mergeSort(data, 0, len - 1);

    for(int i = 0; i < len; i++)
    {
        printf("%d ",data[i]);
    }

    system("pause");
    return 0;
}