# Worksheet 1 — UFCFWK-15-2 Operating Systems  
**Student:** Abdulrahman Alfailkawi  
---
# 🧰 Assembly Environment (NASM + GCC)

All Assembly programs in this worksheet are written using **NASM in 32-bit mode** and compiled using **GCC**.  
This structure matches UWE’s required format:

- `asm_main` → main entry point in Assembly  
- `driver.c` → calls asm_main  
- `asm_io.asm` / `asm_io.inc` → provides input/output functions  
- Programs compiled with:  
  - `nasm -f elf`  
  - `gcc -m32 -no-pie`  
- All output done using:  
  - `print_int`  
  - `print_string`  
  - `print_nl`  
  - `read_int`  
  - `read_string`

This ensures portability and compatibility with the university’s marking scheme.

---

# 🛠️ Makefile (Build System)

The Makefile automates everything: assembling, compiling, linking, and cleaning.

### ✔️ What the Makefile Does:
- Converts `.asm` → `.o` using NASM  
- Compiles `driver.c` → `.o` using GCC  
- Links `.o` files together into executables  
- Ensures all programs run in **32-bit mode** (`-m32`)  
- Ensures compatibility with UWE requirements (`-no-pie`)  
- Provides a `clean` option to delete binaries and object files  

This prevents manual mistakes and keeps the project structure clean and consistent.

---

# 📸 ![alt text](makeclean_make.png)


---

# 🧩 Task 1 — Basic Addition

## ✔️ Explanation  
Task 1 demonstrates:
- Loading integer values from memory  
- Using the EAX register as an accumulator  
- Adding two numbers using `add`  
- Printing the result using `print_int`  

### How It Works:
1. `mov eax, [num1]`  
   Loads the first integer into EAX.  

2. `add eax, [num2]`  
   Adds the second integer to EAX.  
   EAX now holds the result.  

3. `call print_int`  
   Prints the final value stored in EAX.

### ✔️ Expected Output 30

## 📸 Screenshot — Task 1  [![alt text](<task1 running.png>)]


---

# 🧩 Task 1.2 — Add, Subtract, Multiply

## ✔️ Explanation  
This task demonstrates three arithmetic instructions:

### 1. ADD  
```asm
mov eax, [a]
add eax, [b]
### 2. SUBTRACT
mov eax, [a]
sub eax, [c]
### 3. Multiply
mov eax, [b]
imul eax, [c]
### expected output
10
5
6

## 📸 Screenshot — Task1_2 ![alt text](task1_2running.png)
✔️ Explanation

Task 2 demonstrates:

Reading a string using read_string

Reading an integer using read_int

Storing values in memory

Comparing integers using cmp

Conditional jumps (jl, jge)

Looping using a counter stored in memory

Program Flow:

Prints a prompt → reads the user’s name

Prints a prompt → reads an integer

Validates:

< 51 → "too small"

> 99 → "too large"

If valid:

Loops from i = 0 to count

Prints:

Welcome, <name>

Registers Used:

EAX → data movement + print argument

ECX → used as loop counter (when needed)

Memory is used to store: name, count, and i

Enter your name:
Abdulrahman
Enter count (51..99):
55
Welcome, Abdulrahman
Welcome, Abdulrahman
...

📸 Screenshot — ![alt text](task2_running.png)



Task 2 Array demonstrates low-level memory operations:

⭐ 1. Array Declaration
arr resd 100


Reserves space for 100 integers (400 bytes).

⭐ 2. Filling Array (1 to 100)

Uses a loop:

mov ecx, 0
mov eax, ecx
add eax, 1
mov [arr + ecx*4], eax


We use ecx*4 because each integer = 4 bytes.

⭐ 3. Summing Array
1 + 2 + 3 + ... + 100 = 5050

⭐ 4. Summing Range 20 to 50

Indexes 19 → 49
Total = 1085

⭐ 5. Printing Results
Sum of array = 5050
Sum of range = 1085

📸 Screenshot —![alt text](task2_array.png)
























