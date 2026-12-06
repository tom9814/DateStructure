#include <stdio.h>
#include <stdlib.h>

void binaryinsertsort(int *data, int len)
{
    int low, mid, high;
    int key;

    for (int i = 1; i < len; i++)
    {
        key = data[i];
        low = 0;
        high = i - 1;
        //找到key的插入点
        while (low <= high)
        {
            mid = (low + high) / 2;
            if (data[mid] > key)
            {
                //在mid左边
                high = mid - 1;
            }
            else
            {
                //在mid右边
                low = mid + 1; 
            }
        }
        //移动low后面的的位置
        int j = i - 1;
        while (j >= low)
        {
            data[j + 1] = data[j];
            j--;
        }
        //插入key
        data[low] = key;
    }
}

int main()
{
    int data[] = {47, 35, 60, 95, 77, 15, 28};
    int len = sizeof(data) / sizeof(data[0]);

    binaryinsertsort(data, len);

    for(int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    system("pause");
    return 0;
}