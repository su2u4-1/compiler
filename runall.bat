call .\build.bat riscv64
if errorlevel 1 exit /b 1
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/file.c -o ./test/file.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/lexer.c -o ./test/lexer.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/lib.c -o ./test/lib.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/main.c -o ./test/main.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/output.c -o ./test/output.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/parser.c -o ./test/parser.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/preprocessor/pp_lexer_eval.c -o ./test/pp_lexer_eval.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/preprocessor/preprocessor.c -o ./test/preprocessor.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/semantic/semantic_helper.c -o ./test/semantic_helper.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/semantic/semantic_stmt_expr.c -o ./test/semantic_stmt_expr.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/semantic/semantic.c -o ./test/semantic.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/codegen/riscv64.c -o ./test/riscv64.out
.\build\program.exe -p -t -a -i -ac -Iinclude -Itemp_header_for_test ./src/target.c -o ./test/target.out
