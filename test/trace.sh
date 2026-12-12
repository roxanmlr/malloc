#!/usr/bin/bash

strace $1 2>&1 | grep -E 'mmap|munmap|^write\(2, "MSG'

