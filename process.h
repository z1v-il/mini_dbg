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
#include <string.h>


int attach(pid_t pid);

int cont(pid_t pid);

int detach(pid_t pid);