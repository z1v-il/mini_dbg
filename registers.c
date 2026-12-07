#include "registers.h"

int print_registers(pid_t pid)
{
    struct user_regs_struct reg;

    int error=0;

    error= ptrace(PTRACE_GETREGS, pid, NULL, &reg);

    if(error==-1) 
    {
        perror("couldnt get regs");
        return error;
    }

    printf("rbp register value is : %016llx \n",reg.rbp);

    printf("rip register value is : %016llx \n",reg.rip);

    printf("rsp register value is : %016llx \n",reg.rsp);

    printf("rdi register value is : %016llx \n",reg.rdi);
    printf("rsi register value is : %016llx \n",reg.rsi);
    printf("rdx register value is : %016llx \n",reg.rdx);
    printf("rcx register value is : %016llx \n",reg.rcx);
    printf("rbx register value is : %016llx \n",reg.rbx);
    printf("rax register value is : %016llx \n",reg.rax);

    return error;
}