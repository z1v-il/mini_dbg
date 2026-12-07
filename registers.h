#pragma once

#define _GNU_SOURCE

#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <sys/uio.h>
#include <elf.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/types.h>
#include <string.h>


int print_registers(pid_t pid);
