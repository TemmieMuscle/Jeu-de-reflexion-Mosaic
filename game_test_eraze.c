#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int test_dummy(void)
{
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]){
    if (argc !=2){
        return EXIT_FAILURE;
    }
    if (strcmp("dummy", argv[1]) == 0) {
            int result=test_dummy();
        return result;
    }
    return EXIT_FAILURE;
}