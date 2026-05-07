#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern struct decl *root;
extern FILE *yyin;
extern int yyparse();

int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "r");
    if(!f) {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }
    yyin = f;
    if(yyparse() == 0) {
        printf("// Pretty-printed output of: %s\n\n", argv[1]);
        decl_print(root, 0);
    }
    fclose(f);
    return 0;
}