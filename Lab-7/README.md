# Lab 7 - Process Control Block (PCB)

An operating system keeps a record for each process. This record is called a **Process Control Block (PCB)**. In [pcb_table.c](pcb_table.c), I used three sample records to show how a process table works.

## 1. Store information about one process

![The five fields in struct PCB](screenshots/img1.lab7.png)

I used `struct PCB` to keep five pieces of information together.

- `pid` is the number that identifies the process.
- `state` is a letter that shows the current state of the process.
- `pc` is the program counter. It holds the address of the next instruction.
- `cpu_registers` stores four values saved from the CPU.
- `burst_time` is how much CPU time the process needs for this burst.

## 2. Create three records

![Three sample records with IDs 101, 102 and 103](screenshots/img2.lab7.png)

The array `process_table[3]` holds three PCBs. Each row describes one process. For example, process 101 has state `X`, a program counter of `0x4000` and a burst time of 50.

## 3. Print the headings

```c
printf("--- OS Kernel Process Table ---\n");
printf("PID | State | Program Counter | Burst\n");
printf("-------------------------------------\n");
```

The first `printf()` prints the title. The next two print the column names and a line below them.

## 4. Print one row for each process

```c
for (int i = 0; i < 3; i++) {
    printf("%3d |   %c   |      0x%04X      | %d\n",
           process_table[i].pid,
           process_table[i].state,
           process_table[i].pc,
           process_table[i].burst_time);
}
```

The loop runs three times. It starts at index 0 and ends at index 2. Each time, it prints the process ID, state, program counter and burst time. The four register values stay in the PCB but do not appear in the table.

## 5. Compile and run in WSL

From the `Lab-7` folder in Ubuntu, I can build and run the program with these commands.

```bash
gcc pcb_table.c -o pcb_table
./pcb_table
```

![The WSL terminal shows one row each for processes 101, 102 and 103](lab7-output.png)

PowerShell could not find GCC, so I switched to Ubuntu in WSL. The program printed all three rows. Process 102 had the shortest burst time (30), and process 103 had the longest (80).
