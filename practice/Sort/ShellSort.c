#include <stdio.h>
#include <stdlib.h>

void shellsort(int *data, int len)
{
    int temp;
    int step = len / 2;
    while (step >= 1)
    {
        for (int i = step; i < len; i++)
        {
            if (data[i] < data[i - step])
            {
                temp = data[i];
                int j = i - step;
                //继续向前比较
                while (j >= 0 && temp < data[j])
                {
                    data[j + step] = data[j];
                    j = j - step;
                }
                data[j + step] = temp;
            }
        }
        //缩小步长
        step = step / 2;
    }
}

int main()
{
    int data[] = {47, 35, 60, 95, 77, 15, 28, 52};
    int len = sizeof(data) / sizeof(data[0]);

    shellsort(data, len);

    for (int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    system("pause");
    return 0;
}