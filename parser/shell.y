%{
#include "command.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int yylex(void);
void yyerror(const char *s);

/* Shared parser outputs consumed by main.c */
Pipeline *g_parsed_pipeline = NULL;
int g_eof_reached = 0;
%}

%union {
    char *str;
    Command *cmd;
    Pipeline *pipe;
}

%token <str> WORD
%token PIPE REDIR_IN REDIR_OUT REDIR_APPEND BACKGROUND ASSIGN NEWLINE

%type <pipe> command_line pipeline
%type <cmd> simple_cmd

%destructor { free($$); } <str>
%destructor { free_command($$); } <cmd>
%destructor { free_pipeline($$); } <pipe>

%%

line:
    /* Empty input at EOF (Ctrl+D) */
    {
        g_eof_reached = 1;
        g_parsed_pipeline = NULL;
        YYACCEPT;
    }
    | NEWLINE
    {
        /* Ignore empty or whitespace-only lines */
        g_parsed_pipeline = NULL;
        YYACCEPT;
    }
    | command_line NEWLINE
    {
        g_parsed_pipeline = $1;
        YYACCEPT;
    }
    | command_line
    {
        /* Handle command followed immediately by Ctrl+D (EOF) */
        g_parsed_pipeline = $1;
        g_eof_reached = 1;
        YYACCEPT;
    }
    | error NEWLINE
    {
        /* Recover cleanly on syntax error without terminating minishell */
        yyerrok;
        g_parsed_pipeline = NULL;
        YYACCEPT;
    }
    ;

command_line:
    pipeline
    {
        $$ = $1;
    }
    | pipeline BACKGROUND
    {
        $1->background = 1;
        $$ = $1;
    }
    | WORD ASSIGN WORD
    {
        $$ = create_assignment($1, $3);
        free($1);
        free($3);
    }
    | WORD ASSIGN
    {
        $$ = create_assignment($1, "");
        free($1);
    }
    ;

pipeline:
    simple_cmd
    {
        $$ = create_pipeline($1, NULL);
    }
    | simple_cmd PIPE simple_cmd
    {
        $$ = create_pipeline($1, $3);
    }
    ;

simple_cmd:
    WORD
    {
        $$ = create_command($1);
        free($1);
    }
    | simple_cmd WORD
    {
        add_argument($1, $2);
        free($2);
        $$ = $1;
    }
    | simple_cmd REDIR_IN WORD
    {
        free($1->input_file);
        $1->input_file = $3;
        $$ = $1;
    }
    | simple_cmd REDIR_OUT WORD
    {
        free($1->output_file);
        $1->output_file = $3;
        $1->append_output = 0;
        $$ = $1;
    }
    | simple_cmd REDIR_APPEND WORD
    {
        free($1->output_file);
        $1->output_file = $3;
        $1->append_output = 1;
        $$ = $1;
    }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "minishell: %s\n", s);
}
