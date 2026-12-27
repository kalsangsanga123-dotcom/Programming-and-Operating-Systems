# Lab 5 - Functions in C

These four programs show how to pass values to a function and how to get a value back. Each program starts in `main()`.

## 1. Add two numbers and return the answer

![Returning the sum of 5 and 3](image/img1.lab5.png)

In [add.c](add.c), `main()` passes 5 and 3 to `add()`. The function returns 8. Then `main()` stores it in `result` and prints `Result: 8`.

## 2. Return a fixed number

![Returning the fixed number 42](image/img2.lab5.png)

In [number.c](number.c), `get_fixed_number()` takes no arguments and always returns 42. The program saves the number in `n` and prints `Got: 42`.

## 3. Print the sum inside the function

![Printing the sum inside print_sum](image/img3.lab5.png)

In [sum.c](sum.c), `print_sum(5, 3)` prints `Sum is: 8` itself. The word `void` before the function name means it returns no value to `main()`.

## 4. Print a message without taking arguments

![Printing a message with no arguments](image/img4.lab5.png)

In [un.c](un.c), `print_something(void)` takes no arguments and returns no value. It prints `No arguments and No return!` when `main()` calls it.

## Run the programs

Open a Linux or WSL terminal in the Lab-5 folder. Each file has its own `main()`, so compile and run each one separately.

```bash
gcc add.c -o add && ./add
gcc number.c -o number && ./number
gcc sum.c -o sum && ./sum
gcc un.c -o un && ./un
```
