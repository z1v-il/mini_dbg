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

int memread(pid_t pid, void* targetaddr, void* destbuff, ssize_t len);

int memwrite(pid_t pid, void* targetaddr, const void* sourcebuff, ssize_t len);