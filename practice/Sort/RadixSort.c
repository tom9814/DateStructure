#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define RADIX 10

//获取某个数在某一位上的数字
int getDigit(int num, int pos)
{
    int radix = 1;
    for (int i = 1; i < pos; i++)
    {
        radix *= 10;
    }
    return (num / radix) % 10;
}

//获取数组中最大数的位数
int getMaxDigit(int *data, int len)
{
    int max = data[0];
    for (int i = 1; i < len; i++)
    {
        if (data[i] > max)
        {
            max = data[i];
        }
    }

    int digit = 0;  //位数
    while (max != 0)
    {
        digit++;
        max /= 10;
    }
    return digit;
}

//基数排序
void radixSort(int *data, int len)
{
    int maxDigit = getMaxDigit(data, len);  //最大位数决定排序轮次
    int bucket[RADIX][MAX];  
    int count[RADIX];  //每个桶的元素数量

    for (int pos = 1; pos <= maxDigit; pos++)
    {
        memset(count, 0, sizeof(count));
        //分配阶段，把每个元素放入对应的桶中
        for (int i = 0; i < len; i++)
        {
            int digit = getDigit(data[i], pos);
            bucket[digit][count[digit]++] = data[i];
        }
        //按桶的顺序重新搜集元素
        int index = 0;
        for (int i = 0; i < RADIX; i++)
        {
            for (int j = 0; j < count[i]; j++)
            {
                data[index++] = bucket[i][j];
            }
        }
    }
}

int main()
{
    int data[] = {170, 201, 321, 95, 843, 996, 57, 8, 241, 30};
    int len = sizeof(data) / sizeof(data[0]);

    radixSort(data, len);

    for (int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    system("pause");
    return 0;
}