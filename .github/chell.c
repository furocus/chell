#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>
#include <windows.h>
#include <shellapi.h>

#define MAX_LINE_LENGTH 4096  //最大文字数4096設定
#define MAX_ARGS 64           //最大数64個設定

  // 解析結果
typedef enum {
    PARSE_OK = 0,            //解析
    PARSE_EMPTY = 1,         //空入力
    PARSE_TOO_LONG = 2,      //入力が長い
    PARSE_TOO_MANY_ARGS = 3, //引数が多い
    PARSE_ERROR = 4          //解析失敗
} ParseStatus;
  // 入力結果
typedef enum {
    INPUT_OK = 0,            //入力○
    INPUT_EMPTY = 1,         //空入力
    INPUT_EOF = 2,           //終了
    INPUT_TOO_LONG = 3,      //文字数上限
    INPUT_ERROR = 4          //エラー
} InputStatus;
  // 実行結果
typedef enum {
    DISPATCH_CONTINUE = 0,   //シェルを続ける
    DISPATCH_EXIT = 1,       //終了
    DISPATCH_ERROR = 2       //実行中エラー
} DispatchStatus;
  // Command構造体
typedef struct {            //コマンドの情報をまとめて管理するための構造体を定義
    int argc;
    wchar_t** argv;
    wchar_t* raw_line;
} Command;
 //  B：入力処理
InputStatus read_input(wchar_t buffer[])     //wchar_t は、日本語などのワイド文字を扱うための型
{
    if (fgetws(buffer, MAX_LINE_LENGTH + 2, stdin) == NULL) {   //fgetws() は、キーボードからワイド文字列を読み込む関数です。
        if (feof(stdin)) {
            return INPUT_EOF;                 //feof(stdin) は、標準入力が終了状態になっているか確認
        }
        return INPUT_ERROR;                  //エラーの発生を伝える
    }

    // 改行が読み込まれたか先に確認 
    int had_newline = wcschr(buffer, L'\n') != NULL;    //入力された改行文字を調べる

    size_t len = wcslen(buffer);         //入力された文字列の長さの取得

    // 改行コードを削除 
    while (len > 0 &&          //文字列が空ではないことを確認
        (buffer[len - 1] == L'\n' || buffer[len - 1] == L'\r')) {       //文字列が空ではないことを確認,最後の文字が改行かどうか確認
        buffer[--len] = L'\0';
    }

    // 入力上限を確認 
    if (len > MAX_LINE_LENGTH || (!had_newline && !feof(stdin))) {   //入力文字列の上限の確認、改行が入力されておらず、入力終了でもない場合を判定

        // 改行まで残りの入力を読み飛ばす 
        if (!had_newline) {   //改行が残っていない場合の残りの入力の処理
            wint_t ch;

            while ((ch = getwchar()) != WEOF && ch != L'\n') {      //getwchar() は、標準入力からワイド文字を1文字読み込む関数
            }
        }

        return INPUT_TOO_LONG;
    }
    // 空行確認 
    if (len == 0) {
        return INPUT_EMPTY;
    }

    return INPUT_OK;
}
   //C：コマンド解析

ParseStatus parse_command( const wchar_t* line, Command* out_command)   //入力された文字列を解析して、コマンドと引数に分け、その結果を Command 構造体に保存する関数の宣言
{
    if (out_command == NULL || line == NULL) {    //結果を保存する場所が指定されていないか確認,解析する文字列が指定されていないか確認
        return PARSE_ERROR;
    }

    *out_command = (Command){ 0 };                //out_commandが指している構造体のメンバーをすべてゼロ相当の値に初期化

// 先頭にあるスペースとタブを読み飛ばす
    while (*line == L' ' || *line == L'\t') {
        line++;  // 次の文字に進む
    }

    // 文字列の終わりなら、空入力として終了する
    if (*line == L'\0') {
        return PARSE_EMPTY;  // 空入力を返す
    }

    // 文字列の長さを取得する
    size_t len = wcslen(line);  // lineの文字数をlenに保存する

    // 最大文字数を超えていないか確認する
    if (len > MAX_LINE_LENGTH) {
        return PARSE_TOO_LONG;  // 長すぎる場合は終了する
    }

    // 元の文字列を保存する
    wchar_t* copy = malloc((len + 1) * sizeof(wchar_t));
    // len + 1文字分のメモリを確保する
    // +1は文字列の終わりを表すL'\0'のため

    // メモリ確保に失敗していないか確認する
    if (copy == NULL) {
        return PARSE_ERROR;  // 失敗したら解析エラーを返す
    }

    // 文字列をコピーする
    if (wcscpy_s(copy, len + 1, line) != 0) {
        free(copy);          // 確保したメモリを解放する
        return PARSE_ERROR;  // コピー失敗を返す
    }

    // コピーした文字列をCommand構造体に保存する
    out_command->raw_line = copy;

    // 引用符と演算子の確認

    // 引用符の内側にいるかどうかを記録する
    int in_quotes = 0;  // 0は外側、1は内側

    // 文字列の先頭から終わりまで1文字ずつ確認する
    for (size_t i = 0; copy[i] != L'\0'; i++) {

        // 現在の文字がダブルクォーテーションか確認する
        if (copy[i] == L'"') {

            int j = (int)i - 1;  // 1つ前の文字の位置
            int backslash_count = 0;  // \ の連続数を数える

            // ダブルクォーテーションの直前にある
            // バックスラッシュの数を数える
            while (j >= 0 && copy[j] == L'\\') {
                backslash_count++;  // バックスラッシュを1つ数える
                j--;                // さらに前の文字へ進む
            }

            // バックスラッシュが偶数個なら
            // 引用符の内側と外側を切り替える
            if (backslash_count % 2 == 0) {
                in_quotes = !in_quotes;  // 0と1を反転する
            }
        }

        // 引用符の外側にいる場合だけ演算子を確認する
        if (!in_quotes &&
            (copy[i] == L'|' ||
                copy[i] == L'&' ||
                copy[i] == L'<' ||
                copy[i] == L'>')) {

            free(copy);  // 確保したメモリを解放する

            *out_command = (Command){ 0 };
            // Command構造体のメンバーを初期状態に戻す

            return PARSE_ERROR;  // 演算子があれば解析エラー
        }
    }

    // 引用符が閉じられているか確認する
    if (in_quotes) {

        free(copy);  // 確保したメモリを解放する

        *out_command = (Command){ 0 };
        // Command構造体を初期化する

        return PARSE_ERROR;  // 引用符が閉じていなければエラー
    }


    
    // Windows APIで引数を分割

    // 引数の個数を保存する変数
    int argc = 0;

    // Windows APIを使ってコマンドを引数ごとに分割する
    wchar_t** argv = CommandLineToArgvW(line, &argc);
    // line：解析する文字列
    // &argc：分割された引数の個数を保存する場所
    // argv：分割された引数の配列

    // 引数の分割に失敗したか確認する
    if (argv == NULL) {

        free(copy);  // 元の文字列コピーを解放する

        *out_command = (Command){ 0 };
        // Command構造体を初期化する

        return PARSE_ERROR;  // 解析エラーを返す
    }

    // 引数の数が最大数を超えていないか確認する
    if (argc > MAX_ARGS) {

        LocalFree(argv);  // Windows APIで確保したメモリを解放する
        free(copy);       // mallocで確保したメモリを解放する

        *out_command = (Command){ 0 };
        // Command構造体を初期化する

        return PARSE_TOO_MANY_ARGS;  // 引数が多すぎると返す
    }

    // 引数が0個、または最初の引数が空文字でないか確認する
    if (argc == 0 || argv[0][0] == L'\0') {

        LocalFree(argv);  // 引数配列のメモリを解放する
        free(copy);       // 元の文字列コピーを解放する

        *out_command = (Command){ 0 };
        // Command構造体を初期化する

        return PARSE_ERROR;  // 解析エラーを返す
    }

    // 解析した引数の個数を構造体に保存する
    out_command->argc = argc;

    // 分割した引数の配列を構造体に保存する
    out_command->argv = argv;

    // 解析が正常に終了したことを返す
    return PARSE_OK;
}

// Commandのメモリ解放

// Command構造体が使っているメモリを解放する関数
void command_free(Command* command)
{
    // ポインタがNULLなら処理を終了する
    if (command == NULL) {
        return;
    }

    // argvがNULLではないか確認する
    if (command->argv != NULL) {

        LocalFree(command->argv);
        // CommandLineToArgvWで確保したメモリを解放する
    }

    // raw_lineがNULLではないか確認する
    if (command->raw_line != NULL) {

        free(command->raw_line);
        // mallocで確保したメモリを解放する
    }

    // 構造体のメンバーを初期状態に戻す
    *command = (Command){ 0 };
}

// D：echoコマンド

// echoコマンドを実行する関数
int builtin_echo(int argc, const wchar_t* const argv[])
{
    // 2番目の引数から最後の引数まで順番に処理する
    // argv[0]はecho自身なので出力しない
    for (int i = 1; i < argc; i++) {

        // 2番目以降の引数の前にスペースを出力する
        if (i > 1 && fputwc(L' ', stdout) == WEOF) {

            return 1;  // スペースの出力に失敗したら1を返す
        }

        // 現在の引数を画面に出力する
        if (fputws(argv[i], stdout) == EOF) {

            return 1;  // 文字列の出力に失敗したら1を返す
        }
    }

    // 最後に改行を出力する
    // 成功したら0、失敗したら1を返す
    return fputwc(L'\n', stdout) == WEOF ? 1 : 0;
}

// D：pwdコマンド

// 現在のディレクトリを表示する関数
int builtin_pwd(int argc)
{
    // pwdに余分な引数が渡されていないか確認する
    if (argc != 1) {

        wprintf(L"引数エラーです。\n");
        // 引数が間違っていることを表示する

        return 1;  // エラーを返す
    }

    // 現在のディレクトリのパスを保存する配列
    wchar_t path[MAX_PATH];

    // Windows APIで現在のディレクトリを取得する
    DWORD result = GetCurrentDirectoryW(
        MAX_PATH,  // pathに保存できる最大文字数
        path       // 取得したパスを保存する配列
    );

    // 取得に失敗したか、配列に入りきらなかったか確認する
    if (result == 0 || result >= MAX_PATH) {

        wprintf(L"現在のディレクトリを取得できません。\n");

        return 1;  // エラーを返す
    }

    // 取得した現在のディレクトリを表示する
    wprintf(L"%ls\n", path);

    return 0;  // 正常終了を返す
}

// E：exitコマンド

// シェルを終了するための要求を出す関数
DispatchStatus builtin_exit(int argc)
{
    // exitに余分な引数が渡されていないか確認する
    if (argc != 1) {

        wprintf(L"exitの引数エラーです。\n");

        return DISPATCH_ERROR;  // 引数エラーを返す
    }

    // シェルを終了することを表示する
    wprintf(L"シェルを終了します。\n");

    // シェルを終了するという結果を返す
    return DISPATCH_EXIT;
}

// D/E：コマンドの振り分け

// 入力されたコマンドに応じて実行する関数を選ぶ
DispatchStatus dispatch_command(Command* command)
{
    // argv[0]からコマンド名を取得する
    const wchar_t* cmd = command->argv[0];

    // echoコマンド

    // コマンド名がechoか確認する
    if (wcscmp(cmd, L"echo") == 0) {

        // echo関数を呼び出して引数を渡す
        if (builtin_echo(
            command->argc,  // 引数の個数
            (const wchar_t* const*)command->argv) != 0) {
            // 引数の配列を渡し、実行結果が0以外なら失敗

            wprintf(L"echoの出力に失敗しました。\n");

            return DISPATCH_ERROR;  // エラーを返す
        }

        return DISPATCH_CONTINUE;  // 続行する
    }

    // pwdコマンド

    // コマンド名がpwdまたはPWDか確認する
    if (wcscmp(cmd, L"pwd") == 0 ||
        wcscmp(cmd, L"PWD") == 0) {

        // pwd関数を呼び出して引数の個数を渡す
        if (builtin_pwd(command->argc) != 0) {

            return DISPATCH_ERROR;  // 失敗したらエラーを返す
        }

        return DISPATCH_CONTINUE;  // 続行する
    }

    // exitコマンド

    // コマンド名がexitか確認する
    if (wcscmp(cmd, L"exit") == 0) {

        // exit関数を呼び出して引数の個数を渡す
        return builtin_exit(command->argc);
    }
    // 未知のコマンド

    // echo、pwd、exitのどれでもない場合
    wprintf(L"無効なコマンドです。\n");

    return DISPATCH_CONTINUE;  // シェルの処理を続ける
}


// A：シェル全体の管理

// 入力、解析、コマンド実行を順番に管理する関数
void shell_run(void)
{
    // 入力された文字列を保存する配列
    wchar_t input[MAX_LINE_LENGTH + 2];

    // シェルを繰り返し実行する
    while (1) {

        // Command構造体を初期状態で作成する
        Command command = { 0 };

        // コマンド入力用の表示を出す
        wprintf(L"chell> ");

        // 表示をすぐに画面へ反映させる
        fflush(stdout);

        
        // B：入力
        

        // read_inputを呼び出して入力を受け取る
        InputStatus input_result = read_input(input);

        // EOF（入力の終了）か確認する
        if (input_result == INPUT_EOF) {

            wprintf(L"\n入力が終了しました。\n");

            break;  // whileループを終了する
        }

        // 入力エラーか確認する
        if (input_result == INPUT_ERROR) {

            wprintf(L"入力エラーです。\n");

            break;  // whileループを終了する
        }

        // 空入力か確認する
        if (input_result == INPUT_EMPTY) {

            continue;  // 今回の処理を終えて次の入力へ進む
        }

        // 入力文字数が上限を超えているか確認する
        if (input_result == INPUT_TOO_LONG) {

            wprintf(L"入力上限を超えています。\n");

            continue;  // 次の入力へ進む
        }
        // C：解析

        // 入力された文字列を解析する
        ParseStatus parse_result =
            parse_command(input, &command);
        // input：解析する文字列
        // &command：解析結果を保存する構造体のアドレス

    // 解析結果が空入力か確認する
        if (parse_result == PARSE_EMPTY) {

            continue;  // 次の入力へ進む
        }

        // 解析結果が文字数超過か確認する
        if (parse_result == PARSE_TOO_LONG) {

            wprintf(L"入力が長すぎます。\n");

            continue;  // 次の入力へ進む
        }

        // 引数が多すぎるか確認する
        if (parse_result == PARSE_TOO_MANY_ARGS) {

            wprintf(L"引数が多すぎます。\n");

            continue;  // 次の入力へ進む
        }

        // 正常終了以外の解析結果か確認する
        if (parse_result != PARSE_OK) {

            wprintf(L"コマンドの解析に失敗しました。\n");

            continue;  // 次の入力へ進む
        }

      
        // D/E：組み込みコマンドの実行

        // 解析したコマンドを振り分けて実行する
        DispatchStatus result =
            dispatch_command(&command);
        // &command：解析したCommand構造体のアドレス

    // 解析成功後は必ずメモリを解放する
        command_free(&command);

        // exitコマンドによる終了要求か確認する
        if (result == DISPATCH_EXIT) {

            break;  // whileループを終了する
        }
    }
}

// main：プログラム開始

// プログラムが最初に実行する関数
int main(void)
{
    // 日本語などのワイド文字を扱うためのロケール設定
    _wsetlocale(LC_ALL, L"");

    // シェル全体の処理を開始する
    shell_run();

    return 0;  // プログラムを正常終了する
}
//説明：1、B/C/D/Eと、呼び出す関数の宣言、渡す値、成功・空入力・終了・失敗の戻り値を合わせる。
//2, 「正常入力・空行・EOF・入力上限超過・解析エラー」の5ケースで、次に呼ぶ処理と片付け場所を表にする。
//4,main → shell_run → Bの入力 → Cの解析 → D/Eの組み込み、の順につなぐ。
//（補足説明）1、がメインで2,4は一部だけ該当している。
