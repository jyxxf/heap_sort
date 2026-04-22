#ifdef _WIN32
#define _CRT_RAND_S
#endif
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define small_to_big 0
#define big_to_small 1

void swap(int *a, int *b)
{
    int c = *a;
    *a = *b;
    *b = c;
}

/// @brief
/// @param data
/// @param length
/// @return 1=error
static int check(int data[], size_t length)
{
    if (!length)
        return 0;
    for (size_t i = 0; i < length - 1; i++)
    {
        if (data[i] > data[i + 1])
            return 1;
    }
    return 0;
}

static void print_array(int data[], size_t length)
{
    for (size_t i = 0; i < length; i++)
        printf("%d\t", data[i]);
    putchar('\n');
}

/// @brief 获得较大的叶子节点的位置
/// @param data
/// @param index
/// @param length
/// @return
static size_t get_max_kid_index_position(int data[], size_t index, size_t length)
{
    if (index * 2 + 2 == length)
    {
        if (data[index] < data[2 * index + 1])
            return 2 * index + 1;
        else
            return index;
    }
    else
    {
        if (data[index] > data[2 * index + 1])
        {
            if (data[index] < data[2 * index + 2])
                return 2 * index + 2;
            else
                return index;
        }
        else
        {
            if (data[index] < data[2 * index + 2])
            {
                if (data[2 * index + 1] < data[2 * index + 2])
                    return 2 * index + 2;
                else
                    return 2 * index + 1;
            }
            else
                return 2 * index + 1;
        }
    }
}

/// @brief 对于每一个节点构造大顶堆
/// @param data
/// @param length
/// @param index
static void build_max_heap(int data[], size_t length, size_t index)
{
    size_t big_index;
    while (1)
    {
        big_index = get_max_kid_index_position(data, index, length);
        if (big_index != index)
        {
            swap(&data[big_index], &data[index]);
            index = big_index;
            if (index >= length / 2)
                break;
        }
        else
            break;
    }
}

/// @brief 构造大顶堆
/// @param data
/// @param length
static void build_heap(int data[], size_t length)
{
    size_t root_num = length / 2;
    while (root_num--)
        build_max_heap(data, length, root_num);
}

static void _heap_sort(int data[], size_t length)
{
    swap(&data[0], &data[--length]);

    if (length <= 1)
        return;
    build_max_heap(data, length, 0);
    _heap_sort(data, length);
}

void heap_sort(int data[], size_t length)
{
    build_heap(data, length);
    if (length > 1)
        _heap_sort(data, length);
}

int main(void)
{
    int *test_array;
    int *backup;
#ifdef unix
    srand(time(NULL));
#endif
#ifdef _WIN32
    clock_t running_time = clock();
#endif
    for (size_t i = 1; i < 1024; i++)
    {
        uint32_t length = i;
        test_array = malloc(sizeof(int) * length);
        backup = malloc(sizeof(int) * length);
        if (!test_array || !backup)
        {
            printf("fatal error\n");
            return 0;
        }
        for (size_t j = 0; j < length; j++)
        {
#ifdef unix
            test_array[j] = rand();
#elif defined _WIN32
            rand_s((uint32_t *)&test_array[j]);
#endif
            test_array[j] %= 1024;
        }
        memcpy(backup, test_array, sizeof(int) * length);
        heap_sort(test_array, length);

        if (check(test_array, length))
        {
            printf("error case: \n");
            print_array(backup, length);
            for (size_t j = 2; j <= length; j++)
            {
                memcpy(test_array, backup, sizeof(int) * j);
                heap_sort(test_array, j);
                if (check(test_array, j))
                {
                    printf("shortest case: \n");
                    print_array(backup, j);
                    print_array(test_array, j);
                    return 0;
                }
            }
            return 1;
        }
        else
        {
            free(test_array);
            free(backup);
        }
    }
#ifdef _WIN32
    printf("%d\n", clock() - running_time);
#endif
#if 0
    // test limit
    test_array = malloc(1024 * 1024 * sizeof(int));

    for (size_t i = 0; i < 1024 * 1024; i++) // 从小到大
        test_array[i] = i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024; i++) // 从大到小
        test_array[i] = 1024 * 1024 - i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 大小大小
        test_array[i] = 1024 * 1024 - i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = 1024 * 1024 - i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 小大小大
        test_array[i] = i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 大小小大
        test_array[i] = 1024 * 1024 - i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 小大大小
        test_array[i] = i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = 1024 * 1024 - i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");
#endif
    return 0;
}
