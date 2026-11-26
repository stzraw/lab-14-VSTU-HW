#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#define N 100

double* fullelements(double *ptrarray, int n);
int putelements(double *ptrarray, int n);
double* calcelements(double *ptrarray, int n);
double sumelements(double *ptrarray, int begin, int end);
int findelement(double *ptrarray, int n, double element);
int lastposint(double *ptrarray, int n);
double lastposdbl(double *ptrarray, int n);
double maxdok(double *ptrarray, int n, int k);

int main()
{
    double array[N];
    int size, choice, begin, end, idx, resint, k;
    double elem, sum, resdbl, maxv;

    setlocale(LC_ALL, ".UTF8");

    printf("Введите размер массива (1..%d): ", N);
    scanf("%d", &size);

    if (size < 1 || size > N)
    {
        printf("Ошибка: неверный размер массива\n");
        return 0;
    }

    fullelements(array, size);

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА №14 =====\n");
        printf("1 - Задание 1 (Заполнение, печать, обнуление отрицательных)\n");
        printf("2 - Задание 2 (Сумма на интервале и поиск элемента)\n");
        printf("3 - Задание 3 (Последний положительный элемент: int и double)\n");
        printf("4 - ДЗ (Максимум до позиции K включительно)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("\nИсходный массив:\n");
                fullelements(array, size);
                putelements(array, size);

                printf("\nПреобразованный массив (отрицательные обнулены):\n");
                calcelements(array, size);
                putelements(array, size);
                break;

            case 2:
                printf("\nВведите индексы begin и end (0..%d): ", size - 1);
                scanf("%d %d", &begin, &end);
                if (begin < 0 || end >= size || begin > end)
                {
                    printf("Ошибка: неверные границы индексов\n");
                }
                else
                {
                    sum = sumelements(array, begin, end);
                    printf("Сумма элементов от %d до %d: %.4lf\n", begin, end, sum);
                }

                printf("Введите значение элемента для поиска: ");
                scanf("%lf", &elem);
                idx = findelement(array, size, elem);
                if (idx == -1)
                {
                    printf("Элемент не найден (-1)\n");
                }
                else
                {
                    printf("Индекс найденного элемента: %d\n", idx);
                }
                break;

            case 3:
                resint = lastposint(array, size);
                resdbl = lastposdbl(array, size);
                if (resdbl < 0.0)
                {
                    printf("В массиве нет положительных элементов\n");
                }
                else
                {
                    printf("Последний положительный (int):    %d\n", resint);
                    printf("Последний положительный (double): %.4lf\n", resdbl);
                }
                break;

            case 4:
                printf("\nВведите позицию K (индекс от 0 до %d): ", size - 1);
                scanf("%d", &k);
                if (k < 0 || k >= size)
                {
                    printf("Ошибка: позиция K вне границ массива\n");
                }
                else
                {
                    maxv = maxdok(array, size, k);
                    printf("Максимальное значение до позиции %d включительно: %.4lf\n", k, maxv);
                }
                break;

            case 0:
                printf("Завершение работы.\n");
                break;

            default:
                printf("Ошибка: неверный пункт меню.\n");
                break;
        }
    } while (choice != 0);
    return 0;
}

double* fullelements(double *ptrarray, int n)
{
    int i;
    double x, h;

    h = (n > 1) ? ((2.2 - 0.2) / (n - 1)) : 0.0;
    for (i = 0; i < n; i++)
    {
        x = 0.2 + i * h;
        ptrarray[i] = 1.8 * pow(x, 2) - sin(10.0 * x);
    }
    return ptrarray;
}

int putelements(double *ptrarray, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        printf("array[%2d] = %8.4lf\n", i, ptrarray[i]);
    }
    return 0;
}

double* calcelements(double *ptrarray, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (ptrarray[i] < 0.0)
        {
            ptrarray[i] = 0.0;
        }
    }
    return ptrarray;
}

double sumelements(double *ptrarray, int begin, int end)
{
    int i;
    double s;

    s = 0.0;
    for (i = begin; i <= end; i++)
    {
        s += ptrarray[i];
    }
    return s;
}

int findelement(double *ptrarray, int n, double element)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (fabs(ptrarray[i] - element) < 0.0001)
        {
            return i;
        }
    }
    return -1;
}

int lastposint(double *ptrarray, int n)
{
    int i;

    for (i = n - 1; i >= 0; i--)
    {
        if (ptrarray[i] > 0.0)
        {
            return (int)ptrarray[i];
        }
    }
    return -1;
}

double lastposdbl(double *ptrarray, int n)
{
    int i;

    for (i = n - 1; i >= 0; i--)
    {
        if (ptrarray[i] > 0.0)
        {
            return ptrarray[i];
        }
    }
    return -1.0;
}

double maxdok(double *ptrarray, int n, int k)
{
    int i;
    double m;

    if (k >= n)
    {
        k = n - 1;
    }
    m = ptrarray[0];
    for (i = 1; i <= k; i++)
    {
        if (ptrarray[i] > m)
        {
            m = ptrarray[i];
        }
    }
    return m;
}