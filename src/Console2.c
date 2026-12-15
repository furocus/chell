#include <stdio.h>
#include <wchar.h>
#include <windows.h>
/* 標準出力へ文字列を表示する関数 */
int console_write(const wchar_t *message)
{
    HANDLE output_handle; /* 標準出力のハンドル */
    DWORD chars_written;  /* 実際に書き込まれた文字数 */
    size_t length;        /* 文字列全体の長さ */
    size_t count = 0;     /* 書き込んだ文字数 */

    /* 文字列がNULLの場合は失敗 */
    if (message == NULL) {
        return 0;
    }

    /* 標準出力のハンドルを取得 */
    output_handle = GetStdHandle(STD_OUTPUT_HANDLE);

    /* ハンドルが正常に取得できたか確認 */
    if (output_handle == NULL || output_handle == INVALID_HANDLE_VALUE) {
        return 0;
    }

    /* 文字列の長さを取得 */
    length = wcslen(message);

    /* 文字列をすべて書き込むまで繰り返す */
    while (count < length) {
        DWORD write_length;

        /* DWORDで扱える最大文字数を超えないようにする */
        if (length - count > MAXDWORD) {
            write_length = MAXDWORD;
        } else {
            write_length = (DWORD)(length - count);
        }

        /* ワイド文字列を標準出力へ書き込む */
        if (!WriteConsoleW(
                output_handle,
                message + count,
                write_length,
                &chars_written,
                NULL)) {
            return 0;
        }

        /* 書き込みが進まなかった場合は失敗 */
        if (chars_written == 0) {
            return 0;
        }

        /* 書き込んだ文字数だけ位置を進める */
        count += chars_written;
    }

    return 1;
}
/* 標準エラーへ文字列を表示する関数 */
int console_write_error(const wchar_t *message)
{
    HANDLE error_handle; /* 標準エラーのハンドル */
    DWORD chars_written; /* 実際に書き込まれた文字数 */
    size_t length;       /* 文字列全体の長さ */
    size_t count = 0;    /* 書き込んだ文字数 */

    /* 文字列がNULLの場合は失敗 */
    if (message == NULL) {
        return 0;
    }

    /* 標準エラーのハンドルを取得 */
    error_handle = GetStdHandle(STD_ERROR_HANDLE);

    /* ハンドルが正常に取得できたか確認 */
    if (error_handle == NULL || error_handle == INVALID_HANDLE_VALUE) {
        return 0;
    }

    /* 文字列の長さを取得 */
    length = wcslen(message);

    /* 文字列をすべて書き込むまで繰り返す */
    while (count < length) {
        DWORD write_length;

        /* DWORDで扱える最大文字数を超えないようにする */
        if (length - count > MAXDWORD) {
            write_length = MAXDWORD;
        } else {
            write_length = (DWORD)(length - count);
        }

        /* ワイド文字列を標準エラーへ書き込む */
        if (!WriteConsoleW(
                error_handle,
                message + count,
                write_length,
                &chars_written,
                NULL)) {
            return 0;
        }

        /* 書き込みが進まなかった場合は失敗 */
        if (chars_written == 0) {
            return 0;
        }

        /* 書き込んだ文字数だけ位置を進める */
        count += chars_written;
    }

    return 1;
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
    } else {
        console_write(L"標準出力：失敗\n");
    }

    /* 標準エラーのテスト */
    console_write(L"\n===== 標準エラーテスト =====\n");

    /* エラーメッセージを標準エラーに表示する */
    result = console_write_error(L"これはエラーメッセージです。\n");

    /* 戻り値が1なら成功 */
    if (result == 1) {
        console_write(L"標準エラー：成功\n");
    } else {
        console_write(L"標準エラー：失敗\n");
    }

    /* NULLを渡した場合のテスト */
    console_write(L"\n===== NULLテスト =====\n");

    /* 標準出力関数にNULLを渡す */
    result = console_write(NULL);

    /* NULLの場合に0が返れば成功 */
    if (result == 0) {
        console_write(L"NULLチェック：成功\n");
    } else {
        console_write(L"NULLチェック：失敗\n");
    }

    /* 標準エラー関数にNULLを渡す */
    result = console_write_error(NULL);

    /* NULLの場合に0が返れば成功 */
    if (result == 0) {
        console_write(L"エラー関数のNULLチェック：成功\n");
    } else {
        console_write(L"エラー関数のNULLチェック：失敗\n");
    }

    return 0; /* プログラムを正常終了する */
}
