%{
    #include <stdio.h>
    #include <math.h>
    int yyerror(char *s);
    int yylex(void);
%}

%token NUMERO NOMBRE

%%
inicio:
      NOMBRE '=' E
    | E { printf("=%d\n", $1); }
    ;
E:
      E '+' T { $$ = $1 + $3; }
    | E '-' T { $$ = $1 - $3; }
    | T       { $$ = $1; }
    ;
T:
      T '*' F { $$ = $1 * $3; }
    | T '/' F { $$ = $1 / $3; }
    | F       { $$ = $1; }
    ;
F:
      F '^' P { $$ = (int) pow($1, $3); }
    | P       { $$ = $1; }
    ;
P:
      '(' E ')' { $$ = $2; }
    | NUMERO    { $$ = $1; }
    ;
%%
int main(void){
    return yyparse();
}

int yyerror(char *s){
    fprintf(stderr, "%s\n", s);
    return 0;
}
