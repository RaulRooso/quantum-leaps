# Embedded Dev Cheat Sheet: TM4C123 on Fedora + VS Code

Built from the Quantum Leaps course setup (GCC, OpenOCD, GDB, Cortex-Debug). Update it as the course goes on.

## 1. VS Code shortcuts

| Action | Shortcut |
| --- | --- |
| Build (runs `make`) | Ctrl+Shift+B |
| Start debugging / Continue | F5 |
| Stop debugging | Shift+F5 |
| Restart debug session | Ctrl+Shift+F5 |
| Step over (one C line, skips calls) | F10 |
| Step into (one C line, enters calls) | F11 |
| Step out of function | Shift+F11 |
| Problems panel (build errors) | Ctrl+Shift+M |
| Terminal | Ctrl+\` |
| Command Palette | Ctrl+Shift+P |
| Extensions | Ctrl+Shift+X |
| Source Control (git) | Ctrl+Shift+G |

Remember: open the **lesson folder itself** (`code lesson-02`), so `.vscode/` is at the top level.

## 2. Debug Console (GDB commands)

Type these **without** any `-exec` prefix. The target must be halted (breakpoint or step) for most of them. Lines starting with `{"output"...` or `Debug-NN:` are just Cortex-Debug's internal messages.

### Running and stepping

| Command | What it does |
| --- | --- |
| `continue` (`c`) | Run until the next breakpoint |
| `next` (`n`) | One C line, step over calls (same as F10) |
| `step` (`s`) | One C line, step into calls (same as F11) |
| `stepi` (`si`) | One **machine instruction** |
| `stepi 5` | Five machine instructions |
| `nexti` (`ni`) | One instruction, step over calls |
| `finish` | Run until the current function returns |

### Breakpoints

| Command | What it does |
| --- | --- |
| `break main` | Break at the start of `main` |
| `break main.c:12` | Break at a file and line |
| `break *0x4e` | Break at an exact address |
| `info breakpoints` | List breakpoints |
| `delete 2` | Remove breakpoint number 2 (`delete` alone removes all) |

### Registers

| Command | What it does |
| --- | --- |
| `info registers` | All core registers |
| `info registers r3 pc sp` | Only the named ones |
| `print $pc` | Value of the program counter |

Reading a line: `pc  0x60  0x60 <main+32>` means name, hex value, then the natural form. For `pc` that is the symbol plus the byte offset into the function (`<main+32>` = 32 bytes after the start of `main`). R13 = `sp`, R14 = `lr`, R15 = `pc`.

### Variables

| Command | What it does |
| --- | --- |
| `print counter` | Show a variable (decimal) |
| `print/x counter` | Hex |
| `print/t counter` | Binary |
| `print/u counter` | Unsigned decimal |
| `print/d counter` | Signed decimal |
| `print &counter` | Its address |
| `print sizeof(counter)` | Its size in bytes |
| `info locals` | All local variables |
| `set var counter = 0x7FFFFFFF` | Change a variable |
| `display counter` | Show it automatically after every stop |

**Gotcha:** at `-O0` a change only sticks if you make it at the **start** of a statement (after F10/F11 lands on the line). In the middle of `++counter` a stale copy in a register overwrites it.

### Examining memory: `x/NFU address`

N = how many, F = format, U = unit size.

| Part | Options |
| --- | --- |
| F (format) | `x` hex, `d` signed, `u` unsigned, `t` binary, `i` instruction, `c` char, `s` string |
| U (unit) | `b` byte, `h` halfword (2 bytes), `w` word (4 bytes) |

| Example | What it shows |
| --- | --- |
| `x/16xh 0x40` | 16 halfwords at 0x40 (Thumb instructions as 16-bit numbers, like the video) |
| `x/8i $pc` | Next 8 instructions at the PC, decoded |
| `x/4xw 0x0` | The first four words of the vector table |
| `x/4xw &counter` | The variable's 4 bytes as one word |
| `x/8xw $sp` | Top of the stack |

Memory is **little-endian**: bytes `00 80 00 20` are the value `0x20008000`.

### Disassembly and symbols

| Command | What it does |
| --- | --- |
| `disassemble main` | Instructions of `main` |
| `disassemble /r main` | Plus the raw machine-code bytes |
| `disassemble /s main` | Interleaved with your C source lines |
| `info line main` | Address range of a source line |
| `info symbol 0x60` | Which function/symbol contains an address |
| `list` | Show source around the current line |
| `set disassemble-next-line on` | show disasembly whre debug is currently at line |

### Talking to OpenOCD (the debug server)

| Command | What it does |
| --- | --- |
| `monitor reset halt` | Reset the chip and stop at the first instruction |
| `monitor mdw 0x20000000 4` | OpenOCD memory dump: 4 words at an address |

These are OpenOCD commands passed through GDB. I have not tested them on this board, so treat them as the first thing to try, not a guarantee.

## 3. Reading the build-inspection tools

Run these in a normal terminal in the lesson folder. Prefix is `arm-none-eabi-`.

| Command | Question it answers |
| --- | --- |
| `arm-none-eabi-size build/project.elf` | How much flash and RAM does it use? |
| `arm-none-eabi-objdump -h build/project.elf` | Where does each section live? |
| `arm-none-eabi-objdump -d build/project.elf` | What are the machine instructions? |
| `arm-none-eabi-objdump -d -S build/project.elf` | The same, mixed with the C source (needs `-g`) |
| `arm-none-eabi-objdump -s -j .text build/project.elf` | Raw bytes of the code section (vector table is first) |
| `arm-none-eabi-nm build/project.elf` | Address of every function and variable |
| `arm-none-eabi-nm -S build/project.elf` | Plus each symbol's size |

### How to read the output

- **size:** flash used = `text + data`, RAM used = `data + bss`. Limits: 256 KB flash, 32 KB RAM (stack not counted).
- **objdump -h:** VMA is where a section runs, LMA is where it is stored. They differ for `.data` (runs in RAM, stored in flash). `CONTENTS` means real bytes in the file. `.bss` has only `ALLOC`, so it is zeroed at startup.
- **objdump -d:** columns are address, machine code, mnemonic. For most instructions the destination comes first (`ldr r3, [r7, #4]`); `str` is the exception: `str r3, [r7, #4]` means store r3 into memory.
- **nm letters:** `T` code, `W` weak symbol, `D` initialized data, `B` bss, `A` absolute. Uppercase is global.
- **Vector table check (first bytes of `.text`):** word 0 = stack top (`0x20008000`), word 1 = `Reset_Handler` address **plus 1** (the Thumb bit, so it is odd).

### Common instructions

| Instruction | Meaning |
| --- | --- |
| `movs r3, #0` | Put 0 in r3 |
| `ldr r3, [r7, #4]` | Load from memory at r7+4 into r3 |
| `str r3, [r7, #4]` | Store r3 into memory at r7+4 |
| `adds r3, #1` | r3 = r3 + 1 |
| `push {r7}` / `pop {r7}` | Save / restore a register on the stack |
| `sub sp, #12` | Reserve 12 bytes of stack |
| `bl func` | Call a function (return address goes to `lr`) |
| `bx lr` | Return from a function |
| `b label` | Jump |

## 4. Build, flash, OpenOCD

| Command | What it does |
| --- | --- |
| `make` | Build (also Ctrl+Shift+B) |
| `make clean` | Delete `build/` |
| `openocd -f board/ti/ek-tm4c123gxl.cfg -c "program build/project.elf verify reset exit"` | Flash without the debugger |
| `pkill openocd` | Kill a leftover OpenOCD ('address already in use') |
| `ls /usr/share/openocd/scripts/board/ti \| grep -i tm4c123` | Find the board config file |

The `SRST error` lines from OpenOCD are harmless on this board when the program programs and verifies OK.

Makefile recipe lines must start with a real **Tab**, not spaces ('missing separator' means spaces).

## 5. Terminal basics

| Command | What it does |
| --- | --- |
| `pwd` | Where am I? |
| `ls`, `ls -A` | List files (`-A` includes hidden ones like `.vscode`) |
| `cd folder`, `cd ..` | Enter a folder, go up |
| `mkdir -p dir` | Create a folder |
| `cp -r template/. lesson-02/` | Copy a folder's contents, **including hidden files** |
| `rm -rf build` | Delete a folder (no undo, check the path first) |
| `cat file` | Print a file |
| `touch main.c` | Update a file's timestamp (forces a rebuild) |
| `code lesson-02` | Open a folder in VS Code |

### grep and pipes

`command1 | command2` feeds the output of the first into the second.

| Example | What it does |
| --- | --- |
| `grep -i tm4c file` | Lines containing 'tm4c', ignoring case |
| `grep -n main main.c` | Show line numbers |
| `grep -r GPIOF .` | Search all files under the current folder |
| `grep -v text` | Lines that do **not** match |
| `make 2>&1 \| grep -i warning` | Search build output, including error messages |
| `... \| head -8` | Only the first 8 lines |

## 6. Git

| Command | What it does |
| --- | --- |
| `git status` | What changed? Run before every commit |
| `git add .` | Stage everything not ignored |
| `git commit -m "lesson-02: message"` | Record a commit |
| `git log --oneline` | Short history |
| `git ls-files` | What is tracked (check before publishing) |
| `git remote -v` | Where does it push? |
| `git push` | Upload commits |
| `git log --format='%h %an <%ae>'` | Which name/email is on each commit |

`.gitignore` in the repo root: `*.o`, `*.elf`, `*.map`, `build/`.

## 7. Starting a new lesson

1. `mkdir lesson-02 && cp -r template/. lesson-02/`
2. `code lesson-02`, then Ctrl+Shift+B to confirm it builds.
3. Write the lesson code, F5 to debug.
4. `git add . && git commit -m "lesson-02: ..." && git push`

## 8. Gotchas learned so far

- Open the lesson folder itself, or `tasks.json` and `launch.json` are ignored.
- File names are exact: `tasks.json` and `launch.json`, singular.
- Do not F10 over a long busy-wait loop; put a breakpoint after it and Continue.
- When paused, GPIO pins keep their last state (the LED stays as it was).
- The Memory view panel shows placeholder text until you press its `+` button while paused.
- Signed overflow is undefined behavior in C; unsigned wraparound is defined.

## 9. Datasheet page pointers (TM4C123GH6PM, Rev. E)

| Topic | Page |
| --- | --- |
| Flash 256 KB and SRAM 32 KB overview | 51 |
| Memory map (Table 2-4) | 92 |
| Exception types and vector addresses | 102 to 104 |
| Reset sequence (SP and PC loaded from 0x0 and 0x4) | 214 |
