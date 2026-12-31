%{
 
#include "minilang.h"

  int e;
  //sym_entry *v = NULL;
  char *var;

%}

%union {
  int   d;
  char *c;  
  expr *e;
  stmt *s;
}

//%pure_parser
%token <c> NAME
%token <d> NUMBER 
%token <d> KW_INT
%token <d> KW_PRINT

%left '|'
%left '^'
%left '&'
%left '+' '-'
%left '*' '/'
%nonassoc UMINUS UPLUS UNOT

%type <e> expression
%type <s> statement
%type <s> decl
%type <s> assign
%type <s> print
%%

program                                : statements
                                       ;

statements                             : statement
                                       {
					 prog_add_stmt(y_prog, $1);
				       }
                                       | statements statement
				       {
					 prog_add_stmt(y_prog, $2);
				       }
                                       ;

statement                              : decl
                                       | assign
                                       | print
                                       ;

decl                                   : type NAME ';'
                                       {
					 $$ = makedecl($2, NULL);
				       }
                                       /* { */
				       /* 	 if (symtab_exists($2)) { */
				       /* 	   fprintf(stderr, "Error: Symbol `%s' previously declared.\n", $2); */
				       /* 	   exit(TRUE); */
				       /* 	 } */
				       /* 	 else { */
				       /* 	   symtab_decl($2); */
				       /* 	 } */
				       /* } */
                                       | type NAME '=' expression ';'
				       {
					 $$ = makedecl($2, $4);
				       }
                                       /* { */
				       /* 	 if (symtab_exists($2)) { */
				       /* 	   fprintf(stderr, "Error: Symbol `%s' previously declared.\n", $2); */
				       /* 	   exit(TRUE); */
				       /* 	 } */
				       /* 	 else if (finduse($2, $4)) { */
				       /* 	   fprintf(stderr, "Error: Parameter `%s' defined recursively.\n", $2); */
				       /* 	   exit(TRUE); */
				       /* 	 } */
				       /* 	 else */
				       /* 	   symtab_decl_init($2, eval($4)); */
                                       /* } */
                                       ;

assign                                 : NAME '=' expression ';'
                                       {
					 $$ = makeassign($1, $3);
				       }
                                       ;

type                                   : KW_INT
                                       ;

print                                  : KW_PRINT expression ';'
                                       {
					 $$ = makeprint($2);
				       }
                                       ;

expression                             : expression '+' expression
                                       {
					 $$ = make_expr('+', $1, $3);
                                       }
                                       | expression '-' expression 
                                       {
					 $$ = make_expr('-', $1, $3);
                                       }
                                       | expression '*' expression
                                       {
					 $$ = make_expr('*', $1, $3);
                                       }
                                       | expression '/' expression
                                       {
					 $$ = make_expr('/', $1, $3);
                                       }
                                       | expression '&' expression
				       {
					 $$ = make_expr('&', $1, $3);
				       }
                                       | expression '|' expression
                                       {
                                         $$ = make_expr('|', $1, $3);
                                       }
                                       | expression '^' expression
                                       {
                                         $$ = make_expr('^', $1, $3);
                                       }
                                       | '-' expression %prec UMINUS
                                       {
                                         $$ = makeunary('-', $2);
                                       }
                                       | '+' expression %prec UPLUS
                                       {
                                         $$ = makeunary('+', $2);
                                       }
                                       | '~' expression %prec UNOT
                                       {
                                         $$ = makeunary('~', $2);
                                       }
                                       | '(' expression ')'
                                       {
                                         $$ = $2;
                                       }
                                       | NUMBER
                                       {
                                         $$ = makenumber($1);
                                       }
                                       | NAME
                                       {
                                         $$ = makevariable($1);
                                       }
                                       ;

                                       

%%

int minilangwrap(void)
{
  return 1;
}
