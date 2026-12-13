#include "breakpoint.h"
#include "memory.h"
#include <errno.h>

static Breakpoint breakpoints[MAX_BREAKPOINTS];


static int swap_byte(pid_t pid, uintptr_t addr, uint8_t new_byte, uint8_t *old_byte) {
    errno=0;
    long data = ptrace(PTRACE_PEEKDATA, pid, (void*)addr, NULL);
    if (data == -1 && errno != 0) return -1;

    if (old_byte != NULL) {
        *old_byte = (uint8_t)(data & 0xFF);
    }

    long patched = (data & ~0xFFL) | new_byte;
    return ptrace(PTRACE_POKEDATA, pid, (void*)addr, (void*)patched);
}


int bp_set(pid_t pid, uintptr_t targetaddr)
{
    if(!bp_find(targetaddr))
    {
        for(int i=0;i<MAX_BREAKPOINTS;i++)
        {
            
            if(!breakpoints[i].is_active)
            {
            Breakpoint bp;

            bp.addr=targetaddr;
            bp.is_active=true;
            if (swap_byte(pid, targetaddr, 0xCC, &bp.orig_byte) == -1) return -1;

            breakpoints[i]=bp;
            return 0;
            }
            
        }
    }
    printf("too many breakpoints or already a breakpoint, cant add another one\n");
    return -1;
}

int bp_remove(pid_t pid, uintptr_t targetaddr)
{
    for (int i=0; i<MAX_BREAKPOINTS; i++)
    {
        if (breakpoints[i].is_active && breakpoints[i].addr == targetaddr)
        {
            if (swap_byte(pid, targetaddr, breakpoints[i].orig_byte, NULL) == -1) return -1;
            breakpoints[i].is_active=false;
            return 0;
        }
    }
    printf("breakpoint not found\n");
    return -1;
}

Breakpoint* bp_find(uintptr_t targetaddr)
{
    for(int i=0;i<MAX_BREAKPOINTS;i++)
    {
        if(breakpoints[i].is_active && breakpoints[i].addr == targetaddr)
        return &breakpoints[i];
    }

    return NULL;
}

void bp_clear_all(void)
{
    for(int i=0;i<MAX_BREAKPOINTS;i++)
    {
        breakpoints[i].addr=0;
        breakpoints[i].is_active=false;
        breakpoints[i].orig_byte=0;
    }
}

void bp_delete_all(pid_t pid)
{
    for(int i=0;i<MAX_BREAKPOINTS;i++)
    {
        bp_disable(pid,&breakpoints[i]);
    }
    bp_clear_all();
}

int bp_disable(pid_t pid, Breakpoint* bp)
{
    if (bp == NULL) return -1;
    if (swap_byte(pid, bp->addr,bp->orig_byte,NULL) == -1) return -1;
    return 0;
}

int bp_enable(pid_t pid, Breakpoint* bp)
{
    if (bp == NULL) return -1;
    if (swap_byte(pid, bp->addr, 0xCC, NULL) == -1) return -1;
    return 0;
}