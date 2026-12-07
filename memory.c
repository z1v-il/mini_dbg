#include "memory.h"
#include <sys/uio.h> 

int memread(pid_t pid, void* targetaddr, void* destbuff, ssize_t len)
{   
    struct iovec local;
    local.iov_base = destbuff;
    local.iov_len = len;
    
    struct iovec remote;
    remote.iov_base = targetaddr;
    remote.iov_len = len;

    ssize_t result = process_vm_readv(pid, &local, 1, &remote, 1, 0);

    return (result == len) ? 0 : -1;
}

int memwrite(pid_t pid, void* targetaddr, const void* sourcebuff, ssize_t len)
{
    struct iovec local;
    local.iov_base = (void*)sourcebuff; 
    local.iov_len = len;
    
    struct iovec remote;
    remote.iov_base = targetaddr;
    remote.iov_len = len;

    ssize_t result = process_vm_writev(pid, &local, 1, &remote, 1, 0);

    return (result == len) ? 0 : -1;
}