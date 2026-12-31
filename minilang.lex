%{

#define YYSTYPE char *

#include <stdio.h>
#include "minilang.h"
#include "minilang.tab.h"

%}


%%

[\n] { y_lineno++; }

[ \t\n] ;

"//".*$ ;

"int" {
  return(KW_INT);
}

"print" {
  return(KW_PRINT);
}

[a-zA-Z][a-zA-Z0-9_]*  { 
  minilanglval = (char *)strdup(yytext);
  return(NAME);
}

[0-9]+ {
  minilanglval = atoi(yytext);
  return(NUMBER);
}

. {
  minilanglval = (char *)strdup(yytext);
  return(minilanglval[0]);
}


%%

void minilangerror(const char *error_msg)
{
  fprintf(stderr, "Syntax Error: Line %d near '%s' %s\n", 
	  y_lineno, yytext, error_msg);
  exit(1);
}
