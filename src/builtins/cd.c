#include <stdio.h>
#include <windows.h>
#include <wchar.h>
#include "cd.h"

int cd(int argc, const wchar_t* argv[])
{
    wchar_t currentpath[MAX_PATH] = { 0 };
    wchar_t path[MAX_PATH] = { 0 };
    int i;

   
    if (argc == 1) {   //引数なし
        if (GetCurrentDirectoryW(MAX_PATH, currentpath) != 0) {
            wprintf(L"%ls\n", currentpath);
            return 0;
        }
        else {
            wprintf(L"現在の位置を取得できませんでした。\n");
            return 1;
        }
    }

    if (argc == 2 && argv[1][0] == L'\0') {  //空文字列判定
        wprintf(L"ディレクトリが指定されていません。\n");
        return 1;
    }

    for (i = 1; i < argc; i++) {   //引数を結合

       
        if (wcscat_s(path, MAX_PATH, argv[i]) != 0) { //パスチェックしつつ結合
            wprintf(L"パスが長すぎます。\n");
            return 1;
        }

        
        if (i < argc - 1) {  //最後の引数以外は空白を追加
            if (wcscat_s(path, MAX_PATH, L" ") != 0) {
                wprintf(L"パスが長すぎます。\n");
                return 1;
            }
        }
    }

    if (SetCurrentDirectoryW(path)) {  //cd実行
        wprintf(L"ディレクトリを変更しました。\n");
        return 0;
    }
    else {
        wprintf(L"指定されたディレクトリが見つかりません。\n");
        return 1;
    }
}