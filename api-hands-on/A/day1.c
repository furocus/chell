/*
 * A / Day 1：固定文を借用して返す
 * 担当：制御・外部実行
 * 実行・ビルド・環境構築は不要。コードを補い、answer.mdのDay 1で照合する。
 *
 * 【読む30分】見本10分、下記公式docsの指定節10分、answer.mdの概念説明10分。
 * Pointer Declarations：https://learn.microsoft.com/en-us/cpp/c-language/pointer-declarations?view=msvc-170
 * 読む箇所：宣言と間接参照
 *
 * 【実践90分】TODO補完40分、下の場面を手で追う25分、解答照合15分、説明10分。
 * 実行結果の成否と、表示に使う固定文を分けて返す。固定文は借用する。
 * 編集は下の1関数だけ。main、テスト、ヘッダー、作業記録ファイルは作らない。
 *
 * 問い：out_note = entries[i].noteではなく、*out_noteへ代入するのはなぜか。
 * ヒント：「どの変数の中身を変えるか」を見る。out_noteは関数内の引数変数、*out_noteは呼び出し元の変数。
 * 2時間になったら未解決点を最後のメモへ1つ記して終了。追加課題はない。
 */
#include <stddef.h>
#include <string.h>

typedef struct { const char *key; const char *note; } NoteEntry;//全体の意味＝2つの文字列をまとめて管理するための構造体を定義し、NoteEntryという名前を付けるコード
//typedef=型に別名をつける
//struct=複数の変数を1つにまとめるための仕組み
//const char *key;=変更できない文字列ポインタ
//const char *note;=上と同じ内容

/* 見本：int変数の中身を変更する。&numberを渡すのでint *で足りる。 */
static void example_set_number(int *out_number)//すべての意味＝ポインタを使って、呼び出し元の変数に「7」を代入する関数
{
    if (out_number != NULL) *out_number = 7;
}
//static void example_set_number=この関数を定義したCファイルの中だけで使用できるようにします。
//int *out_number=変数アドレスを受け取るポインタ
//if (out_number != NULL)=ポインタがNULLではない場合だけ処理
//*out_number = 7;=ポインタが指している先の変数を表す

/* 補完する1関数 */
int find_process_note(const NoteEntry *entries, size_t count,//構造体の配列から指定された key を探し、一致した場合に対応する説明文 note を取得する関数
                   const char *key, const char **out_note)
                   //find_process_note(...)=処理に関する説明文を探す関数という名前です。
                   //const NoteEntry *entries=検索対象となる構造体の配列を受け取ります。
                   //size_t count=配列に何個のデータが入っているかを受け取ります。
{
    if (out_note == NULL) return 0;//out_noteがNULLなら、関数を終了
    /* TODO 1: 呼び出し元の出力ポインタをNULLに初期化する。 */
    if (key == NULL || (entries == NULL && count != 0)) return 0;//検索に必要なデータが正常か確認
    for (size_t i = 0; i < count; ++i) {//配列を順番に検索
        if (strcmp(entries[i].key, key) == 0) {//配列のkeyと検索したいkeyが一致するか調べる
            /* TODO 2: この行のnoteを、コピーせず借用で返す。 */
            return 1;
        }
    }
    return 0;
}
//全体の意味＝構造体の配列から指定されたkey（検索文字列）を探し、一致した場合に対応するnote（説明文）を呼び出し元に返す処理です。


/* 実行の代わりに、変数の変化を紙やエディター上で追う場面。 */
//引数なしで呼び出せる、戻り値のない関数
static void walkthrough(void)//コード全体の意味＝関数を実際に呼び出して、変数の値がどのように変化するかを確認するための練習用プログラム
{
    const NoteEntry entries[] = {//constは、この配列の構造体の値を変更できないようにする指定
        {"run", "launch external program"},
        {"cancel", "another fixed note"}
    };
    const char *selected = "before";//文字列を指すポインタ変数を作る
    int number = 0;//整数型の変数numberを作成し、初期値を0にしています。
    example_set_number(&number);//&numberは、変数numberのアドレスを意味
    int found = find_process_note(entries, 2, "run", &selected);//検索関数を呼び出して、結果をfoundに保存
    /* 予想：number、found、selectedの値を答える。 */
    /* 次にkeyを"missing"へ変えた場合を、実行せず手で追う。 */
    (void)number; (void)found; (void)selected;//、変数を使用していないことによるコンパイラの警告を抑えるための記述
}

/* メモ：誰の何を変更したか／借用か所有か／未解決点（この欄だけでよい）。 */
//問いの答え*out_noteに代入するのは、呼び出し元にある変数selectedの中身を変更するためです。