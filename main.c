#include "process.h"
#include "registers.h"
#include "memory.h"
#include "breakpoint.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>

bool check_pid(pid_t pid)
{
    if (pid <= 0)
    {
        return false; 
    }
    if ((kill(pid, 0)) == 0) return true;

    printf("invalid pid\n");
    return false;
}

int main()
{
    pid_t curr_pid = 0;
    char input[256];

    while(true)
    {
        printf("debug>");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        char* command = strtok(input, " \n");
        char* arg1    = strtok(NULL, " \n");
        char* arg2    = strtok(NULL, " \n");

        if (command == NULL) continue;

        if (strcmp(command, "attach") == 0)
        {  
            bp_delete_all(curr_pid);
            if (arg1 == NULL) 
            {
                printf("usage: attach <pid>\n");
                continue;
            }

            pid_t target_pid = atoi(arg1);

            if (check_pid(target_pid))
            {
                if (curr_pid != 0) 
                {
                    printf("detaching from old process\n");
                    detach(curr_pid);
                    curr_pid = 0;
                }
                if ((attach(target_pid)) == 0)
                    curr_pid = target_pid; 
            }
        }

        else if (strcmp(command, "detach") == 0)
        {
            bp_delete_all(curr_pid);
            if (curr_pid != 0)
            {
                bp_clear_all();
                detach(curr_pid);
                curr_pid = 0;
            }
            else 
            {
                printf("no process attached\n");
                continue;
            }
        }

        else if (((strcmp(command, "continue")) == 0) || ((strcmp(command, "c")) == 0))
        {
            if (curr_pid != 0)
            {
                cont(curr_pid);
            }
            else 
            {
                printf("no process attached\n");
                continue;
            }
        }

        else if (strcmp(command, "regs") == 0)
        {
            if (curr_pid != 0)
            {
                print_registers(curr_pid);
            }
            else 
            {
                printf("no process attached\n");
                continue;
            }
        }

        else if (strcmp(command, "quit") == 0)
        {
            bp_delete_all(curr_pid);
            if (curr_pid != 0)
            {
                bp_clear_all();
                detach(curr_pid);
            }
            break;
        }

        else if (strcmp(command, "break") == 0)
        {
            if (curr_pid != 0)
            {
                if (arg1 == NULL)
                {
                printf("usage: break <address>\n");
                continue;
                }
                bp_set(curr_pid,strtoull(arg1, NULL, 16));
            }
            printf("no proccess attached\n");
            continue;
        }

        else if (strcmp(command, "del") == 0)
        {
            if (curr_pid != 0)
            {
                bp_remove(curr_pid,arg1);
            }
            printf("no proccess attached\n");
            continue;
        }

        else if (strcmp(command, "read") == 0)
        {
            if (curr_pid == 0)
            {
                printf("no process attached\n");
                continue;
            }

            if (arg1 == NULL)
            {
                printf("usage: read <hex_address> [length]\n");
                continue;
            }

            unsigned long long target_addr = strtoull(arg1, NULL, 16);
            int len = (arg2 != NULL) ? atoi(arg2) : 16;
            
            if (len <= 0 || len > 64) 
            {
                len = 16; 
            }

            uint8_t buf[64] = {0};

            if (memread(curr_pid, (void*)target_addr, buf, len) == 0)
            {
                for (int i = 0; i < len; i++)
                {
                    printf("%02x ", buf[i]);
                }
                printf("\n");
            }
            else
            {
                printf("failed to read memory\n");
            }
        }
        
        else
        {
            printf("unknown command\n");
            continue;
        }
    }

    return 0;
}