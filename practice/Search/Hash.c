#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define HASHSIZE 13

typedef struct
{
    int key;
    int ocuppied;
}HashNode;

int key_arr[] = {19, 32, 45, 58, 26, 13, 39}; 
int ka_len = sizeof(key_arr) / sizeof(key_arr[0]);

//初始化哈希表
void initHash(HashNode HT[])
{
    for (int i = 0; i < HASHSIZE; i++)
    {
        HT[i].ocuppied = 0;
    }
}

//哈希函数
int Hash(int key)
{
    return key % HASHSIZE;
}

//插入哈希表(线性探测法)
int insert_Hash1(HashNode HT[], int key)
{
    int index = Hash(key);
    int count = 0;

    while (HT[index].ocuppied == 1 && count < HASHSIZE)
    {
        index = (index + 1) % HASHSIZE;
        count++;
    }

    if (count == HASHSIZE)
    {
        printf("哈希表已满!\n");
        return 0;
    }

    HT[index].key = key;
    HT[index].ocuppied = 1;
    return 1;
}

//插入哈希表(二次探测法)
int insert_Hash2(HashNode HT[], int key)
{
    int hash = Hash(key);
    int index;
    int i;

    for (int i = 0; i < HASHSIZE; i++)
    {
        index = (hash + i * i) % HASHSIZE;

        if (HT[index].ocuppied == 0)
        {
            HT[index].key = key;
            HT[index].ocuppied = 1;
            return 1;
        }
    }

    printf("无法插入!\n");
    return 0;
}

//查找哈希表(线性探测法)
int search_Hash1(HashNode HT[], int key, int *count)
{
    int index = Hash(key);
    int start = index;
    *count = 0;

    while (HT[index].ocuppied == 1)
    {
        (*count)++;
        if (HT[index].key == key)
        {
            //找到了
            return index;
        }

        index = (index + 1) % HASHSIZE;

        if (index == start)
        {
            //跑了一圈都没找到
            break;
        }
    }

    return -1;
}

//查找哈希表(二次探测法)
int search_Hash2(HashNode HT[], int key, int *count)
{
    int hash = Hash(key);
    int index;
    (*count) = 0;

    for (int i = 0; i < HASHSIZE; i++)
    {
        (*count)++;
        index = (hash + i * i) % HASHSIZE;

        if (HT[index].ocuppied == 0)
        {
            //找到一个空的就说明哈希表里没有key
            return -1;
        }

        if (HT[index].key == key)
        {
            return index;
        }
    }
    //没找到
    return -1;
}

//遍历哈希表
void PrintHash(HashNode HT[])
{
    for (int i = 0; i < HASHSIZE; i++)
    {
        if (HT[i].ocuppied == 1)
        {
            printf("%d : %d\n", HT[i].key, i);
        }
    }
}

//计算平均查找长度
float ASL(HashNode HT[])
{
    float ASL_result = 0;
    int count = 0;
    for (int i = 0; i < ka_len; i++)
    {
        search_Hash1(HT, key_arr[i], &count);
        ASL_result += count;
    }
    return (ASL_result / ka_len); 
}

void test01()
{
    printf("线性探测法的哈希表:\n");
    HashNode HT[HASHSIZE];
    initHash(HT);
    for (int i = 0; i < ka_len; i++)
    {
        insert_Hash1(HT, key_arr[i]);
    }
    PrintHash(HT);
    int count = 0;
    int pos = search_Hash1(HT, 58, &count);
    printf("58所对应的下标是: %d\n", pos);
    float ASL_result =  ASL(HT);
    printf("平均查找长度为%f\n", ASL_result);
}

void test02()
{
    printf("二分探测法的哈希表:\n");
    HashNode HT[HASHSIZE];
    initHash(HT);
    for (int i = 0; i < ka_len; i++)
    {
        insert_Hash2(HT, key_arr[i]);
    }
    PrintHash(HT);
    int count = 0;
    int pos = search_Hash2(HT, 58, &count);
    printf("58所对应的下标是: %d\n", pos);
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    test01();
    test02();

    system("pause");
    return 0;
}