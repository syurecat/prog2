#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "popen_compat.h"
#include "console_utf8.h"

#define WIDTH  5
#define HEIGHT 5

/* 迷路の定義
   # : 壁
   . : 通路
   S : スタート
   G : ゴール
*/
char maze[HEIGHT][WIDTH + 1] = {
    "#####",
    "#..G#",
    "#.#.#",
    "#S..#",
    "#####"
};

/* キー入力を読み取る関数
   1文字だけの入力を受け付ける
   複数文字や矢印キーなどは無効とする
*/
int read_key(char *key)
{
    char line[128];
    int len;
    int ch;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    len = (int)strlen(line);

    /* 入力が長すぎた場合、残りを読み捨て */
    if (len > 0 && line[len - 1] != '\n') {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* 読み捨て */
        }
    }

    /* 最後の改行を取り除く */
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
        len--;
    }

    /* 1文字だけでなければ無効 */
    if (len != 1) {
        return -1;
    }

    *key = (char)tolower((unsigned char)line[0]);

    return 1;
}

/* gnuplotに渡すデータを作成する関数 */
void write_data(int player_x, int player_y)
{
    FILE *fp;
    int row, col;

    fp = fopen("maze_org.dat", "w");

    if (fp == NULL) {
        printf("データファイルを作成できません。\n");
        exit(1);
    }

    /* 1番目のデータ：壁 */
    for (row = 0; row < HEIGHT; row++) {
        for (col = 0; col < WIDTH; col++) {
            if (maze[row][col] == '#') {
                fprintf(fp, "%d %d\n",
                        col + 1, HEIGHT - row);
            }
        }
    }

    fprintf(fp, "\n\n");

    /* 2番目のデータ：プレイヤー */
    fprintf(fp, "%d %d\n",
            player_x + 1, HEIGHT - player_y);

    fprintf(fp, "\n\n");

    /* 3番目のデータ：ゴール */
    for (row = 0; row < HEIGHT; row++) {
        for (col = 0; col < WIDTH; col++) {
            if (maze[row][col] == 'G') {
                fprintf(fp, "%d %d\n",
                        col + 1, HEIGHT - row);
            }
        }
    }

    fclose(fp);
}

/* gnuplotで迷路を描画する関数 */
void draw_maze(FILE *gp, int player_x, int player_y)
{
    write_data(player_x, player_y);

    fprintf(gp, "set xrange [0.5:%d.5]\n", WIDTH);
    fprintf(gp, "set yrange [0.5:%d.5]\n", HEIGHT);
    fprintf(gp, "set size ratio -1\n");

    fprintf(gp, "set xtics 1\n");
    fprintf(gp, "set ytics 1\n");
    fprintf(gp, "set grid\n");

    fprintf(gp, "set xlabel 'X'\n");
    fprintf(gp, "set ylabel 'Y'\n");
    fprintf(gp, "set title 'MAZE GAME'\n");
    fprintf(gp, "set key outside\n");

    /* 壁・プレイヤー・ゴールを描画 */
    fprintf(gp,
        "plot 'maze_org.dat' index 0 using 1:2 "
        "with points pt 5 ps 2.5 lc rgb 'black' "
        "title 'Wall', "
        "'maze_org.dat' index 1 using 1:2 "
        "with points pt 7 ps 2.0 lc rgb 'red' "
        "title 'Player', "
        "'maze_org.dat' index 2 using 1:2 "
        "with points pt 7 ps 2.0 lc rgb 'green' "
        "title 'Goal'\n"
    );

    /* gnuplotに命令を送る */
    fflush(gp);
}

/* メイン関数 */
int main(void)
{
    console_use_utf8();
    
    int player_x = 1;
    int player_y = 3;

    int next_x;
    int next_y;

    int clear = 0;
    int game_over = 0;

    int input_result;
    char key;

    FILE *gp;

#ifdef _WIN32
    gp = _popen("gnuplot", "w");
#else
    gp = popen("gnuplot", "w");
#endif

    if (gp == NULL) {
        printf("gnuplotを起動できません。\n");
        return 1;
    }

    /* gnuplotの設定 */
    fprintf(gp, "set terminal qt size 500,500\n");
    fflush(gp);

    printf("================================\n");
    printf("       MAZE GAME\n");
    printf("================================\n");
    printf("w : 上へ移動\n");
    printf("a : 左へ移動\n");
    printf("s : 下へ移動\n");
    printf("d : 右へ移動\n");
    printf("q : ゲーム終了\n");
    printf("================================\n");

    /* ゲームの繰り返し */
    while (clear == 0 && game_over == 0) {

        /* 現在の迷路を表示 */
        draw_maze(gp, player_x, player_y);

        printf("\n現在位置：( %d, %d )\n",
               player_x + 1, HEIGHT - player_y);

        printf("キーを入力してください (w/a/s/d/q)：");
        fflush(stdout);

        input_result = read_key(&key);

        if (input_result == 0) {
            game_over = 1;
            break;
        }

        /* 入力が1文字でない場合 */
        if (input_result == -1) {
            printf("1文字だけ入力してください。\n");
            continue;
        }

        /* 使用できるキーか確認 */
        if (key != 'w' && key != 'a' &&
            key != 's' && key != 'd' &&
            key != 'q') {

            printf("w/a/s/d/q のいずれかを入力してください。\n");
            continue;
        }

        /* qが入力された場合 */
        if (key == 'q') {
            game_over = 1;
            break;
        }

        /* 次の移動先を設定 */
        next_x = player_x;
        next_y = player_y;

        if (key == 'w') {
            next_y--;
        }
        else if (key == 's') {
            next_y++;
        }
        else if (key == 'a') {
            next_x--;
        }
        else if (key == 'd') {
            next_x++;
        }

        /* 迷路の範囲を確認 */
        if (next_x < 0 || next_x >= WIDTH ||
            next_y < 0 || next_y >= HEIGHT) {

            printf("迷路の外には移動できません。\n");
            continue;
        }

        /* 壁との衝突判定 */
        if (maze[next_y][next_x] != '#') {

            player_x = next_x;
            player_y = next_y;

            printf("移動しました。\n");
        }
        else {
            printf("壁があります！移動できません。\n");
        }

        /* ゴール判定 */
        if (maze[player_y][player_x] == 'G') {
            clear = 1;
        }
    }

    /* ゲーム終了 */
    if (clear == 1) {
        draw_maze(gp, player_x, player_y);
        printf("\nおめでとうございます！\n");
        printf("ゴールに到着です！\n");
    }
    else {
        printf("\nゲームを終了します。\n");
    }

    /* gnuplotを終了する */
    fprintf(gp, "exit\n");
    fflush(gp);

#ifdef _WIN32
    _pclose(gp);
#else
    pclose(gp);
#endif

    return 0;
}
