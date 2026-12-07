#include "process.h"


int attach(pid_t pid)
{
    int error=0;
    error= ptrace(PTRACE_ATTACH,pid,NULL,NULL);

    if(error==-1) 
    {
        perror("couldnt attach");
        return error;
    }

    waitpid(pid,NULL,0);

    return error;
}

int cont(pid_t pid)
{
    int error=0;
    error= ptrace(PTRACE_CONT,pid,NULL,NULL);

    if(error==-1) 
    {
        perror("couldnt continue");
        return error;
    }

    return error;
}

int detach(pid_t pid)
{
    int error=0;
    error= ptrace(PTRACE_DETACH,pid,NULL,NULL);

    if(error==-1) 
    {
        perror("couldnt detach");
        return error;
    }

    return error;
}

