/*
 * A / Day 2：所有コピーを呼び出し元へ渡す
 * 担当：制御・外部実行
 * 実行・ビルド・環境構築は不要。コードを補い、answer.mdのDay 2で照合する。
 *
 * 【読む30分】見本10分、下記公式docsの指定節10分、answer.mdの概念説明10分。
 * malloc：https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/malloc?view=msvc-170
 * 読む箇所：Parameters、Return value
 * memcpy：https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/memcpy-wmemcpy?view=msvc-170
 * 読む箇所：Remarksのバイト数と非重複領域
 *
 * 【実践90分】TODO補完40分、下の場面を手で追う25分、解答照合15分、説明10分。
 * CreateProcessWへ渡す書き換え可能なコマンドラインの下準備として、元入力を残すコピーを作る。
 * 編集は下の1関数だけ。main、テスト、ヘッダー、作業記録ファイルは作らない。
 *
 * 問い：char *out_ownedへmallocの結果を代入するだけでは、呼び出し元のsavedが変わらないのはなぜか。
 * ヒント：見本のintの確保を、文字列の長さ＋終端の確保に読み替える。自動変数の配列へのポインタは返さない。
 * 2時間になったら未解決点を最後のメモへ1つ記して終了。追加課題はない。
 */
#include <stdlib.h>
#include <string.h>

/* 見本：確保したintの場所を、呼び出し元のポインタへ返す。 */
static int example_create_number(int **out_number)//ポインタを使って、呼び出し元のポインタ変数に新しく制作した整数のアドレスを渡す関数
{
    if (out_number == NULL) return 0;//out_numberがNULLかどうかを確認し、NULLなら関数を終了する処理
    *out_number = NULL;//呼び出し元のポインタ変数の中身をNULLに初期化する処理
    int *created = malloc(sizeof *created);//mallocを使って整数1個分のメモリを確保
    if (created == NULL) return 0;//メモリの確保に失敗した場合、malloc は NULL を返します。その場合は 0 を返して終了します。


    *created = 7;//確保してメモリの場所に整数７を保存
    *out_number = created;//確保したメモリのアドレスを、呼び出し元のポインタ変数へ渡します。
    return 1;
}

/* 補完する1関数 */
int copy_launch_line(const char *source, char **out_owned)//元の文字列を新しいメモリ領域にコピーして、そのアドレスを呼び出し元へ渡す関数
{
    if (out_owned == NULL) return 0;//呼び出し元のポインタ変数のアドレスが正しく渡されているか確認
    /* TODO 1: 出力先をNULLへ初期化する。 */
    if (source == NULL) return 0;//コピー元が NULL なら、文字列をコピーできないため終了
    size_t bytes = strlen(source) + 1;//メモリ確保に必要なサイズを計算
    /* TODO 2: bytes分を確保してchar *copyへ受け取る宣言を補う。 */
    /* TODO 3: 確保失敗なら0を返す。本文と終端をコピーし、所有権を渡す。 */
    return 1;
}

/* 実行の代わりに、変数の変化を紙やエディター上で追う場面。 */
static void walkthrough(void)
{
    char source[] = "tool.exe --label sample";//文字列を保存する配列を作成
    char *saved = NULL;//コピーした文字列のアドレスを受け取るポインタ
    int ok = copy_launch_line(source, &saved);//sourceとsavedは同じ文字列の内容を持っていますが、メモリの場所は異なる
    source[0] = '#';
    /* 予想：成功時、savedの先頭まで'#'になるか。誰がいつfreeするか。 */
    if (ok) free(saved);//okが1の場合、コピーが成功
    int *number = NULL;//整数を保存するメモリのアドレスを受け取るポインタ
    if (example_create_number(&number)) free(number);//関数が成功すると、numberには整数7が保存されたメモリのアドレスが入ります。
    /* 空文字列と、mallocがNULLを返す場合も紙で追う。 */
}

/* メモ：誰の何を変更したか／借用か所有か／未解決点（この欄だけでよい）。 */
