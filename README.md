# simple c compiler
一個簡單的c compiler，寫著玩的，別太認真

- c standard: c17
- compiler: gcc 13.2.0
- 平台: windows 11
    - linux 目前有稍微測試過了，應該是沒問題

> README更新時間: 2026/12/22 16:00

- 編譯腳本在`./build.bat`，直接執行後應該會建立一個`./build`資料夾，裡面有個`./build/program.exe`
- 執行的話跑`./run.bat <other args>`，會自動把參數傳進去執行
- ~~目前的執行參數是`<executable> <source file> [<output file>]`~~
    - ~~如果沒填output file的話會怎樣我忘了~~
    - ~~目前不支援多檔案編譯與其他的任何編譯參數~~
- 目前的執行參數是`<executable> <source files> [-o <output file>] [-I <include path>] [output option...]`
    - 可以給多個 source file，每個都會各自跑完 preprocess → tokenize → parse，其中一個失敗也會繼續跑其他的，最後回傳 1
    - `-o` 指定最終輸出，沒填就是`a.out`(codegen 還沒寫，所以目前不會真的產生)
    - output option 可以混著用，會把中間結果輸出成`<output file>`換副檔名:
        - `-p` : 輸出 pp-tokens -> `.pp`
        - `-pc`: 把 pp-tokens 還原成 code -> `.pp.c`
        - `-t` : 輸出 tokens -> `.tok`
        - `-tc`: 把 tokens 還原成 code -> `.tok.c`
        - `-a` : 輸出 AST -> `.ast`
        - `-ac`: 把 AST 還原成 code -> `.ast.c`
    - 有多個 source file 時，中間結果的檔名會換成 source file 的檔名，避免互相覆蓋(例: `-o build/a.out x.c y.c -a` -> `build/x.ast`, `build/y.ast`)
    - 不管有沒有給 output option 都會編譯到底；preprocess 或 parse 有錯就停在該檔案
    - 現在有 -I 了，順便新增了個 temp_header_for_test，為了測試

- ~~目前寫完 preprocessor，通過了claude寫的測試(`./test/test_pp/*`, in test_pp run: `./compare.ps1`)~~
- ~~完善了一遍 test_pp 的測試，並且在 windows 與 linux 上都通過了(linux 上的測試是 claude 跑的，因為我懶得開 wsl)~~
- ~~現在`./test`內的t1, t2, t3是舊的測試，沒用了，先留著~~
- 我把測試刪了，之後有要測再重寫一個

- ~~目前不支援`#line`和`#pragma`、`_Pragma(...)`、`\uxxx`，其他不支援的我也忘了，應該還有一些~~
- ~~`__STDC__`、`__STDC_VERSION__`、`__STDC_HOSTED__`暫不支援，因為並沒有完整實作~~
- ~~Trigraph 和 Digraph 都不支援~~
- 移到下面的 TODO grammar 了

- parser 應該是寫完了~~，但還沒 review 也還沒測試，先 push 上來，等 claude 重置後叫他 review~~
- 目前 parser 應該是正確了，開始寫 output 了

- 目前增加了 runall.bat，會拿所有參數去跑 ./src 的所有檔案，跑之前記得 ./build.bat 過一遍
- runall 的結果在 ./test， ./temp_header_for_test 是為了讓檔案過 parser 而寫的，暫時沒法過語意檢查

- semantic 檢查正在寫，中間跑去寫 target.h 來定義一些會用到的
- target.h 寫完後跑去寫 target_value，負責做一些只依賴 target.h 而不依賴 host 的運算，幾乎都是 Claude 寫的
- 把 target_value 搬到 target.h/target.c，且把 char、string、escape sequence 的處理也搬過來，這次主要是我寫，Claude 只負責 debug

- 現在寫完 semantic 了，且把它拆成三個檔案，但還有大量還沒寫完的 TODO，這些 TODO 基本上都是一些比較少見的寫法或錯誤的偵測，可以之後再實現


## TODO grammar
### 這個列表是一些之後也許能支援但現在不支援的語法
- K&R function definition
- string prefix: L, u8, u, U
- char prefix: L, u, U
- UCN (Universal Character Name)
- digraph and trigraph
- `_Alignas` on struct members
- compiler extension:
    - `__attribute__`
    - `__asm__`/`asm`
    - `__builtin_va_list`
    - `__builtin_va_arg(expr, type_name)`
    - `__builtin_offsetof(type_name, member)`
    - `__extension__`
    - `__inline`
    - `__inline__`
    - `__restrict`
    - `__restrict__`
    - `__const`
    - `__volatile__`
    - `__signed__`
    - `__alignof__`
    - `typeof`/`__typeof__`
    - `__int128`
    - `_Float128`/`__float128`
    - `__auto_type`
    - statement expression `({ <statements> })`
    - omitted middle operand `a ?: b`
    - case range `case 1 ... 5:` and range designator `[0 ... 9] = x`
    - static assert without message `_Static_assert(expr)`
    - label before declaration `L: int x;`
    - `#warning`
    - `#include_next`
    - `#ident`
    - `#pragma once`
    - `__has_include(header_name)`
    - `__has_include_next`
    - `__has_attribute`
    - `__has_builtin`
    - GNU named variadic `#define F(args...)` and `, ## __VA_ARGS__` comma swallowing
    - comma operator in `#if`
    - `_Alignof expr`

好像還需要支援這些 header:
- float.h
- limits.h
- stdarg.h
- stddef.h
- stdint.h
- stdbool.h
- iso646.h
- stdalign.h
- stdnoreturn.h
但目前暫時不支援，還沒寫，先用 temp_header_for_test 頂一下
