#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define K_HIST 10
#define N_HIST 1000
#define R_MAX 40
#define HW_SIZE 10

static int isSeeded = 0;

int rand10(int mmax);
double rand_double(double dmin, double dmax);
int* rand10_arr(int n, int mmax);
double* rand_double_arr(int n, double dm);
void printHistogram(int* arr, int n, int k, int rMax);
int* reverseEveryK(int* begin, int* end, int k);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    printf("ЗАДАНИЕ 1\n");
    int m = rand10(10);
    int k;
    printf("Угадайте число от 1 до 10: ");
    scanf("%d", &k);

    if (k == m)
    {
        printf("Угадали! Загаданное число: %d\n", m);
    }
    else
    {
        printf("Не угадали. Было загадано число: %d\n", m);
    }

    printf("\nЗАДАНИЕ 2\n");
    printf("Случайное целое [1..10]: %d\n", rand10(10));
    printf("Случайное вещественное [-5.0..5.0]: %.2f\n", rand_double(-5.0, 5.0));

    int nTest = 5;
    int* intSeq = rand10_arr(nTest, 10);
    double* dblSeq = rand_double_arr(nTest, 5.0);

    if (intSeq != NULL)
    {
        printf("Массив из %d целых [1..10]: ", nTest);
        for (int i = 0; i < nTest; i++)
        {
            printf("%d ", intSeq[i]);
        }
        printf("\n");
        free(intSeq);
    }

    if (dblSeq != NULL)
    {
        printf("Массив из %d вещественных [-5..5]: ", nTest);
        for (int i = 0; i < nTest; i++)
        {
            printf("%.2f ", dblSeq[i]);
        }
        printf("\n");
        free(dblSeq);
    }

    printf("\nЗАДАНИЕ 3\n");
    int* histArr = rand10_arr(N_HIST, K_HIST);
    if (histArr != NULL)
    {
        printHistogram(histArr, N_HIST, K_HIST, R_MAX);
        free(histArr);
    }

    printf("\nЗАДАНИЕ 4 (Вариант 21)\n");
    int* hwArr = rand10_arr(HW_SIZE, 20);
    if (hwArr != NULL)
    {
        printf("Исходный массив: ");
        for (int i = 0; i < HW_SIZE; i++)
        {
            printf("%d ", hwArr[i]);
        }
        printf("\n");

        int stepK;
        printf("Введите K (размер группы для реверса): ");
        scanf("%d", &stepK);

        reverseEveryK(hwArr, hwArr + HW_SIZE, stepK);

        printf("После реверса каждых %d элементов: ", stepK);
        for (int i = 0; i < HW_SIZE; i++)
        {
            printf("%d ", hwArr[i]);
        }
        printf("\n");
        free(hwArr);
    }

    return 0;
}

int rand10(int mmax)
{
    if (!isSeeded)
    {
        srand((unsigned int)time(NULL));
        isSeeded = 1;
    }
    if (mmax <= 0)
    {
        return 1;
    }
    return 1 + rand() % mmax;
}

double rand_double(double dmin, double dmax)
{
    if (!isSeeded)
    {
        srand((unsigned int)time(NULL));
        isSeeded = 1;
    }
    return dmin + (dmax - dmin) * ((double)rand() / RAND_MAX);
}

int* rand10_arr(int n, int mmax)
{
    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (arr == NULL)
    {
        return NULL;
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand10(mmax);
    }
    return arr;
}

double* rand_double_arr(int n, double dm)
{
    double* arr = (double*)malloc((size_t)n * sizeof(double));
    if (arr == NULL)
    {
        return NULL;
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand_double(-dm, dm);
    }
    return arr;
}

void printHistogram(int* arr, int n, int k, int rMax)
{
    int counter[K_HIST] = { 0 };

    for (int i = 0; i < n; i++)
    {
        if (arr[i] >= 1 && arr[i] <= k)
        {
            counter[arr[i] - 1]++;
        }
    }

    int maxCount = counter[0];
    for (int i = 1; i < k; i++)
    {
        if (counter[i] > maxCount)
        {
            maxCount = counter[i];
        }
    }

    if (maxCount == 0)
    {
        return;
    }

    for (int i = 0; i < k; i++)
    {
        int stars = (int)((double)counter[i] / maxCount * rMax);
        printf("%2d (%3d) | ", i + 1, counter[i]);
        for (int j = 0; j < stars; j++)
        {
            putchar('*');
        }
        printf("\n");
    }
}

int* reverseEveryK(int* begin, int* end, int k)
{
    if (k <= 1)
    {
        return begin;
    }

    int* p = begin;
    while (p < end)
    {
        int* left = p;
        int* right = p + k - 1;
        if (right >= end)
        {
            right = end - 1;
        }

        while (left < right)
        {
            int tmp = *left;
            *left = *right;
            *right = tmp;
            left++;
            right--;
        }

        p += k;
    }

    return begin;
}