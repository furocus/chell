#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 4096       //最大文字数設定
  // 入力を受け取る関数

int read_field(const char* message, char buffer[])
{
    while (1) {

        printf("%s", message);

        if (fgets(buffer, MAX_LENGTH, stdin) == NULL) {            //fgets はキーボードから文字列を読み込む関数です。
            return 0;
        }

        // 改行を削除 
        char* newline = strpbrk(buffer, "\r\n");//strpbrk は、文字列の中から指定した文字を探す関数です。

        if (newline != NULL) {                  //改行が見つかった場合\0に置き換え
            *newline = '\0';
        }
        else if (!feof(stdin)) {                //終了状態じゃない場合

            // 入力上限を超えた場合 
            int ch;

            while ((ch = getchar()) != '\n' &&
                ch != EOF) {                    //改行が入力終了に到達するまで、に残っている入力文字を読み飛ばす
            }

            printf("入力が長すぎます。再入力してください。\n");
            continue;
        }

        //空入力を確認 
        if (buffer[0] == '\0') {
            printf("空欄にはできません。\n");
            continue;
        }

        return 1;
    }
}


  // メイン処理

int main(void)
{
    char input[MAX_LENGTH];           //キーボードから入力した文字列
    char expected[MAX_LENGTH];        //期待する結果・正解
    char actual[MAX_LENGTH];          //実際に実行して得られた結果
    char commit[MAX_LENGTH];          //	コミット情報などの文字列

    // 現在時刻 
    time_t now = time(NULL);
    struct tm* time_info = localtime(&now);

    char date[64];

    if (time_info == NULL ||
        strftime(date, sizeof(date),
            "%Y-%m-%d %H:%M:%S",    
            time_info) == 0) {

        printf("日時を取得できません。\n");
        return 1;
    }

    printf("===== PR確認記録プログラム =====\n\n");

    // 入力 
    if (!read_field("実行した入力：", input)) {            //入力に失敗した場合はプログラムを終了する処理
        return 1;
    }

    // 期待値 
    if (!read_field("期待値：", expected)) {
        return 1;
    }

    // 実測 
    if (!read_field("実測結果：", actual)) {
        return 1;
    }

    // コミットID 
    if (!read_field("対象コミットID：", commit)) {
        return 1;
    }

    // ファイルを追記モードで開く 
    FILE* fp = fopen("pr_test_log.txt", "a");

    if (fp == NULL) {
        printf("記録ファイルを開けません。\n");
        return 1;
    }

    // 記録 
    fprintf(fp,
        "================================\n"
        "確認日時：%s\n"
        "入力：%s\n"
        "期待値：%s\n"
        "実測：%s\n"
        "対象コミット：%s\n"
        "================================\n\n",
        date,
        input,
        expected,
        actual,
        commit
    );                                             //横に置くと長くなるため縦にしています

    // ファイルを閉じる 
    if (fclose(fp) != 0) {                         //ファイルを正しく閉じられたか確認し、保存結果を画面に表示する処理
        printf("ファイルの保存に失敗しました。\n");
        return 1;
    }

    printf("\n記録が完了しました。\n");
    printf("保存先：pr_test_log.txt\n");

    return 0;
}
//説明：6番がメインで該当する