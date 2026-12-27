# Lab 8 – Threads and Race Conditions

## Task 1 – Bank Account Race Condition

In [bank.c](bank.c), two threads deposit and withdraw equal amounts. Why can the final balance still change?

### 1. Set up the shared account

![Header files and initial balance](image/img1.lab8.png)

The program uses `stdio.h` for printing and `pthread.h` for thread functions. Both threads use the same global variable, `bank_balance`, which starts at 1,000.

### 2. Define the two jobs

![The depositor and withdrawer loops](image/img2.lab8.png)

The depositor adds 10 with `+=`. The withdrawer subtracts 10 with `-=`. Each loop runs 100,000 times, so the deposits and withdrawals should cancel out.

### 3. Start both threads

![Two calls to pthread_create](image/img3.lab8.png)

The first `pthread_create()` starts Thread A with `depositor`. The second starts Thread B with `withdrawer`. Either thread can run while the other is still working.

### 4. Wait for the result

![Joining both threads before printing the balance](image/img4.lab8.png)

Each `pthread_join()` makes `main()` wait for one thread to finish. Once both finish, `printf()` shows the balance. Waiting ensures the work has ended, but it cannot recover an update that was overwritten.

### Compile and run in WSL

Run these commands from the `racecondition` folder. The first builds the program with thread support. The second runs it.

```bash
gcc bank.c -o bank -pthread
./bank
```

### Why the balance changed

I expected **1,000**. My terminal showed the following result.

```text
Final bank balance: -685650
```

Suppose both threads read a balance of 1,000. The depositor adds 10 and saves 1,010. The withdrawer still uses the old balance of 1,000, subtracts 10 and saves 990. This overwrites the deposit, so the balance ends up at 990 instead of 1,000. This is called a **lost update**.

In C, this data race causes undefined behavior, so the result can vary. Both threads could use the same mutex to let only one thread read, change and write the balance at a time.

## Task 2 - Shared Log Buffer

In [logbuffer.c](logbuffer.c), three threads share one log. Each thread writes its own number five times. Together, they should fill 15 spaces.

### 1. Set up the log

![The shared log and its starting position](image/img5.lab8.png)

`log_buffer` has room for 50 characters. `log_index` tells the threads where to write next. It starts at 0, the first space.

### 2. Write a number five times

![The loop inside write_log](image/img6.lab8.png)

Each time through the loop, the thread checks the position, writes its number and adds 1 to `log_index`.

### 3. Start the three threads

![Three calls to pthread_create](image/img7.lab8.png)

`pthread_create()` starts each thread. They all run `write_log()`, but each gets a different number to write, either 1, 2 or 3.

### 4. Wait and print the log

![Waiting for the threads and printing the first 15 spaces](image/img8.lab8.png)

`pthread_join()` makes the main program wait for all three threads to finish. The program then prints the first 15 spaces and the final index. An underscore (`_`) marks an empty space.

### 5. Run the program in WSL

From the `racecondition` folder, compile and run the program with these commands.

```bash
gcc logbuffer.c -o logbuffer -pthread
./logbuffer
```

![Terminal showing 111112222233333 and a final index of 15](image/img9.lab8.png)

In this run, the log showed `111112222233333`. Each number appeared five times, and the final index was 15. The numbers can appear in a different order on another run.

### Why can a number go missing?

Two threads can both see 0 as the next position. If the first writes 1 there and the second writes 2 in the same space, the 2 replaces the 1. This is a **race condition**.

A **mutex** works like a lock. Each thread could lock the log before checking the position and unlock it after updating the index. That way, only one thread can do these steps at a time.
