
#include <stdio.h>
#include <wchar.h>   /* ワイド文字列を扱う関数 */
#include <windows.h> /* Windows APIを使用する */

/* 標準出力へ文字列を表示する関数 */
int console_write(const wchar_t* message)
{
    HANDLE output_handle; /* 標準出力を扱うためのハンドル */
    DWORD chars_written;  /* 実際に書き込まれた文字数 */
    size_t length;        /* 表示する文字列の長さ */
    size_t count = 0;     /* 何文字目まで書き込んだかを数える */

    /* 受け取った文字列がNULLか確認する */
    if (message == NULL) {
        return 0; /* NULLの場合は失敗として終了する */
    }

    /* 標準出力（画面に表示する場所）のハンドルを取得する */
    output_handle = GetStdHandle(STD_OUTPUT_HANDLE);

    /* ハンドルが取得できなかった場合は失敗として終了する */
    if (output_handle == NULL ||
        output_handle == INVALID_HANDLE_VALUE) {
        return 0;
    }

    /* wcslenで文字列の長さを取得する */
    length = wcslen(message);

    /* 文字列をすべて書き込むまで繰り返す */
    while (count < length) {
        DWORD write_length; /* 今回書き込む文字数 */

        /* 今回の残りの文字数がDWORDの最大値を超えるか確認する */
        if (length - count > MAXDWORD) {
            write_length = MAXDWORD;
        }
        else {
            /* DWORD型に変換して今回の書き込み文字数を決める */
            write_length = (DWORD)(length - count);
        }

        /* WriteConsoleWでワイド文字列をコンソールに表示する */
        if (!WriteConsoleW(
            output_handle,       /* 出力先のハンドル */
            message + count,     /* まだ書き込んでいない文字列の位置 */
            write_length,        /* 今回書き込む文字数 */
            &chars_written,      /* 実際に書き込めた文字数を受け取る */
            NULL)) {             /* 追加情報は使用しない */
            return 0; /* 書き込みに失敗した場合は終了する */
        }

        /* 1文字も書き込めなかった場合は失敗として終了する */
        if (chars_written == 0) {
            return 0;
        }

        /* 書き込めた文字数だけ位置を進める */
        count += chars_written;
    }

    return 1; /* 最後まで書き込めたので成功を返す */
}

/* 標準エラーへ文字列を表示する関数 */
int console_write_error(const wchar_t* message)
{
    HANDLE error_handle; /* 標準エラーを扱うためのハンドル */
    DWORD chars_written; /* 実際に書き込まれた文字数 */
    size_t length;       /* 表示する文字列の長さ */
    size_t count = 0;    /* 何文字目まで書き込んだかを数える */

    /* 受け取った文字列がNULLか確認する */
    if (message == NULL) {
        return 0; /* NULLの場合は失敗として終了する */
    }

    /* 標準エラー（エラーメッセージの出力先）のハンドルを取得する */
    error_handle = GetStdHandle(STD_ERROR_HANDLE);

    /* ハンドルが取得できなかった場合は失敗として終了する */
    if (error_handle == NULL ||
        error_handle == INVALID_HANDLE_VALUE) {
        return 0;
    }

    /* wcslenで文字列の長さを取得する */
    length = wcslen(message);

    /* 文字列をすべて書き込むまで繰り返す */
    while (count < length) {
        DWORD write_length; /* 今回書き込む文字数 */

        /* 今回の残りの文字数がDWORDの最大値を超えるか確認する */
        if (length - count > MAXDWORD) {
            write_length = MAXDWORD;
        }
        else {
            /* DWORD型に変換して今回の書き込み文字数を決める */
            write_length = (DWORD)(length - count);
        }

        /* WriteConsoleWでワイド文字列をコンソールに表示する */
        if (!WriteConsoleW(
            error_handle,       /* 出力先のハンドル */
            message + count,    /* まだ書き込んでいない文字列の位置 */
            write_length,       /* 今回書き込む文字数 */
            &chars_written,     /* 実際に書き込めた文字数を受け取る */
            NULL)) {            /* 追加情報は使用しない */
            return 0; /* 書き込みに失敗した場合は終了する */
        }

        /* 1文字も書き込めなかった場合は失敗として終了する */
        if (chars_written == 0) {
            return 0;
        }

        /* 書き込めた文字数だけ位置を進める */
        count += chars_written;
    }

    return 1; /* 最後まで書き込めたので成功を返す */
}

/* 動作確認用のmain関数 */
int main(void)
{
    int result; /* 関数から返された成功・失敗の結果を保存する */

    /* 標準出力のテスト */
    console_write(L"===== 標準出力テスト =====\n");

    /* 日本語の文字列を標準出力に表示する */
    result = console_write(L"こんにちは！\n");

    /* 戻り値が1なら成功 */
    if (result == 1) {
        console_write(L"標準出力：成功\n");
    }
    else {
        console_write(L"標準出力：失敗\n");
    }

    /* 標準エラーのテスト */
    console_write(L"\n===== 標準エラーテスト =====\n");

    /* エラーメッセージを標準エラーに表示する */
    result = console_write_error(L"これはエラーメッセージです。\n");

    /* 戻り値が1なら成功 */
    if (result == 1) {
        console_write(L"標準エラー：成功\n");
    }
    else {
        console_write(L"標準エラー：失敗\n");
    }

    /* NULLを渡した場合のテスト */
    console_write(L"\n===== NULLテスト =====\n");

    /* 標準出力関数にNULLを渡す */
    result = console_write(NULL);

    /* NULLの場合に0が返れば成功 */
    if (result == 0) {
        console_write(L"NULLチェック：成功\n");
    }
    else {
        console_write(L"NULLチェック：失敗\n");
    }

    /* 標準エラー関数にNULLを渡す */
    result = console_write_error(NULL);

    /* NULLの場合に0が返れば成功 */
    if (result == 0) {
        console_write(L"エラー関数のNULLチェック：成功\n");
    }
    else {
        console_write(L"エラー関数のNULLチェック：失敗\n");
    }

    return 0; /* プログラムを正常終了する */
}
