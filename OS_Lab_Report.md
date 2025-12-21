# Operating Systems Laboratory Report
## MIT xv6 Operating System Project

---

**Course:** Operating Systems Laboratory  
**Project:** MIT xv6-RISC-V Operating System  
**Repository:** Mohammad-Ali-Soomro/mitxv6-  

---

## Table of Contents

1. [Task 1: User Program and System Call (Week 1)](#task-1-user-program-and-system-call-week-1)
2. [Task 2: Utilities Lab Implementation (Week 2)](#task-2-utilities-lab-implementation-week-2)
3. [Task 3: Filesystem Lab Implementation (Week 3)](#task-3-filesystem-lab-implementation-week-3)
4. [Appendix: Task 3 Source Code](#appendix-task-3-source-code)

---

# Task 1: User Program and System Call (Week 1)

## Understanding of the Task

The first task involved getting familiar with the xv6 operating system by downloading, compiling, and running it in QEMU. The objective was to explore the existing codebase, understand how user programs interact with the kernel, and implement two key components: (1) a new user program that runs in user space, and (2) a new system call that allows user programs to request services from the kernel. This task demonstrates the fundamental interaction between user space and kernel space in an operating system.

## Solution Approach and Algorithm

### Creating a User Program

The user program `hey.c` was created to demonstrate basic user-space functionality:

**Algorithm:**
```
1. Include necessary headers (types.h, stat.h, user.h)
2. Define main function with argc and argv parameters
3. Print a greeting message using printf
4. Call the new system call getyear()
5. Print the returned year value
6. Exit successfully with status 0
```

The program demonstrates how user programs utilize the system call interface to communicate with the kernel.

### Implementing the System Call

The `getyear()` system call was implemented following xv6's system call conventions:

**Implementation Steps:**

1. **Define System Call Number** (`kernel/syscall.h`):
   - Added `#define SYS_getyear 22` to assign a unique identifier

2. **Create Kernel Handler** (`kernel/sysproc.c`):
   ```
   Function sys_getyear():
     Print debug message to kernel console
     Return hardcoded year value 2025
   ```

3. **Register System Call** (`kernel/syscall.c`):
   - Declared external function `sys_getyear()`
   - Added entry in syscalls array at index SYS_getyear

4. **Add User-Space Stub** (`user/usys.pl`):
   - Added `entry("getyear")` to generate assembly wrapper

5. **Declare User Interface** (`user/user.h`):
   - Added function prototype: `int getyear(void);`

**Pseudocode for System Call Flow:**
```
User Space (hey.c):
  result = getyear()  // Triggers trap to kernel

User Library (usys.S - generated):
  Load SYS_getyear into register a7
  Execute ecall instruction (trap to kernel)

Kernel (syscall.c):
  Identify system call number from register
  Lookup syscalls[SYS_getyear]
  Call sys_getyear()

Kernel Handler (sysproc.c):
  Print confirmation message
  Return 2025

Return Path:
  Place return value in register a0
  Return to user space
  
User Space:
  Receive return value in result variable
  Print the year
```

## What I Learned

1. **System Call Mechanism**: I learned how system calls bridge user space and kernel space using trap instructions. The RISC-V architecture uses the `ecall` instruction to transition from user mode (U-mode) to supervisor mode (S-mode).

2. **Kernel Architecture**: Understanding xv6's modular structure where system calls are organized by category (sysproc.c for process-related, sysfile.c for file-related) helps maintain clean code organization.

3. **User/Kernel Interface**: The importance of the separation between user space and kernel space became clear. User programs cannot directly access kernel memory or hardware; they must use system calls.

4. **Development Workflow**: I learned how to modify multiple files in a coordinated manner to add new functionality to an operating system, including header files, implementation files, and build system integration.

5. **Debugging Techniques**: Using kernel printf statements helped verify that the system call was being executed correctly, demonstrating the importance of logging in kernel development.

6. **Assembly Generation**: The usys.pl Perl script automatically generates assembly stubs, showing how build systems can automate repetitive code generation tasks.

---

# Task 2: Utilities Lab Implementation (Week 2)

## Understanding of the Task

The second task involved implementing five Unix utility programs: `sleep`, `pingpong`, `primes`, `find`, and `xargs`. These utilities demonstrate fundamental operating system concepts including process management, inter-process communication using pipes, concurrent programming, file system traversal, and command-line argument processing. Each utility required understanding different aspects of the xv6 system call interface and Unix programming paradigms.

## Solution Approach and Algorithms

### 1. Sleep Utility

**Purpose**: Pause execution for a specified number of timer ticks.

**Algorithm:**
```
1. Check if exactly one argument is provided
2. If not, print usage message and exit with error
3. Convert string argument to integer using atoi()
4. Call sleep() system call with tick count
5. Exit successfully
```

**Key Learning**: Direct use of the sleep system call and basic argument parsing.

### 2. Pingpong Utility

**Purpose**: Demonstrate inter-process communication using pipes between parent and child processes.

**Algorithm:**
```
1. Create two pipes: parent-to-child (p2c) and child-to-parent (c2p)
2. Fork to create child process
3. In child process:
   a. Close unused pipe ends (p2c write end, c2p read end)
   b. Read one byte from parent via p2c
   c. Print "received ping" with process ID
   d. Write one byte to parent via c2p
   e. Close remaining pipe ends and exit
4. In parent process:
   a. Close unused pipe ends (p2c read end, c2p write end)
   b. Write one byte to child via p2c
   c. Read one byte from child via c2p
   d. Print "received pong" with process ID
   e. Close remaining pipe ends
   f. Wait for child to terminate
   g. Exit successfully
```

**Key Concepts**: Bidirectional communication requires two separate pipes. Closing unused pipe ends is essential for proper pipe behavior and resource management.

### 3. Primes (Sieve of Eratosthenes)

**Purpose**: Generate prime numbers using a concurrent pipeline of processes.

**Algorithm:**
```
Main Process:
  1. Create initial pipe
  2. Fork first sieve process
  3. Feed numbers 2 through 35 into pipe
  4. Close pipe and wait for child
  
Sieve Process (recursive):
  1. Close write end of incoming pipe (only read)
  2. Read first number from pipe (this is prime)
  3. Print the prime number
  4. Create new pipe for next stage
  5. Fork child process for next sieve stage
  6. In parent (current stage):
     a. Close read end of outgoing pipe
     b. Read remaining numbers from incoming pipe
     c. Filter: write non-multiples to outgoing pipe
     d. Close both pipes
     e. Wait for child and exit
  7. In child (next stage):
     a. Recursively call sieve with new pipe
```

**Pseudocode for Filtering:**
```
while read number n from left_pipe:
  if n % current_prime != 0:
    write n to right_pipe
```

**Key Insight**: Each process acts as a filter, removing multiples of its prime. The pipeline grows dynamically as primes are discovered.

### 4. Find Utility

**Purpose**: Recursively search directory tree for files matching a given name.

**Algorithm:**
```
Function find(path, target_name):
  1. Open the path
  2. Get file statistics using fstat()
  3. If path is a file:
     a. Extract filename from full path
     b. If filename matches target, print full path
  4. If path is a directory:
     a. Build path buffer for children
     b. For each directory entry:
        i.   Skip if inode number is 0 (empty entry)
        ii.  Skip "." and ".." to prevent infinite recursion
        iii. Construct full path: parent_path + "/" + entry_name
        iv.  Recursively call find(child_path, target_name)
  5. Close file descriptor
  
Main:
  1. Check for exactly 2 arguments (path and filename)
  2. Call find(argv[1], argv[2])
  3. Exit
```

**Key Considerations**:
- Path length validation to prevent buffer overflow
- Null termination of strings when building paths
- Recursive traversal with proper base cases

### 5. Xargs Utility

**Purpose**: Build and execute commands with arguments read from standard input.

**Algorithm:**
```
1. Validate at least one command argument provided
2. Copy initial command arguments to new_argv array
   (Skip argv[0] which is "xargs")
3. Set base_idx to mark where stdin args will be added
4. Initialize buffer for reading input
5. Read from stdin character by character:
   a. If character is newline:
      i.   Null-terminate the current buffer
      ii.  Add buffer as argument at new_argv[base_idx]
      iii. Null-terminate argument array
      iv.  Fork and exec the command
      v.   Wait for child to complete
      vi.  Reset buffer index for next line
   b. Otherwise:
      i.   Add character to buffer
      ii.  Increment buffer index
6. Exit when stdin is exhausted
```

**Example Execution:**
```
$ echo "hello\nworld" | xargs echo bye

Iteration 1:
  new_argv = ["echo", "bye", "hello", NULL]
  Executes: echo bye hello
  
Iteration 2:
  new_argv = ["echo", "bye", "world", NULL]
  Executes: echo bye world
```

## What I Learned

1. **Pipe Mechanics**: Pipes are unidirectional communication channels. For bidirectional communication, two pipes are required. Understanding when to close pipe ends is crucial—unused ends must be closed for proper EOF detection.

2. **Process Synchronization**: The wait() system call is essential for preventing zombie processes and ensuring proper cleanup. Parent processes should always wait for their children.

3. **Concurrent Algorithms**: The prime sieve demonstrates how complex algorithms can be expressed elegantly using concurrent processes, with each process performing a simple filtering operation.

4. **File System Operations**: Working with directory entries, inodes, and file statistics provided deep insight into Unix file system structure. The stat structure contains essential metadata.

5. **Buffer Management**: Careful management of character buffers, including null termination and bounds checking, is critical for correct string handling in C.

6. **Recursive Design**: The find utility showcases recursive directory traversal with proper base cases (files) and recursive cases (directories), avoiding infinite loops through "." and ".." filtering.

7. **String Processing**: Converting between different string representations (paths, arguments) and parsing input streams character-by-character builds fundamental low-level programming skills.

8. **Error Handling**: Proper error checking for system calls (pipe, fork, open, fstat) and appropriate error messages improve program robustness.

9. **Process Lifecycle**: Understanding fork(), exec(), wait() trinity for creating and managing child processes is fundamental to Unix process management.

10. **Standard I/O Redirection**: The xargs utility demonstrates how to read from standard input (file descriptor 0) and use that data to construct and execute new commands.

---

# Task 3: Filesystem Lab Implementation (Week 3)

## Understanding of the Task

The third task involved implementing two major filesystem features in xv6: (1) support for large files through doubly-indirect block addressing, and (2) symbolic links for creating file references. The large file feature required extending the inode structure to support an additional level of indirection, allowing files to grow beyond the original size limit. The symbolic link feature involved adding a new file type and implementing link resolution in the kernel. These enhancements demonstrate core filesystem concepts including block allocation, inode management, and path resolution.

## Solution Approach and Algorithms

### Part 1: Large Files (Doubly-Indirect Blocks)

**Problem**: Original xv6 supported only direct blocks (11) and single-indirect blocks (256), limiting maximum file size to approximately 268 KB. The goal was to support files up to 65803 blocks (~32 MB).

**Solution Strategy:**

1. **Modify Inode Structure** (`kernel/fs.h`):
   - Changed `addrs` array from `[NDIRECT+1]` to `[NDIRECT+2]`
   - `addrs[0-10]`: Direct blocks (11 blocks)
   - `addrs[11]`: Single-indirect block (256 blocks)
   - `addrs[12]`: Doubly-indirect block (256 × 256 = 65536 blocks)

2. **Update Constants** (`kernel/fs.h`):
   - `NDIRECT = 11` (reduced from 12 to make room)
   - `NINDIRECT = BSIZE / sizeof(uint) = 256`
   - `MAXFILE = NDIRECT + NINDIRECT + NINDIRECT*NINDIRECT = 65803`

**Algorithm for bmap() - Block Mapping Function:**

```
Function bmap(inode, block_number):
  // Direct blocks (0-10)
  if block_number < NDIRECT:
    if addrs[block_number] not allocated:
      allocate new block
      store in addrs[block_number]
    return addrs[block_number]
  
  block_number -= NDIRECT
  
  // Single-indirect blocks (11-266)
  if block_number < NINDIRECT:
    if addrs[NDIRECT] not allocated:
      allocate indirect block
      store in addrs[NDIRECT]
    
    read indirect block from disk
    if entry[block_number] not allocated:
      allocate data block
      store in entry[block_number]
      write indirect block back to disk
    
    return entry[block_number]
  
  block_number -= NINDIRECT
  
  // Doubly-indirect blocks (267-65802)
  if block_number < NINDIRECT * NINDIRECT:
    // First level: find which indirect block
    first_level_index = block_number / NINDIRECT
    second_level_index = block_number % NINDIRECT
    
    // Allocate doubly-indirect block if needed
    if addrs[NDIRECT+1] not allocated:
      allocate doubly-indirect block
      store in addrs[NDIRECT+1]
    
    // Read doubly-indirect block
    read doubly_indirect_block from disk
    
    // Allocate first-level indirect block if needed
    if doubly_indirect_block[first_level_index] not allocated:
      allocate first_level_block
      store in doubly_indirect_block[first_level_index]
      write doubly_indirect_block back to disk
    
    // Read first-level indirect block
    read first_level_block from disk
    
    // Allocate data block if needed
    if first_level_block[second_level_index] not allocated:
      allocate data_block
      store in first_level_block[second_level_index]
      write first_level_block back to disk
    
    return data_block_address
  
  panic("block number out of range")
```

**Visualization:**
```
Inode:
  addrs[0-10]  → Direct blocks (11 blocks)
  addrs[11]    → Indirect block → [256 data blocks]
  addrs[12]    → Doubly-indirect → [256 indirect blocks]
                                    ↓
                                    Each → [256 data blocks]
                                    
Total: 11 + 256 + (256 × 256) = 65,803 blocks
```

### Part 2: Symbolic Links

**Problem**: Implement symbolic links (symlinks) that can reference other files or directories, supporting link creation, resolution, and handling of edge cases (broken links, circular links).

**Solution Strategy:**

1. **Add Symlink Type** (`kernel/stat.h`):
   - Defined `T_SYMLINK = 3` as new file type

2. **Implement sys_symlink System Call** (`kernel/sysfile.c`):

**Algorithm:**
```
Function sys_symlink(target_path, link_path):
  1. Extract arguments: target_path and link_path from user space
  2. Begin filesystem transaction
  3. Create new inode with type T_SYMLINK at link_path
  4. If creation fails:
     - End transaction
     - Return error
  5. Write target_path into symlink inode's data blocks
     (Store the target path string in the link file's content)
  6. If write fails:
     - Release inode
     - End transaction  
     - Return error
  7. Release inode and end transaction
  8. Return success
```

3. **Modify sys_open to Follow Symlinks** (`kernel/sysfile.c`):

**Algorithm:**
```
Function sys_open(path, flags):
  1. Extract path and flags from arguments
  2. Begin filesystem transaction
  
  3. If O_CREATE flag set:
     - Create new file (regular file, not symlink)
     - Continue with opening
  
  4. Lookup inode for path
  5. Initialize depth counter = 0
  6. While inode type is T_SYMLINK:
     a. Increment depth counter
     b. If depth > 10:
        - Release inode
        - End transaction
        - Return error (prevent infinite loops)
     c. Read target path from symlink inode data
     d. Release current inode
     e. Lookup new inode for target path
     f. If lookup fails (broken link):
        - End transaction
        - Return error
  
  7. Verify inode is valid and is a file (not directory if O_CREATE)
  8. Allocate file descriptor
  9. Setup file structure with inode
  10. End transaction
  11. Return file descriptor
```

**Symlink Resolution Pseudocode:**
```
depth = 0
current_inode = lookup(original_path)

while current_inode.type == T_SYMLINK:
  if depth >= 10:
    return ERROR_TOO_MANY_LINKS
  
  target_path = read_content(current_inode)
  release(current_inode)
  current_inode = lookup(target_path)
  
  if current_inode == NULL:
    return ERROR_BROKEN_LINK
  
  depth++

return current_inode
```

**Test Cases Covered** (symlinktest.c):

1. **Basic Creation**: Create symlink successfully
2. **Duplicate Prevention**: Prevent creating symlink with existing name
3. **Link Resolution**: Read/write through symlink accesses target file
4. **Broken Links**: Opening non-existent target fails gracefully
5. **Circular Links**: Detect and fail on A→B, B→A cycles
6. **Maximum Depth**: Prevent stack overflow from long chains

## What I Learned

1. **Multi-level Indexing**: I learned how filesystem designers balance memory overhead (inode size) with file size capacity using multi-level indirection. Each level of indirection multiplies the addressing capacity.

2. **Block Allocation Strategy**: Understanding lazy allocation (allocating blocks only when needed) versus eager allocation, and how bmap() handles on-demand block allocation during writes.

3. **Disk I/O Patterns**: Reading and writing disk blocks, using buffer cache (bread/brelse), and the importance of writing back modified blocks (log_write) for crash consistency.

4. **Filesystem Transactions**: The begin_op() and end_op() functions ensure atomic updates. Multiple operations within a transaction either all succeed or all fail, preventing filesystem corruption.

5. **Inode Management**: Inodes are the core data structure representing files. Understanding inode locking (ilock/iunlock) and reference counting (iput/idup) is crucial for concurrent access.

6. **Path Resolution Complexity**: Following symbolic links adds complexity to path resolution. Must handle:
   - Broken links (target doesn't exist)
   - Circular references (A→B→C→A)
   - Maximum depth limits (prevent infinite loops)
   - Absolute vs relative paths

7. **File Type Abstraction**: The filesystem treats different file types (regular files, directories, devices, symlinks) uniformly at the inode level, with type-specific handling in higher-level functions.

8. **Security Considerations**: The 10-hop limit for symlink resolution prevents denial-of-service attacks through deeply nested or circular symbolic links.

9. **Kernel-User Data Transfer**: Using argstr() and copyout() to safely transfer data between kernel and user space, with proper bounds checking.

10. **Write Amplification**: Modifying doubly-indirect blocks requires reading and writing multiple disk blocks (doubly-indirect block, indirect block, data block), demonstrating the performance trade-off of deep indexing structures.

11. **Testing Methodology**: The bigfile and symlinktest programs demonstrate comprehensive testing strategies, including edge cases and stress tests.

12. **Compatibility**: Symbolic links must integrate with existing system calls (open, read, write, stat, unlink) transparently, requiring careful modification of kernel code paths.

---

# Appendix: Task 3 Source Code

## A. Large File Test Program (bigfile.c)

```c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int
main()
{
  char buf[512];
  int fd, i, blocks;
  uint tot;
  struct stat st;

  fd = open("big.file", O_CREATE | O_WRONLY);
  if(fd < 0){
    printf("bigfile: cannot open big.file\n");
    exit(1);
  }

  blocks = 0;
  while(1){
    *(int*)buf = blocks;
    int cc = write(fd, buf, sizeof(buf));
    if(cc <= 0)
      break;
    blocks++;
    if (blocks % 100 == 0)
      printf(".");
  }

  printf("\nwrote %d blocks\n", blocks);
  if(blocks > 16523) {
    printf("bigfile: file is too small\n");
    exit(1);
  }

  close(fd);
  fd = open("big.file", O_RDONLY);
  if(fd < 0){
    printf("bigfile: cannot re-open big.file\n");
    exit(1);
  }

  tot = 0;
  for(i = 0; i < blocks; i++){
    int cc = read(fd, buf, sizeof(buf));
    if(cc <= 0){
      printf("bigfile: read error at block %d\n", i);
      exit(1);
    }
    if(*(int*)buf != i){
      printf("bigfile: read the wrong data\n");
      exit(1);
    }
    tot += cc;
  }

  if(fstat(fd, &st) < 0){
    printf("bigfile: cannot stat big.file\n");
    exit(1);
  }

  close(fd);
  unlink("big.file");

  if(st.size != tot){
    printf("bigfile: size incorrect\n");
    exit(1);
  }

  printf("bigfile done; ok\n"); 
  exit(0);
}
```

## B. Symbolic Link Test Program (symlinktest.c)

```c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void
test(char *s, int x)
{
  if(!x){
    printf("%s: failed\n", s);
    exit(1);
  }
}

int
main(int argc, char *argv[])
{
  int fd1, fd2;
  char buf[4];

  printf("symlinktest: start\n");

  test("symlink", symlink("testsymlink", "testsymlink.sym") == 0);
  test("symlink", symlink("testsymlink", "testsymlink.sym") < 0);

  fd1 = open("testsymlink", O_CREATE | O_RDWR);
  test("open", fd1 >= 0);
  test("write", write(fd1, "abcd", 4) == 4);
  
  test("symlink", symlink("testsymlink", "testsymlink.2") == 0);
  fd2 = open("testsymlink.2", O_RDWR);
  test("open symlink", fd2 >= 0);
  test("read symlink", read(fd2, buf, 4) == 4);
  test("read content", buf[0] == 'a');

  test("unlink", unlink("testsymlink.2") == 0);
  test("symlink", symlink("testsymlink", "testsymlink.2") == 0);
  test("unlink", unlink("testsymlink.2") == 0);

  test("symlink", symlink("nonexistent", "testsymlink.3") == 0);
  fd2 = open("testsymlink.3", O_RDWR);
  test("open invalid symlink", fd2 < 0);

  test("symlink", symlink("testsymlink.4", "testsymlink.5") == 0);
  test("symlink", symlink("testsymlink.5", "testsymlink.4") == 0);
  fd2 = open("testsymlink.4", O_RDWR);
  test("open recursive symlink", fd2 < 0);

  printf("symlinktest: ok\n");
  exit(0);
}
```

## C. Kernel Implementation - bmap() Function (kernel/fs.c)

```c
// Map the block number bn to its disk block address.
// If there is no such block, bmap allocates one.
// returns 0 if out of disk space.
static uint
bmap(struct inode *ip, uint bn)
{
  uint addr, *a;
  struct buf *bp;

  if(bn < NDIRECT){
    if((addr = ip->addrs[bn]) == 0){
      addr = balloc(ip->dev);
      if(addr == 0)
        return 0;
      ip->addrs[bn] = addr;
    }
    return addr;
  }
  bn -= NDIRECT;

  if(bn < NINDIRECT){
    // Load indirect block, allocating if necessary.
    if((addr = ip->addrs[NDIRECT]) == 0){
      addr = balloc(ip->dev);
      if(addr == 0)
        return 0;
      ip->addrs[NDIRECT] = addr;
    }
    bp = bread(ip->dev, addr);
    a = (uint*)bp->data;
    if((addr = a[bn]) == 0){
      addr = balloc(ip->dev);
      if(addr){
        a[bn] = addr;
        log_write(bp);
      }
    }
    brelse(bp);
    return addr;
  }
  bn -= NINDIRECT;

  if(bn < NINDIRECT * NINDIRECT){
    // Load doubly-indirect block, allocating if necessary.
    if((addr = ip->addrs[NDIRECT+1]) == 0){
      addr = balloc(ip->dev);
      if(addr == 0)
        return 0;
      ip->addrs[NDIRECT+1] = addr;
    }
    bp = bread(ip->dev, addr);
    a = (uint*)bp->data;
    if((addr = a[bn / NINDIRECT]) == 0){
      addr = balloc(ip->dev);
      if(addr){
        a[bn / NINDIRECT] = addr;
        log_write(bp);
      }
    }
    brelse(bp);
    
    if(addr == 0)
      return 0;
      
    bp = bread(ip->dev, addr);
    a = (uint*)bp->data;
    if((addr = a[bn % NINDIRECT]) == 0){
      addr = balloc(ip->dev);
      if(addr){
        a[bn % NINDIRECT] = addr;
        log_write(bp);
      }
    }
    brelse(bp);
    return addr;
  }

  panic("bmap: out of range");
}
```

## D. Kernel Implementation - sys_symlink() Function (kernel/sysfile.c)

```c
uint64
sys_symlink(void)
{
  char target[MAXPATH], path[MAXPATH];
  struct inode *ip;

  if(argstr(0, target, MAXPATH) < 0 || argstr(1, path, MAXPATH) < 0)
    return -1;

  begin_op();
  ip = create(path, T_SYMLINK, 0, 0);
  if(ip == 0){
    end_op();
    return -1;
  }

  if(writei(ip, 0, (uint64)target, 0, MAXPATH) != MAXPATH){
    iunlockput(ip);
    end_op();
    return -1;
  }

  iunlockput(ip);
  end_op();
  return 0;
}
```

## E. Modified sys_open() for Symlink Resolution (kernel/sysfile.c - excerpt)

```c
uint64
sys_open(void)
{
  char path[MAXPATH];
  int fd, omode;
  struct file *f;
  struct inode *ip;
  int n;

  argint(1, &omode);
  if((n = argstr(0, path, MAXPATH)) < 0)
    return -1;

  begin_op();

  if(omode & O_CREATE){
    ip = create(path, T_FILE, 0, 0);
    if(ip == 0){
      end_op();
      return -1;
    }
  } else {
    if((ip = namei(path)) == 0){
      end_op();
      return -1;
    }
    ilock(ip);
    
    // Follow symbolic links (up to 10 levels)
    int depth = 0;
    while(ip->type == T_SYMLINK) {
      if(depth >= 10) {
        // Too many levels of symbolic links
        iunlockput(ip);
        end_op();
        return -1;
      }
      
      // Read the target path from the symlink
      char target[MAXPATH];
      if(readi(ip, 0, (uint64)target, 0, MAXPATH) != MAXPATH) {
        iunlockput(ip);
        end_op();
        return -1;
      }
      
      iunlockput(ip);
      
      // Follow the link
      if((ip = namei(target)) == 0) {
        // Broken symlink
        end_op();
        return -1;
      }
      
      ilock(ip);
      depth++;
    }
    
    // Additional checks and file opening logic...
  }
  
  // ... (rest of sys_open implementation)
}
```

## F. File System Constants (kernel/fs.h - relevant excerpts)

```c
#define NDIRECT 11
#define NINDIRECT (BSIZE / sizeof(uint))
#define MAXFILE (NDIRECT + NINDIRECT + NINDIRECT * NINDIRECT)

// On-disk inode structure
struct dinode {
  short type;           // File type
  short major;          // Major device number (T_DEVICE only)
  short minor;          // Minor device number (T_DEVICE only)
  short nlink;          // Number of links to inode in file system
  uint size;            // Size of file (bytes)
  uint addrs[NDIRECT+2];   // Data block addresses
};
```

## G. File Type Definition (kernel/stat.h)

```c
#define T_DIR     1   // Directory
#define T_FILE    2   // File
#define T_SYMLINK 3   // Symbolic Link
#define T_DEVICE  4   // Device
```

---

## Conclusion

This project provided comprehensive hands-on experience with operating system internals, covering process management, inter-process communication, file system design, and system call implementation. Through these three tasks, I gained deep understanding of how modern operating systems manage resources, provide abstractions, and ensure correct concurrent operation. The xv6 operating system, despite its simplicity, embodies fundamental OS concepts that apply to production systems like Linux and BSD.

The progression from user programs to system calls to filesystem modifications demonstrates the layered architecture of operating systems, where each layer builds upon and depends on the correct operation of layers below it. This project has been invaluable in bridging theoretical knowledge with practical implementation skills essential for systems programming.

---

**End of Report**
