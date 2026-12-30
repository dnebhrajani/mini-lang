//--------------------------------------------------------------------------------
// Module: symtab
// File: symtab.c
// Description:
//      Symbol table mapping variable names to int values and initialization
//      state using libll.
//--------------------------------------------------------------------------------

#include "symtab.h"
#include "libll.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  int value;
  bool initialized;
} sym_entry;

static ll *sym_list = NULL;

static char *copy_string(const char *src) {
  size_t len = strlen(src);
  char *copy = (char *)malloc(len + 1);
  if (!copy) {
    fprintf(stderr, "[FATAL] symtab: Unable to allocate memory for variable name.\n");
    exit(EXIT_FAILURE);
  }
  memcpy(copy, src, len + 1);
  return copy;
}

static int compare_entry(void *a, void *b) {
  const sym_entry *e1 = (const sym_entry *)a;
  const sym_entry *e2 = (const sym_entry *)b;
  return strcmp(e1->name, e2->name);
}

static void destroy_entry(void *data) {
  sym_entry *entry = (sym_entry *)data;
  if (!entry) {
    return;
  }
  free(entry->name);
  free(entry);
}

static sym_entry *find_entry(const char *name) {
  sym_entry key = { (char *)name, 0, false };
  ll *node = llsearch(sym_list, &key, compare_entry);
  return (sym_entry *)llgetdata(node);
}

static bool insert_entry(const char *name, int value, bool initialized, const char *func) {
  if (!name || name[0] == '\0') {
    fprintf(stderr, "[ERROR] %s(): Invalid null or empty variable name.\n", func);
    return false;
  }

  if (find_entry(name) != NULL) {
    fprintf(stderr, "[ERROR] %s(): Variable '%s' is already declared.\n", func, name);
    return false;
  }

  sym_entry *entry = (sym_entry *)malloc(sizeof(sym_entry));
  if (!entry) {
    fprintf(stderr, "[FATAL] %s(): Unable to allocate memory for entry.\n", func);
    exit(EXIT_FAILURE);
  }

  entry->name = copy_string(name);
  entry->value = value;
  entry->initialized = initialized;
  sym_list = lladd(sym_list, entry);
  return true;
}

//--------------------------------------------------------------------------------
// Function: symtab_decl
//
// Description:
//      Declares a new uninitialized variable. Returns false if already declared
//      or if the name is invalid.
//--------------------------------------------------------------------------------

bool symtab_decl(const char *name) {
  return insert_entry(name, 0, false, "symtab_decl");
}

//--------------------------------------------------------------------------------
// Function: symtab_decl_init
//
// Description:
//      Declares a new variable initialized to `value`. Returns false if already
//      declared or if the name is invalid.
//--------------------------------------------------------------------------------

bool symtab_decl_init(const char *name, int value) {
  return insert_entry(name, value, true, "symtab_decl_init");
}

//--------------------------------------------------------------------------------
// Function: symtab_assign
//
// Description:
//      Updates an already-declared variable with `value` and marks it
//      initialized. Returns false if the variable has not been declared.
//--------------------------------------------------------------------------------

bool symtab_assign(const char *name, int value) {
  if (!name || name[0] == '\0') {
    fprintf(stderr, "[ERROR] symtab_assign(): Invalid null or empty variable name.\n");
    return false;
  }

  sym_entry *existing = find_entry(name);
  if (!existing) {
    fprintf(stderr, "[ERROR] symtab_assign(): Variable '%s' is not declared.\n", name);
    return false;
  }

  existing->value = value;
  existing->initialized = true;
  return true;
}

//--------------------------------------------------------------------------------
// Function: symtab_exists
//
// Description:
//      Returns true if a variable with `name` has been declared (whether or not
//      it has been initialized).
//--------------------------------------------------------------------------------

bool symtab_exists(const char *name) {
  if (!name || name[0] == '\0') {
    return false;
  }
  return find_entry(name) != NULL;
}

//--------------------------------------------------------------------------------
// Function: symtab_get
//
// Description:
//      Looks up a variable by name. Stores its value in *out_value and returns
//      true only if it is both declared and initialized; otherwise returns false.
//--------------------------------------------------------------------------------

bool symtab_get(const char *name, int *out_value) {
  if (!name || name[0] == '\0' || !out_value) {
    return false;
  }

  sym_entry *entry = find_entry(name);
  if (!entry || !entry->initialized) {
    return false;
  }

  *out_value = entry->value;
  return true;
}

//--------------------------------------------------------------------------------
// Function: symtab_clear
//
// Description:
//      Frees all entries stored in the symbol table and resets it to empty.
//--------------------------------------------------------------------------------

void symtab_clear(void) {
  lldestroy(sym_list, destroy_entry);
  sym_list = NULL;
}
