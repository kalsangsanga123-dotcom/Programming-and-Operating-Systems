# Lab 6 - Child Processes

In [process_approach.c](process_approach.c), the parent process creates three child processes. Each child adds two numbers and prints its answer.

## 1. Add two numbers

![The calculate_sum function](image/img1.lab6.png)

The function `calculate_sum()` adds two numbers and prints the child number, the calculation and the answer.

## 2. Create three children

The parent calls `fork()` three times. Each new child gets a return value of zero, so it runs its own calculation and then exits.

![Child 1 adds 10 and 5](image/img2.lab6.png)

Child 1 adds 10 + 5 and prints 15.

![Child 2 adds 50 and 25](image/img3.lab6.png)

Child 2 adds 50 + 25 and prints 75.

![Child 3 adds 100 and 200](image/img4.lab6.png)

Child 3 adds 100 + 200 and prints 300.

The answers can appear in a different order each time because the operating system decides when each child runs.

## 3. Wait for the children

![The parent waits for all three children](image/img5.lab6.png)

The parent calls `wait(NULL)` three times, once for each child. After all three finish, the parent prints its final message and exits.

## Run the program

Open a Linux or WSL terminal in the Lab-6 folder and run these commands.

```bash
gcc process_approach.c -o process_approach
./process_approach
```
