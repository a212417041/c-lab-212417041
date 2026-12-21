/*
 * main.c —— 已寫好,原則上不需修改。
 * 輸入格式(標準輸入):第一個數字是人數 n,接著 n 個 0~100 的整數分數。
 * 例:5 78 92 55 61 88
 */
#include <stdio.h>
#include "grade.h"

int main(void)
{
    int scores[MAX_N];
    int n, i;

    printf("作者:%s\n", AUTHOR);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("輸入錯誤:第一個數字必須是人數 1~%d\n", MAX_N);
        return 1;
    }
    for (i = 0; i < n; i++) {
        if (scanf("%d", &scores[i]) != 1 || scores[i] < 0 || scores[i] > 100) {
            printf("輸入錯誤:第 %d 個分數必須是 0~100 的整數\n", i + 1);
            return 1;
        }
    }

    int sum = sum_scores(scores, n);
    int min = 0, max = 0;
    min_max(scores, n, &min, &max);

    printf("人數:%d\n", n);
    printf("總分:%d\n", sum);
    printf("平均:%.2f\n", average(sum, n));
    printf("最高:%d  最低:%d\n", max, min);
    printf("及格人數:%d\n", count_pass(scores, n));

    printf("\n座號  原始分數  調分後  等第\n");
    for (i = 0; i < n; i++) {
        int curved = curve(scores[i]);
        printf("%4d  %8d  %6d    %c\n", i + 1, scores[i], curved,
               grade_letter(curved));
    }

    /* 傳值 vs 傳址 觀念實驗 */
    int x = scores[0], y = scores[n - 1];
    printf("\n[實驗] 原本      x=%d, y=%d\n", x, y);
    swap_by_value(x, y);
    printf("[實驗] 傳值交換後 x=%d, y=%d\n", x, y);
    swap(&x, &y);
    printf("[實驗] 傳址交換後 x=%d, y=%d\n", x, y);

    int swaps = 0;
    bubble_sort_count(scores, n, &swaps);
    printf("\n排序後(小到大):");
    for (i = 0; i < n; i++)
        printf(" %d", scores[i]);
    printf("\n交換次數:%d\n", swaps);

    {
        int sorted[] = {55, 61, 78, 88, 92};
        int b5_swaps = 0, b5_runs = 0;
        int early_swaps = 0, early_runs = 0;

        bubble_sort_count_runs(sorted, 5, &b5_swaps, &b5_runs);
        bubble_sort_count_early(sorted, 5, &early_swaps, &early_runs);
        printf("\n已排序陣列比較(55 61 78 88 92)\n");
        printf("B5: 交換次數=%d, 執行輪數=%d\n", b5_swaps, b5_runs);
        printf("提早結束:交換次數=%d, 執行輪數=%d\n",
               early_swaps, early_runs);
    }

    return 0;
}
