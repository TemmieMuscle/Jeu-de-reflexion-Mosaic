#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


bool test_dummy(){
    return true;
}

int main(int argc,char*argv[]){
    if(argc==1){
        return EXIT_FAILURE;
    }

    bool ok=false;
    if(strcmp(argv[1],"dummy")==0){
        ok=test_dummy();
    }
    if(ok==true){
        return EXIT_SUCCESS;
    }
    else{
        return EXIT_FAILURE;
    }
}
