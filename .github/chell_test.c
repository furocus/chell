#include <stdio.h>    
#include <stdlib.h>    
#include <string.h>    
#include <wchar.h>      

/* ==========================================
   B：入力結果
========================================== */
typedef enum {
    INPUT_OK = 0,       // 入力成功
    INPUT_EMPTY,        // 空入力
    INPUT_EOF,          // 入力終了（EOF）
    INPUT_TOO_LONG,     // 入力文字数が上限を超えた
    INPUT_ERROR         // 入力エラー
} InputStatus;          // 入力結果を表す型をInputStatusという名前にする

/* ==========================================
   C：解析結果
========================================== */
typedef enum {
    PARSE_OK = 0,           // 解析成功
    PARSE_EMPTY,            // 空のコマンド
    PARSE_TOO_LONG,         // コマンドが長すぎる
    PARSE_TOO_MANY_ARGS,    // 引数が多すぎる
    PARSE_ERROR             // 解析エラー
} ParseStatus;              // 解析結果を表す型をParseStatusという名前にする

/* ==========================================
   D/E：実行結果
========================================== */
typedef enum {
    DISPATCH_CONTINUE = 0,  // 実行後、シェルを続ける
    DISPATCH_EXIT,          // シェルを終了する
    DISPATCH_ERROR          // コマンドの実行エラー
} DispatchStatus;           // 実行結果を表す型をDispatchStatusという名前にする

/* ==========================================
   シェル終了理由
========================================== */
typedef enum {
    SHELL_STOP_EOF = 0,         // EOFによって終了
    SHELL_STOP_EXIT,            // exitコマンドによって終了
    SHELL_STOP_INPUT_ERROR     // 入力エラーによって終了
} ShellStop;                    // シェルの終了理由を表す型

/* ==========================================
   Command構造体
========================================== */
typedef struct {
    int argc;               // コマンドの引数の数
    wchar_t** argv;         // コマンドと引数を保存する配列
    wchar_t* raw_line;      // 入力された元のコマンド文字列
} Command;                   // この構造体をCommandという名前にする

/* ==========================================
   テスト用の関数宣言
========================================== */
typedef struct {
    InputStatus inputs[8];          // 入力結果を最大8個保存する
    ParseStatus parses[8];          // 解析結果を最大8個保存する
    DispatchStatus dispatches[8];   // 実行結果を最大8個保存する

    int input_count;        // 用意した入力結果の個数
    int parse_count;        // 用意した解析結果の個数
    int dispatch_count;     // 用意した実行結果の個数

    int input_pos;          // 次に使用する入力結果の位置
    int parse_pos;          // 次に使用する解析結果の位置
    int dispatch_pos;       // 次に使用する実行結果の位置

    int input_calls;        // 入力関数が呼び出された回数
    int parse_calls;        // 解析関数が呼び出された回数
    int dispatch_calls;     // 実行関数が呼び出された回数
    int free_calls;         // メモリ解放関数が呼び出された回数
} TestContext;              // テストに必要な情報をまとめる構造体

/* ==========================================
   B：仮の入力処理
========================================== */
InputStatus fake_read_input(
    TestContext* ctx,       // テスト情報を受け取るポインタ
    wchar_t buffer[])       // 入力文字列を保存する配列
{
    ctx->input_calls++;     // 入力関数の呼び出し回数を1増やす

    if (ctx->input_pos >= ctx->input_count) { // 使用できる入力結果がなくなったか確認
        return INPUT_EOF;   // 入力終了を返す
    }

    InputStatus result =
        ctx->inputs[ctx->input_pos++]; // 現在の入力結果を取得し、位置を1進める

    if (result == INPUT_OK) {   // 入力成功の場合
        wcscpy(buffer, L"test"); // テスト用の文字列「test」をbufferにコピーする
    }

    return result;          // 入力結果を呼び出し元に返す
}

/* ==========================================
   C：仮の解析処理
========================================== */
ParseStatus fake_parse_command(
    TestContext* ctx,       // テスト情報を受け取るポインタ
    const wchar_t* line,    // 解析する文字列
    Command* command)       // 解析結果を保存する構造体へのポインタ
{
    ctx->parse_calls++;     // 解析関数の呼び出し回数を1増やす

    *command = (Command){ 0 }; // Command構造体のメンバーを初期化する

    if (ctx->parse_pos >= ctx->parse_count) { // 使用できる解析結果がなくなったか確認
        return PARSE_ERROR; // 解析エラーを返す
    }

    ParseStatus result =
        ctx->parses[ctx->parse_pos++]; // 現在の解析結果を取得し、位置を1進める

    if (result != PARSE_OK) {   // 解析に成功していない場合
        return result;          // その解析結果を返して終了する
    }

    /* テスト用メモリを確保 */

    command->raw_line =
        malloc(2 * sizeof(wchar_t)); // 元の文字列を保存するため2文字分のメモリを確保

    command->argv =
        malloc(sizeof(wchar_t*));   // 引数のポインタを1個保存するメモリを確保

    if (command->raw_line == NULL ||
        command->argv == NULL) {    // どちらかのメモリ確保に失敗したか確認

        free(command->raw_line);    // 確保できていたraw_lineのメモリを解放
        free(command->argv);        // 確保できていたargvのメモリを解放

        *command = (Command){ 0 };  // 構造体の中身を初期状態に戻す

        return PARSE_ERROR;         // 解析エラーを返す
    }

    command->raw_line[0] = L't';    // raw_lineの1文字目にtを保存
    command->raw_line[1] = L'\0';  // 2文字目に文字列の終わりを保存

    command->argv[0] =
        malloc(2 * sizeof(wchar_t)); // argv[0]に文字列を保存するメモリを確保

    if (command->argv[0] == NULL) { // メモリ確保に失敗したか確認
        free(command->argv);       // argvのメモリを解放
        free(command->raw_line);   // raw_lineのメモリを解放

        *command = (Command){ 0 }; // 構造体を初期状態に戻す

        return PARSE_ERROR;        // 解析エラーを返す
    }

    command->argv[0][0] = L't';   // argvの最初の文字にtを保存
    command->argv[0][1] = L'\0'; // 文字列の終わりを保存

    command->argc = 1;            // 引数の数を1に設定する

    return PARSE_OK;              // 解析成功を返す
}

/* ==========================================
   D/E：仮の組み込み処理
========================================== */
DispatchStatus fake_dispatch_command(
    TestContext* ctx,       // テスト情報を受け取るポインタ
    Command* command)       // 実行するコマンドの情報
{
    ctx->dispatch_calls++;  // 実行関数の呼び出し回数を1増やす

    if (ctx->dispatch_pos >= ctx->dispatch_count) { // 使用できる実行結果がなくなったか確認
        return DISPATCH_ERROR; // 実行エラーを返す
    }

    return ctx->dispatches[ctx->dispatch_pos++]; // 実行結果を返し、位置を1進める
}

/* ==========================================
   Commandのメモリ解放
========================================== */
void fake_command_free(
    TestContext* ctx,       // テスト情報を受け取るポインタ
    Command* command)       // 解放するCommand構造体へのポインタ
{
    if (command == NULL) {  // commandがNULLか確認
        return;             // NULLなら何もせず終了
    }

    if (command->argv != NULL) { // argvがNULLではないか確認
        for (int i = 0; i < command->argc; i++) { // 引数の数だけ繰り返す
            free(command->argv[i]); // 各引数の文字列のメモリを解放
        }

        free(command->argv); // 引数を保存していた配列のメモリを解放
    }

    free(command->raw_line); // 元の文字列を保存していたメモリを解放

    *command = (Command){ 0 }; // 構造体を初期状態に戻す

    ctx->free_calls++;      // メモリ解放関数の呼び出し回数を1増やす
}

/* ==========================================
   テスト対象：シェルの処理順序
========================================== */
ShellStop shell_run_test(TestContext* ctx) // シェルの処理をテストする関数
{
    wchar_t input[4098];    // 入力された文字列を保存する配列

    while (1) {             // 終了条件に到達するまで繰り返す

        Command command = { 0 }; // コマンド情報を初期化する

        /* B：入力 */

        InputStatus input_result =
            fake_read_input(ctx, input); // 仮の入力処理を呼び出して結果を取得

        if (input_result == INPUT_EOF) { // 入力終了か確認
            return SHELL_STOP_EOF;       // EOFによるシェル終了を返す
        }

        if (input_result == INPUT_ERROR) { // 入力エラーか確認
            return SHELL_STOP_INPUT_ERROR; // 入力エラーによる終了を返す
        }

        if (input_result == INPUT_EMPTY) { // 空入力か確認
            continue;                      // 次の入力処理へ進む
        }

        if (input_result == INPUT_TOO_LONG) { // 入力が長すぎるか確認
            continue;                         // 次の入力処理へ進む
        }

        /* C：解析 */

        ParseStatus parse_result =
            fake_parse_command(       // 仮のコマンド解析処理を呼び出す
                ctx,                  // テスト情報を渡す
                input,                // 入力された文字列を渡す
                &command              // 解析結果を保存する構造体のアドレスを渡す
            );

        if (parse_result != PARSE_OK) { // 解析に成功したか確認
            continue;                   // 失敗したら次の入力処理へ進む
        }

        /* D/E：実行 */

        DispatchStatus dispatch_result =
            fake_dispatch_command(ctx, &command); // コマンド実行処理を呼び出す

        /* 解析成功後は必ず解放 */

        fake_command_free(ctx, &command); // 使用したCommandのメモリを解放する

        /* exit要求 */

        if (dispatch_result == DISPATCH_EXIT) { // 終了要求が出されたか確認
            return SHELL_STOP_EXIT;             // exitによる終了を返す
        }

        /* ERRORの場合も次の入力へ進む */

        // DISPATCH_ERRORの場合もwhileの先頭に戻り、次の入力を受け付ける
    }
}

/* ==========================================
   テスト結果の確認
========================================== */
void check_result(
    const char* name,           // テストの名前
    TestContext* ctx,           // テスト情報へのポインタ
    ShellStop expected_stop,    // 期待するシェル終了理由
    int expected_parse,         // 期待する解析回数
    int expected_dispatch,      // 期待する実行回数
    int expected_free)          // 期待するメモリ解放回数
{
    ShellStop result = shell_run_test(ctx); // シェルのテストを実行し、終了理由を取得

    printf("\n-----------------------------\n"); // 区切り線を表示
    printf("テスト：%s\n", name);               // テスト名を表示

    printf("終了結果：%s\n",
        result == expected_stop ? "OK" : "NG"); // 終了理由が期待どおりか確認

    printf("解析回数：%s\n",
        ctx->parse_calls == expected_parse ? "OK" : "NG"); // 解析回数が正しいか確認

    printf("実行回数：%s\n",
        ctx->dispatch_calls == expected_dispatch ? "OK" : "NG"); // 実行回数が正しいか確認

    printf("解放回数：%s\n",
        ctx->free_calls == expected_free ? "OK" : "NG"); // メモリ解放回数が正しいか確認

    if (result == expected_stop &&
        ctx->parse_calls == expected_parse &&
        ctx->dispatch_calls == expected_dispatch &&
        ctx->free_calls == expected_free) { // すべての結果が期待どおりか確認

        printf("判定：テスト成功\n"); // すべて正しければ成功と表示
    }
    else {
        printf("判定：テスト失敗\n"); // 1つでも違えば失敗と表示
    }
}

/* ==========================================
   main：テスト開始
========================================== */
int main(void) // プログラムの開始地点
{
    TestContext ctx; // テストに必要な情報を保存する変数を作る

    printf("===== シェル動作確認テスト =====\n"); // テスト開始を表示

    /* ----------------------------------
       1. 正常入力
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // ctxの全メンバーを0に初期化する

    ctx.inputs[0] = INPUT_OK;    // 1回目の入力は成功
    ctx.inputs[1] = INPUT_EOF;   // 2回目の入力はEOF
    ctx.input_count = 2;         // 入力結果は全部で2個

    ctx.parses[0] = PARSE_OK;    // 解析結果は成功
    ctx.parse_count = 1;         // 解析結果は1個

    ctx.dispatches[0] = DISPATCH_CONTINUE; // 実行後もシェルを続ける
    ctx.dispatch_count = 1;                 // 実行結果は1個

    check_result(
        "正常入力",          // テスト名
        &ctx,                // テスト情報のアドレス
        SHELL_STOP_EOF,      // 期待する終了理由はEOF
        1,                   // 期待する解析回数は1回
        1,                   // 期待する実行回数は1回
        1                    // 期待する解放回数は1回
    );

    /* ----------------------------------
       2. 空行
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // テスト情報をすべて0に初期化

    ctx.inputs[0] = INPUT_EMPTY;  // 1回目の入力は空入力
    ctx.inputs[1] = INPUT_EOF;    // 2回目の入力はEOF
    ctx.input_count = 2;          // 入力結果は全部で2個

    check_result(
        "空行",               // テスト名
        &ctx,                 // テスト情報のアドレス
        SHELL_STOP_EOF,       // 期待する終了理由はEOF
        0,                    // 解析は行わない
        0,                    // コマンド実行は行わない
        0                     // メモリ解放は行わない
    );

    /* ----------------------------------
       3. EOF
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // テスト情報をすべて0に初期化

    ctx.inputs[0] = INPUT_EOF;    // 最初からEOF
    ctx.input_count = 1;          // 入力結果は1個

    check_result(
        "EOF",                 // テスト名
        &ctx,                  // テスト情報のアドレス
        SHELL_STOP_EOF,        // 期待する終了理由はEOF
        0,                     // 解析は行わない
        0,                     // コマンド実行は行わない
        0                      // メモリ解放は行わない
    );

    /* ----------------------------------
       4. 入力上限超過
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // テスト情報をすべて0に初期化

    ctx.inputs[0] = INPUT_TOO_LONG; // 1回目の入力は文字数超過
    ctx.inputs[1] = INPUT_EOF;      // 2回目の入力はEOF
    ctx.input_count = 2;            // 入力結果は2個

    check_result(
        "入力上限超過",       // テスト名
        &ctx,                 // テスト情報のアドレス
        SHELL_STOP_EOF,       // 期待する終了理由はEOF
        0,                    // 解析は行わない
        0,                    // コマンド実行は行わない
        0                     // メモリ解放は行わない
    );

    /* ----------------------------------
       5. 解析エラー
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // テスト情報をすべて0に初期化

    ctx.inputs[0] = INPUT_OK;     // 1回目の入力は成功
    ctx.inputs[1] = INPUT_EOF;    // 2回目の入力はEOF
    ctx.input_count = 2;          // 入力結果は2個

    ctx.parses[0] = PARSE_ERROR;  // 解析結果はエラー
    ctx.parse_count = 1;          // 解析結果は1個

    check_result(
        "解析エラー",         // テスト名
        &ctx,                 // テスト情報のアドレス
        SHELL_STOP_EOF,       // 期待する終了理由はEOF
        1,                    // 解析は1回行う
        0,                    // 実行は行わない
        0                     // Commandの解放は行わない
    );

    /* ----------------------------------
       6. 実行エラー
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // テスト情報をすべて0に初期化

    ctx.inputs[0] = INPUT_OK;     // 1回目の入力は成功
    ctx.inputs[1] = INPUT_EOF;    // 2回目の入力はEOF
    ctx.input_count = 2;          // 入力結果は2個

    ctx.parses[0] = PARSE_OK;     // 解析は成功
    ctx.parse_count = 1;          // 解析結果は1個

    ctx.dispatches[0] = DISPATCH_ERROR; // コマンド実行はエラー
    ctx.dispatch_count = 1;             // 実行結果は1個

    check_result(
        "実行エラー",         // テスト名
        &ctx,                 // テスト情報のアドレス
        SHELL_STOP_EOF,       // 期待する終了理由はEOF
        1,                    // 解析は1回
        1,                    // 実行は1回
        1                     // メモリ解放は1回
    );

    /* ----------------------------------
       7. exit要求
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // テスト情報をすべて0に初期化

    ctx.inputs[0] = INPUT_OK;     // 入力は成功
    ctx.input_count = 1;          // 入力結果は1個

    ctx.parses[0] = PARSE_OK;     // 解析は成功
    ctx.parse_count = 1;          // 解析結果は1個

    ctx.dispatches[0] = DISPATCH_EXIT; // 実行結果は終了要求
    ctx.dispatch_count = 1;            // 実行結果は1個

    check_result(
        "exit要求",            // テスト名
        &ctx,                  // テスト情報のアドレス
        SHELL_STOP_EXIT,       // 期待する終了理由はexit
        1,                     // 解析は1回
        1,                     // 実行は1回
        1                      // メモリ解放は1回
    );

    /* ----------------------------------
       8. exitの引数エラー
    ---------------------------------- */

    memset(&ctx, 0, sizeof(ctx)); // テスト情報をすべて0に初期化

    ctx.inputs[0] = INPUT_OK;     // 1回目の入力は成功
    ctx.inputs[1] = INPUT_EOF;    // 2回目の入力はEOF
    ctx.input_count = 2;          // 入力結果は2個

    ctx.parses[0] = PARSE_OK;     // 解析は成功
    ctx.parse_count = 1;          // 解析結果は1個

    ctx.dispatches[0] = DISPATCH_ERROR; // 実行結果はエラー
    ctx.dispatch_count = 1;             // 実行結果は1個

    check_result(
        "exitの引数エラー",   // テスト名
        &ctx,                 // テスト情報のアドレス
        SHELL_STOP_EOF,       // 期待する終了理由はEOF
        1,                    // 解析は1回
        1,                    // 実行は1回
        1                     // メモリ解放は1回
    );

    printf("\n===== 全テスト終了 =====\n"); // 全テストの終了を表示

    return 0; // 正常終了を表す0を返す
}
//3,仮の入力/解析/組み込み結果を返す確認用プログラムで、分岐を試す。
//1,B/C/D/Eと、呼び出す関数の宣言、渡す値、成功・空入力・終了・失敗の戻り値を合わせる。
//2,「正常入力・空行・EOF・入力上限超過・解析エラー」の5ケースで、次に呼ぶ処理と片付け場所を表にする。
//4,main → shell_run → Bの入力 → Cの解析 → D/Eの組み込み、の順につなぐ。
//6下の操作を実行し、入力・期待値・実測・対象コミットをPRへ残す。
//(補足説明）3がメインで、1,2,4,6は一部該当