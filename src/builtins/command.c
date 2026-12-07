#include <stdio.h>
#include <wchar.h>

#include "pwd.h"
#include "cd.h"

// チェックしたコマンドを受け取る

int Command(int argc, const wchar_t* argv[])
{
    if (argc < 1 || argv == NULL) {
        return 1;
    }

    // pwd
    if (wcscmp(argv[0], L"pwd") == 0 ||
        wcscmp(argv[0], L"PWD") == 0) {

        if (argc != 1) {
            wprintf(L"引数エラーです。\n");
            return 1;
        }

        return pwd();
    }

    // cd
    else if (wcscmp(argv[0], L"cd") == 0 ||
        wcscmp(argv[0], L"CD") == 0) {

        return cd(argc, argv);
    }

    // 無効なコマンド
    else {
        wprintf(L"無効なコマンドです。\n");
        return 1;
    }
}