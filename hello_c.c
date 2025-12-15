#include <stdio.h>

extern void hello_fortran(void);

int main(void) {
    printf("Hello from C!\n");
    hello_fortran();  // Call Fortran
    return 0;
}
