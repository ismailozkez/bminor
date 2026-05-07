#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

extern struct decl *root;
extern FILE *yyin;
extern int yyparse();
void codegen_program(struct decl *program, const char *filename);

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
        char outfile[256];
        snprintf(outfile, sizeof(outfile), "%s.s", argv[1]);
        codegen_program(root, outfile);
    }
    fclose(f);
    return 0;
}