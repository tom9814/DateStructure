#include <stdio.h>
#include <stdlib.h>

void insertsort(int *data, int len)
{
    int key;
    for (int i = 1; i < len; i++)
    {
        key = data[i];
        int j = i - 1;
        while (j >= 0 && data[j] > key)
        {
            //比key大的元素往后移动
            data[j + 1] = data[j];
            j--;
        }
        //找到插入位置后，插入key
        data[j + 1] = key;
    }
}

int main()
{
    int data[] = {47, 35, 60, 95, 77};
    int len = sizeof(data) / sizeof(data[0]);

    insertsort(data, len);

    for (int i = 0; i < len; i++)
    {
        printf("%d ", data[i]);
    }

    system("pause");
    return 0;
}