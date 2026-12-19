
#include "use_itoa.h"
#include <stdio.h>
#include <stdlib.h>

int use_itoa() {
    char buf[32];
    itoa(12345, buf, 10);
    printf("Result: %s\n", buf);
    return 0;
}