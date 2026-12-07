#define _GNU_SOURCE

#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <sys/uio.h>
#include <elf.h>
#include <string.h>


void patcher(int pid, int new_value)
{
    // getting start address
    char file_path[256];
    snprintf(file_path,sizeof(file_path),"/proc/%d/maps",pid);

    FILE* procfile= fopen(file_path,"r");
    if(procfile==NULL) 
    {
        printf("cant find file (wrong pid)");
        return;
    }
    char line_buffer[512];


    while(fgets(line_buffer,sizeof(line_buffer),procfile) != NULL)
    {

        if((strstr(line_buffer,"00000000")) && (strstr(line_buffer,"/home/ziv/linux_tracer/target")))
        {
            break;
        }

    }
    
    fclose(procfile);
    unsigned long start_address;
    sscanf(line_buffer,"%lx",&start_address);

    //offset
    unsigned long offset=0x4014;

    void *memory_address = (void *)(offset+start_address);

    printf("found memory address: %p \n",memory_address);

    struct iovec newc;
    newc.iov_base = &new_value;
    newc.iov_len = sizeof(new_value);
    
    struct iovec oldc;
    oldc.iov_base = memory_address;
    oldc.iov_len = sizeof(new_value);

    ssize_t error = process_vm_writev(pid, &newc, 1, &oldc, 1,0);

    if(error== -1)
        perror("process_vm_writev failed");

}


int main()
{
    int pid;
    int new_value;

    printf("enter pid: ");
    scanf("%d",&pid);
    printf("enter new value: ");
    scanf("%d",&new_value);
    
    patcher(pid,new_value);

    return 0;
}
