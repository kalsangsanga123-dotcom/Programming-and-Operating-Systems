# Programming and Operating Systems (ST5039CMD)

Name: Kalsang Sangay Lama  
Batch: ETH39C

## Lab 5 - Functions in C

In this lab, I used four different types of functions in C.

- un.c - No arguments and no return value.
- number.c - No arguments but returns a value.
- sum.c - Takes arguments but returns no value.
- add.c - Takes arguments and returns a value.

### Observations

- void means the function does not return a value.
- Arguments are used to pass data to a function.
- return sends a value back to the caller.

## Lab 6 - Process Creation and Synchronization

File: process_approach.c

In this lab, I used fork() to create three child processes
and wait() to wait for them to finish.

### Observations

- Each child process has its own memory.
- Child processes can run independently.
- The parent waits for all three children to finish.

### Question

Do the child processes always print in numerical order?

No. The CPU scheduler decides which process runs next,
so the output order can change each time the program runs.