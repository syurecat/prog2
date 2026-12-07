#include <stdio.h>
int main(void)
{
    FILE *fp;
    int id, score;
    fp = fopen("file01.txt", "r");              // ファイルを開く ("r" = 読みこみ)
    for (int i = 0; i < 3; i++) {
        fscanf(fp, "%d %d", &id, &score);       // ファイルから読みこみ (scanfと同じ)
        printf("%d 月, %d 度 \n", id, score);
    }
    fclose(fp);                                 // ファイルを閉じる
    return 0;
}
