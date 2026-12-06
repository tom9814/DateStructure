#include <stdio.h>
#include <stdlib.h>

void selectsort(int *data, int len)
{
    int min;
    for (int i = 0; i < len; i++)
    {
        min = i;
        for (int j = i; j < len; j++)
        {
            if (data[j] < data[min])
            {
                min = j;
            }
        }

        if (i != min)
        {
            int temp = data[min];
            data[min] = data[i];
            data[i] = temp;
        }
    }
}

int main()
{
    int data[] = {47, 35, 60, 95, 77, 15, 28};
    int len = sizeof(data) / sizeof(data[0]);

    selectsort(data, len);

    for (int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    system("pause");
    return 0;
}