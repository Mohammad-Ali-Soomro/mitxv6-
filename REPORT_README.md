# OS Laboratory Report

This repository contains the implementation and documentation for an Operating Systems laboratory project based on MIT's xv6-RISC-V operating system.

## Report Files

- **OS_Lab_Report.md** - Complete lab report in Markdown format
- **OS_Lab_Report.pdf** - PDF version of the report (ready for submission)

## Report Structure

The report covers three main tasks completed over three weeks:

### Task 1: User Program and System Call (Week 1)
- Created a user program (`user/hey.c`)
- Implemented a new system call (`getyear()`)
- Demonstrates kernel-user space interaction

### Task 2: Utilities Lab Implementation (Week 2)
- `sleep` - Pause execution for specified ticks
- `pingpong` - Inter-process communication using pipes
- `primes` - Concurrent prime number generation (Sieve of Eratosthenes)
- `find` - Recursive directory search utility
- `xargs` - Build and execute commands from standard input

### Task 3: Filesystem Lab Implementation (Week 3)
- **Large Files**: Implemented doubly-indirect block addressing
  - Extended maximum file size from ~268 KB to ~32 MB
  - Modified inode structure and bmap() function
- **Symbolic Links**: Added symlink support
  - New file type T_SYMLINK
  - Link creation and resolution
  - Handles broken links and circular references

## Code Files

All implementation files are located in their respective directories:

### User Programs
- `user/hey.c` - User program that calls getyear system call
- `user/sleep.c` - Sleep utility
- `user/pingpong.c` - Ping-pong communication demo
- `user/primes.c` - Prime number sieve
- `user/find.c` - File search utility
- `user/xargs.c` - Command builder utility
- `user/bigfile.c` - Large file test program
- `user/symlinktest.c` - Symbolic link test program

### Kernel Modifications
- `kernel/sysproc.c` - Contains sys_getyear() implementation
- `kernel/syscall.h` - System call number definitions
- `kernel/syscall.c` - System call dispatcher
- `kernel/sysfile.c` - Contains sys_symlink() and modified sys_open()
- `kernel/fs.c` - Modified bmap() for doubly-indirect blocks
- `kernel/fs.h` - File system constants (NDIRECT, NINDIRECT, MAXFILE)
- `kernel/stat.h` - File type definitions (T_SYMLINK)

### User-Kernel Interface
- `user/user.h` - User-space function declarations
- `user/usys.pl` - System call stub generator

## Building and Testing

To build xv6 with all implementations:
```bash
make qemu
```

To test individual utilities:
```bash
# In xv6 shell
$ hey
$ sleep 10
$ pingpong
$ primes
$ find / README
$ echo "line1\nline2" | xargs echo test
$ bigfile
$ symlinktest
```

## Report Contents

Each task section in the report includes:
1. **Understanding**: Brief description of the task requirements
2. **Solution Approach**: Detailed algorithm and implementation strategy
3. **Learning Outcomes**: Key concepts and skills acquired

The report also includes a comprehensive appendix with complete source code for Task 3.

## Submission

The **OS_Lab_Report.pdf** file is ready for submission. It contains:
- Cover information
- Detailed analysis of all three tasks
- Algorithms and pseudocode
- Learning outcomes
- Complete source code appendix
- Well-formatted with proper indentation

Total pages: ~25-30 pages including code appendix

---

**Author**: Mohammad Ali Soomro  
**Course**: Operating Systems Laboratory  
**Platform**: xv6-RISC-V  
**Semester**: 2025
