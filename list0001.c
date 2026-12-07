#include <stdio.h>
int main(void)
{
FILE *fp; // ファイルを扱うための変数 fp を用意
fp = fopen("file01.txt", "w"); // ファイルを開く（"w" = 書き込み）
fprintf(fp, "1 3\n"); // ファイルに書き込む（printf と同じ）
fprintf(fp, "2 4\n"); // ファイルに書き込む（printf と同じ）
fprintf(fp, "3 7\n"); // ファイルに書き込む（printf と同じ）
fclose(fp); // ファイルを閉じる（保存完了）
return 0;
}