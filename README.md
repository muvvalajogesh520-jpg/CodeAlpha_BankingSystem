# CodeAlpha C Task 4: Banking System

An educational, menu-driven C program using an `Account` structure. It
provides deposit, withdrawal, balance enquiry, and exit. On the first run,
the program prompts for an account number and holder name. The account and
balance are saved in `bank_account.txt` in the current working directory.

This is a learning project, not production banking software.

## Build and run

From this repository folder, compile with GCC or Clang:

```powershell
New-Item -ItemType Directory -Force build
gcc -std=c11 -Wall -Wextra -Wpedantic banking_system.c -o build\banking_system.exe
.\build\banking_system.exe
```

The shared `common\input.h` helper validates numeric input. Local account
data and compiled programs are excluded from Git.
