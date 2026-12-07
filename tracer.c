#define _GNU_SOURCE

#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <sys/uio.h>
#include <elf.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <sys/user.h>

void tracer(int pid)
{
    int error=0;
    error= ptrace(PTRACE_ATTACH,pid,NULL,NULL);

    if(error==-1) 
    {
        perror("couldnt attach");
        return;
    }

    waitpid(pid,NULL,0);

    struct user_regs_struct reg;

    error= ptrace(PTRACE_GETREGS, pid, NULL, &reg);
    if(error==-1) 
    {
        perror("couldnt get regs");
        return;
    }

    printf("rip register value is : %llx \n",reg.rip);

    printf("rsp register value is : %llx \n",reg.rsp);

    printf("process is frozen rn press enter to continue \n");
    getchar();


    error= ptrace(PTRACE_DETACH,pid,NULL,NULL);

    if(error==-1) 
    {
        perror("couldnt deattach");
        return;
    }

    return;
}




int main()
{
    int pid;

    printf("enter pid: ");
    scanf("%d",&pid);
    
    while ((getchar()) != '\n');

    tracer(pid);

    return 0;
}
