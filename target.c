#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>

int i=0; 

int main(){   
    
    while(true)
    {
        printf("current i: %d\n",i);
        printf("process id: %d\n",getpid());
        printf("memory address: %p\n",(void *) &i);

        sleep(2);

        i++;
    }

    return 0;
}