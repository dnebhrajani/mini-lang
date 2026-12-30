//--------------------------------------------------------------------------------
// Module: stmt
// File: stmt.c
// Description:
//      Implementation of declaration, assignment, and print statements.
//--------------------------------------------------------------------------------

#include "stmt.h"
#include "symtab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *copy_string(const char *src, const char *func) {
  size_t len = strlen(src);
  char *copy = (char *)malloc(len + 1);
  if (!copy) {
    fprintf(stderr,
            "[FATAL] %s(): Unable to allocate memory for variable name.\n",
            func);
    exit(EXIT_FAILURE);
  }
  memcpy(copy, src, len + 1);
  return copy;
}

static stmt *alloc_stmt(stmt_type type) {
  stmt *s = (stmt *)malloc(sizeof(stmt));
  if (!s) {
    fprintf(stderr, "[FATAL] stmt: Unable to allocate memory for statement.\n");
    exit(EXIT_FAILURE);
  }

  s->type = type;
  s->name = NULL;
  s->e = NULL;
  return s;
}

//--------------------------------------------------------------------------------
// Function: makedecl
//
// Description:
//      Creates a declaration statement (`int name;` when e is NULL, or
//      `int name = e;` when e is non-NULL). Takes ownership of e.
//--------------------------------------------------------------------------------

stmt *makedecl(const char *name, expr *e) {
  if (!name || name[0] == '\0') {
    fprintf(stderr,
            "[FATAL] makedecl(): Invalid null or empty variable name.\n");
    exit(EXIT_FAILURE);
  }

  stmt *s = alloc_stmt(STMT_DECL);
  s->name = copy_string(name, "makedecl");
  s->e = e;
  return s;
}

//--------------------------------------------------------------------------------
// Function: makeassign
//
// Description:
//      Creates an assignment statement (`name = e;`). Takes ownership of e.
//--------------------------------------------------------------------------------

stmt *makeassign(const char *name, expr *e) {
  if (!name || name[0] == '\0') {
    fprintf(stderr,
            "[FATAL] makeassign(): Invalid null or empty variable name.\n");
    exit(EXIT_FAILURE);
  }
  if (!e) {
    fprintf(stderr,
            "[FATAL] makeassign(): Assignment requires a non-null expression.\n");
    exit(EXIT_FAILURE);
  }

  stmt *s = alloc_stmt(STMT_ASSIGN);
  s->name = copy_string(name, "makeassign");
  s->e = e;
  return s;
}

//--------------------------------------------------------------------------------
// Function: makeprint
//
// Description:
//      Creates a print statement (`print e;`). Takes ownership of e.
//--------------------------------------------------------------------------------

stmt *makeprint(expr *e) {
  if (!e) {
    fprintf(stderr, "[FATAL] makeprint(): Print statement requires a non-null expression.\n");
    exit(EXIT_FAILURE);
  }

  stmt *s = alloc_stmt(STMT_PRINT);
  s->e = e;
  return s;
}

static bool exec_decl(const stmt *s) {
  if (symtab_exists(s->name)) {
    fprintf(stderr, "[ERROR] exec_decl(): Variable '%s' is already declared.\n", s->name);
    return false;
  }

  if (!s->e) {
    return symtab_decl(s->name);
  }

  int value = eval(s->e);
  return symtab_decl_init(s->name, value);
}

static bool exec_assign(const stmt *s) {
  if (!symtab_exists(s->name)) {
    fprintf(stderr, "[ERROR] exec_assign(): Variable '%s' is not declared.\n", s->name);
    return false;
  }

  int value = eval(s->e);
  return symtab_assign(s->name, value);
}

static bool exec_print(const stmt *s) {
  int value = eval(s->e);
  print_expr(s->e);
  printf(" = %d\n", value);
  return true;
}

//--------------------------------------------------------------------------------
// Function: exec_stmt
//
// Description:
//      Executes a single statement. Returns true on success and false on
//      statement-level errors (e.g., redeclaration, undeclared variable).
//--------------------------------------------------------------------------------

bool exec_stmt(stmt *s) {
  if (!s) {
    fprintf(stderr, "[ERROR] exec_stmt(): Cannot execute NULL statement.\n");
    return false;
  }

  switch (s->type) {
  case STMT_DECL:
    return exec_decl(s);
  case STMT_ASSIGN:
    return exec_assign(s);
  case STMT_PRINT:
    return exec_print(s);
  default:
    fprintf(stderr, "[ERROR] exec_stmt(): Unknown statement type.\n");
    return false;
  }
}

//--------------------------------------------------------------------------------
// Function: destroy_stmt
//
// Description:
//      Frees a statement, including its copied variable name and owned
//      expression subtree.
//--------------------------------------------------------------------------------

void destroy_stmt(stmt *s) {
  if (!s) {
    return;
  }

  free(s->name);
  destroy_expr(s->e);
  free(s);
}
