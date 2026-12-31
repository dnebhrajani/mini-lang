#include "expr.h"
#include "minilang.h"
#include "stmt.h"
#include "symtab.h"
#include <stdio.h>

int main(void) {
  /*
  symtab_set("x", 6);
  symtab_set("y", 4);
  symtab_set("z", 3);
  symtab_set("w", 5);

  // Expression:
  //   ((-(x + ~z)) * (+y) + (15 / z)) ^ ((x & y) | (w - 2))
  //   = ((-(6 + -4)) * 4 + 5) ^ ((6 & 4) | (5 - 2))
  //   = ((-2) * 4 + 5) ^ (4 | 3)
  //   = (-3) ^ 7
  //   = -6

  // Left subtree: (-(x + ~z)) * (+y) + (15 / z)
  expr *e1 = makevariable("x");
  expr *e2 = makevariable("z");
  expr *e3 = makeunary('~', e2);          // ~z          = -4
  expr *e4 = make_expr('+', e1, e3);   // x + ~z      =  2
  expr *e5 = makeunary('-', e4);          // -(x + ~z)   = -2

  expr *e6 = makevariable("y");
  expr *e7 = makeunary('+', e6);          // +y          =  4
  expr *e8 = make_expr('*', e5, e7);   // -(x+~z)*(+y)= -8

  expr *e9 = makenumber(15);
  expr *e10 = makevariable("z");
  expr *e11 = make_expr('/', e9, e10); // 15 / z      =  5

  expr *e12 = make_expr('+', e8, e11); // left total  = -3

  // Right subtree: (x & y) | (w - 2)
  expr *e13 = makevariable("x");
  expr *e14 = makevariable("y");
  expr *e15 = make_expr('&', e13, e14); // x & y      =  4

  expr *e16 = makevariable("w");
  expr *e17 = makenumber(2);
  expr *e18 = make_expr('-', e16, e17); // w - 2      =  3

  expr *e19 = make_expr('|', e15, e18); // right total=  7

  // Root: left ^ right
  expr *root = make_expr('^', e12, e19);

  int result = eval(root);
  printf("Result: %d\n", result);

  destroy_expr(root);
  symtab_clear();
  */

  /*
  // Statements test
  // int x = 5;
  stmt *s1 = makedecl("x", makenumber(5));

  // int y = 5 * x;
  stmt *s2 = makedecl("y", make_expr('*', makenumber(5), makevariable("x")));

  // int x = 3;   (should fail: redeclaration)
  stmt *s3 = makedecl("x", makenumber(3));

  // x = ((y + 7) - 35) * 3;   -> ((25 + 7) - 35) * 3 = -9
  expr *e1 = make_expr('+', makevariable("y"), makenumber(7));
  expr *e2 = make_expr('-', e1, makenumber(35));
  expr *e3 = make_expr('*', e2, makenumber(3));
  stmt *s4 = makeassign("x", e3);

  // print x;   -> -9
  stmt *s5 = makeprint(makevariable("x"));

  // print y;   -> 25
  stmt *s6 = makeprint(makevariable("y"));

  // int z;
  stmt *s7 = makedecl("z", NULL);

  // z = 10;
  stmt *s8 = makeassign("z", makenumber(10));

  // print z;   -> 10
  stmt *s9 = makeprint(makevariable("z"));

  // foo = 1;   (should fail: undeclared variable)
  stmt *s10 = makeassign("foo", makenumber(1));

  printf("s1 (int x = 5): %s\n", exec_stmt(s1) ? "ok" : "failed");
  printf("s2 (int y = 5 * x): %s\n", exec_stmt(s2) ? "ok" : "failed");
  printf("s3 (int x = 3): %s\n", exec_stmt(s3) ? "ok" : "failed");
  printf("s4 (x = ((y + 7) - 35) * 3): %s\n", exec_stmt(s4) ? "ok" : "failed");
  printf("s5 (print x): ");
  exec_stmt(s5);
  printf("s6 (print y): ");
  exec_stmt(s6);
  printf("s7 (int z): %s\n", exec_stmt(s7) ? "ok" : "failed");
  printf("s8 (z = 10): %s\n", exec_stmt(s8) ? "ok" : "failed");
  printf("s9 (print z): ");
  exec_stmt(s9);
  printf("s10 (foo = 1): %s\n", exec_stmt(s10) ? "ok" : "failed");

  destroy_stmt(s1);
  destroy_stmt(s2);
  destroy_stmt(s3);
  destroy_stmt(s4);
  destroy_stmt(s5);
  destroy_stmt(s6);
  destroy_stmt(s7);
  destroy_stmt(s8);
  destroy_stmt(s9);
  destroy_stmt(s10);
  symtab_clear();
  */

  // Program test
  prog *p = makeprog();

  // int x = 5;
  prog_add_stmt(p, makedecl("x", makenumber(5)));

  // int y = 5 * x;
  prog_add_stmt(p, makedecl("y", make_expr('*', makenumber(5), makevariable("x"))));

  // x = ((y + 7) - 35) * 3;   -> -9
  expr *e1 = make_expr('+', makevariable("y"), makenumber(7));
  expr *e2 = make_expr('-', e1, makenumber(35));
  expr *e3 = make_expr('*', e2, makenumber(3));
  prog_add_stmt(p, makeassign("x", e3));

  print_expr(e3);
  printf("\n");

  // print x;   -> -9
  prog_add_stmt(p, makeprint(makevariable("x")));

  // print y;   -> 25
  prog_add_stmt(p, makeprint(makevariable("y")));

  // int z;
  prog_add_stmt(p, makedecl("z", NULL));

  // z = 10;
  prog_add_stmt(p, makeassign("z", makenumber(10)));

  // print z;   -> 10
  prog_add_stmt(p, makeprint(makevariable("z")));

  bool ok = exec_prog(p);
  printf("Program %s\n", ok ? "succeeded" : "failed");

  destroy_prog(p);

  // Verify fail-fast on redeclaration: int x = 3;
  stmt *bad = makedecl("x", makenumber(3));
  printf("Redeclaring x: %s\n", exec_stmt(bad) ? "succeeded" : "failed");
  destroy_stmt(bad);

  symtab_clear();
  return 0;
}
