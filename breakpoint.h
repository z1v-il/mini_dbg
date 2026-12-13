#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>

#define MAX_BREAKPOINTS 32

typedef struct {
    uintptr_t addr;
    uint8_t orig_byte;
    bool is_active;
} Breakpoint;

int bp_set(pid_t pid, uintptr_t addr);

int bp_remove(pid_t pid, uintptr_t addr);

Breakpoint* bp_find(uintptr_t addr);

int bp_disable(pid_t pid, Breakpoint* bp);

int bp_enable(pid_t pid, Breakpoint* bp);

void bp_clear_all(void);

void bp_delete_all(pid_t pid);