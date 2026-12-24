%{
#include "command.h"
#include "shell.tab.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Expand $VAR references within a scanned word using getenv() */
static char *expand_env_vars(const char *src) {
    size_t cap = strlen(src) + 64;
    size_t len = 0;
    char *out = (char *)malloc(cap);
    if (!out) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; src[i] != '\0'; ) {
        if (src[i] == '$' && (isalpha((unsigned char)src[i + 1]) || src[i + 1] == '_')) {
            i++; /* Skip '$' */
            size_t start = i;
            while (isalnum((unsigned char)src[i]) || src[i] == '_') {
                i++;
            }
            size_t var_len = i - start;
            char *var_name = (char *)malloc(var_len + 1);
            memcpy(var_name, src + start, var_len);
            var_name[var_len] = '\0';

            const char *val = getenv(var_name);
            free(var_name);

            if (val) {
                size_t val_len = strlen(val);
                if (len + val_len + 1 >= cap) {
                    cap = (len + val_len + 1) * 2;
                    out = (char *)realloc(out, cap);
                }
                memcpy(out + len, val, val_len);
                len += val_len;
            }
        } else {
            if (len + 2 >= cap) {
                cap *= 2;
                out = (char *)realloc(out, cap);
            }
            out[len++] = src[i++];
        }
    }
    out[len] = '\0';
    return out;
}
%}

%option noyywrap
%option nounput
%option noinput

%%

[ \t]+                  { /* Ignore horizontal whitespace */ }
#.*                     { /* Ignore comments starting with # */ }
">>"                    { return REDIR_APPEND; }
">"                     { return REDIR_OUT; }
"<"                     { return REDIR_IN; }
"|"                     { return PIPE; }
"&"                     { return BACKGROUND; }
"="                     { return ASSIGN; }
\r?\n                   { return NEWLINE; }
[^ \t\r\n|<>&#=]+       { yylval.str = expand_env_vars(yytext); return WORD; }
<<EOF>>                 { return 0; }

%%
