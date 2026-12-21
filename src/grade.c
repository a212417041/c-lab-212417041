/*
 * grade.c —— 你要完成的檔案
 * 每個函式目前都是「假的」回傳值,所以程式能編譯,但測試會失敗。
 * 一次完成一個 Level,執行 make test 看看過了幾關,再 commit + push。
 */
#include "grade.h"
#include <math.h>

/* ===== Level 1:運算 + 迴圈 ===== */
int sum_scores(int a[], int n)
{
    int sum = 0;
    int i;

    for (i = 0; i < n; i++)
        sum += a[i];

    return sum;
}

double average(int sum, int n)
{
    if (n <= 0)
        return 0.0;

    return (double)sum / n;
}

/* ===== Level 2:分支 ===== */
char grade_letter(int score)
{
    if (score >= 90)
        return 'A';
    if (score >= 80)
        return 'B';
    if (score >= 70)
        return 'C';
    if (score >= 60)
        return 'D';
    return 'F';
}

int curve(int score)
{
    if (score <= 0)
        return 0;

    return (int)(sqrt((double)score) * 10);
}

/* ===== Level 3:陣列 + 傳址 ===== */
int count_pass(int a[], int n)
{
    int count = 0;
    int i;

    for (i = 0; i < n; i++)
        if (a[i] >= 60)
            count++;

    return count;
}

void min_max(int a[], int n, int *min, int *max)
{
    int i;

    if (n <= 0) {
        *min = 0;
        *max = 0;
        return;
    }

    *min = *max = a[0];
    for (i = 1; i < n; i++) {
        if (a[i] < *min)
            *min = a[i];
        if (a[i] > *max)
            *max = a[i];
    }
}

/* ===== Level 4:傳值 vs 傳址 ===== */
void swap_by_value(int x, int y)
{
    /* 這個函式「故意」用傳值,已經寫好,不要改。
     * 執行程式後觀察:呼叫它之後,main 裡的變數有沒有被交換? */
    int t = x;
    x = y;
    y = t;
}

void swap(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

/* ===== Level 5:泡沫排序 ===== */
void bubble_sort(int a[], int n)
{
    int swaps;
    bubble_sort_count(a, n, &swaps);
}

void bubble_sort_count(int a[], int n, int *swaps)
{
    int i, j;

    *swaps = 0;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]);
                (*swaps)++;
            }
        }
    }
}

void bubble_sort_count_runs(int a[], int n, int *swaps, int *runs)
{
    int i, j;

    *swaps = 0;
    *runs = 0;
    for (i = 0; i < n - 1; i++) {
        (*runs)++;
        for (j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]);
                (*swaps)++;
            }
        }
    }
}

void bubble_sort_count_early(int a[], int n, int *swaps, int *runs)
{
    int i, j;
    int swapped;

    *swaps = 0;
    *runs = 0;
    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        (*runs)++;
        for (j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]);
                (*swaps)++;
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
}
