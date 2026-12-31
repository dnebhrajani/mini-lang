//--------------------------------------------------------------------------------
// Module: prog
// File: minilang.c
// Description:
//      Implementation of a program as an ordered list of statements.
//--------------------------------------------------------------------------------

#include "minilang.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "minilang.tab.h"

typedef struct {
  char *name;
  bool initialized;
} check_entry;


static void destroy_stmt_wrapper(void *data) {
  destroy_stmt((stmt *)data);
}

//--------------------------------------------------------------------------------
// Function: makeprog
//
// Description:
//      Creates an empty program.
//--------------------------------------------------------------------------------

prog *makeprog(void) {
  prog *p = (prog *)malloc(sizeof(prog));
  if (!p) {
    fprintf(stderr, "[FATAL] makeprog(): Unable to allocate memory for program.\n");
    exit(EXIT_FAILURE);
  }
  p->stmts = NULL;
  return p;
}

//--------------------------------------------------------------------------------
// Function: prog_add_stmt
//
// Description:
//      Appends a statement to the end of the program and takes ownership of it.
//--------------------------------------------------------------------------------

void prog_add_stmt(prog *p, stmt *s) {
  if (!p) {
    fprintf(stderr, "[FATAL] prog_add_stmt(): Invalid null program pointer.\n");
    exit(EXIT_FAILURE);
  }
  if (!s) {
    fprintf(stderr, "[FATAL] prog_add_stmt(): Invalid null statement pointer.\n");
    exit(EXIT_FAILURE);
  }
  p->stmts = lladd(p->stmts, s);
}


//--------------------------------------------------------------------------------
// Function: exec_prog
//
// Description:
//      Executes statements in order. Stops and returns false if any statement
//      fails; returns true if all statements succeed.
//--------------------------------------------------------------------------------

bool exec_prog(prog *p) {
  if (!p) {
    fprintf(stderr, "[ERROR] exec_prog(): Cannot execute NULL program.\n");
    return false;
  }

  for (ll *curr = p->stmts; curr != NULL; curr = llgetnext(curr)) {
    stmt *s = (stmt *)llgetdata(curr);
    if (!exec_stmt(s)) {
      return false;
    }
  }
  return true;
}

//--------------------------------------------------------------------------------
// Function: destroy_prog
//
// Description:
//      Frees the program, its linked list nodes, and every owned statement.
//--------------------------------------------------------------------------------

void destroy_prog(prog *p) {
  if (!p) {
    return;
  }
  lldestroy(p->stmts, destroy_stmt_wrapper);
  free(p);
}

prog *y_prog;
int y_lineno = 1;

int main(int argc, char **argv) {
  y_prog = makeprog();
  minilangwrap();
  minilangparse();

  exec_prog(y_prog);
  
  exit(0);
}
