#include "process.h"
#include "breakpoint.h"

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
    int status = 0;
    struct user_regs_struct reg;

    if (ptrace(PTRACE_GETREGS, pid, NULL, &reg) == -1)
    {
        perror("PTRACE_GETREGS");
        return -1;
    }

    Breakpoint *bp = bp_find(reg.rip);

    if (bp != NULL)
    {
        if (bp_disable(pid, bp) == -1)
        {
            perror("bp_disable before step");
            return -1;
        }

        if (ptrace(PTRACE_SINGLESTEP, pid, NULL, NULL) == -1)
        {
            perror("PTRACE_SINGLESTEP"); 
            return -1;
        }

        if (waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid after step");
            return -1;
        }

        if (WIFEXITED(status) || WIFSIGNALED(status))
        {
            printf("process ended\n");
            return 1; 
        }

        if (bp_enable(pid, bp) == -1)
        {
            perror("bp_enable after step");
            return -1;
        }
    }

    if (ptrace(PTRACE_CONT, pid, NULL, NULL) == -1)
    {
        perror("PTRACE_CONT");
        return -1;
    }

    if (waitpid(pid, &status, 0) == -1)
    {
        perror("waitpid after cont");
        return -1;
    }

    if (WIFEXITED(status) || WIFSIGNALED(status))
    {
        printf("process ended\n");
        return 1;
    }
    else if (WIFSTOPPED(status))
    {
        if (WSTOPSIG(status) == SIGTRAP)
        {
            if (ptrace(PTRACE_GETREGS, pid, NULL, &reg) == -1)
            {
                perror("PTRACE_GETREGS after SIGTRAP"); 
                return -1;
            }

            Breakpoint *bp_n = bp_find(reg.rip - 1);
            if (bp_n != NULL)
            {
                reg.rip -= 1; 

                if (ptrace(PTRACE_SETREGS, pid, NULL, &reg) == -1)
                {
                    perror("PTRACE_SETREGS"); 
                    return -1;
                }

                if (bp_disable(pid, bp_n) == -1)
                {
                    perror("bp_disable after hit");
                    return -1;
                }

                printf("Breakpoint hit at 0x%llx\n", reg.rip); 
            }
        }
        else
        {
            printf("Stopped by signal %d\n", WSTOPSIG(status)); 
        }
    }

    return 0; 
}
int detach(pid_t pid)
{
    int error=0;
    error= ptrace(PTRACE_DETACH,pid,NULL,NULL);

    if(error==-1) 
    {
        perror("couldnt detach\n");
        return error;
    }

    return error;
}

