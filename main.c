#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <editline/readline.h>

#include "mpc.h"
#include "types.h"
#include "alisp.h"

i32 main(i32 argc, char** argv) {
    if (argc > 1 && !strcmp(argv[1], "--help")) {
        puts("Usage: alisp [source-file]");
        return 0;
    }

    mpc_parser_t *Number   = mpc_new("number");
    mpc_parser_t *Symbol   = mpc_new("symbol");
    mpc_parser_t *Qexpr    = mpc_new("qexpr");
    mpc_parser_t *Expr     = mpc_new("expr");
    mpc_parser_t *Sexpr    = mpc_new("sexpr");
    mpc_parser_t *Alisp    = mpc_new("alisp");

    mpca_lang(MPCA_LANG_DEFAULT,
            " number : /-?[0-9]+/ ;                                             "
            " symbol : /[a-zA-Z0-9_+\\-*\\/\\\\=<>!&]+/ ;                       "
            " sexpr  : '(' <expr>* ')' ;                                        "
            " qexpr  : '{' <expr>* '}' ;                                        "
            " expr   : <number> | <symbol> | <sexpr> | <qexpr>;                 "
            " alisp  : /^/ <expr>* /$/ ;                                        ",
            Number, Symbol, Sexpr, Qexpr, Expr, Alisp);

    lenv *env = lenv_new();
    lenv_add_builtins(env);

    if (argc > 1) {
        mpc_result_t r;
        const i32 ok = mpc_parse_contents(argv[1], Alisp, &r);
        if (ok) {
            const mpc_ast_t *root = r.output;
            for (i32 i = 0; i < root->children_num; i++) {
                if (!strstr(root->children[i]->tag, "expr")) continue;
                lval *x = lval_eval(env, lval_read(root->children[i]));
                lval_println(x);
                lval_del(x);
            }
            mpc_ast_delete(r.output);
        } else {
            mpc_err_print(r.error);
            mpc_err_delete(r.error);
        }
        mpc_cleanup(6, Number, Symbol, Qexpr, Sexpr, Expr, Alisp);
        return ok ? 0 : 1;
    }

    puts("Alisp Version 0.0.1");
    while (1) {
        char *input = readline("alisp> ");
        add_history(input);

        if (strcmp(input, ".exit") == 0) {
            goto REPL_EXIT;
        } else if (strcmp(input, ".help") == 0) {
            printf(" .exit - quit REPL\n");
            printf(" .help - show REPL commands\n");
        } else {
            mpc_result_t r;
            if (mpc_parse("<stdin>", input, Alisp, &r)) {
                lval *x = lval_eval(env, lval_read(r.output));
                lval_println(x);
                lval_del(x);

                mpc_ast_delete(r.output);
            } else {
                mpc_err_print(r.error);
                mpc_err_delete(r.error);
            }
        }
        free(input);
    }

REPL_EXIT:
    mpc_cleanup(6, Number, Symbol, Qexpr, Sexpr, Expr, Alisp);
    return 0;
}
