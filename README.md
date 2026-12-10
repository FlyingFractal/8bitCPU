# 8bitCPU

An 8-bit accumulator processor built in Logisim-Evolution, featuring a shared internal bus, a ROM-based microcode control unit, and a custom two-pass C assembler (vibe-coded with Gemini). Most of the components like the Program Counter, the ALU, the registers etc.  are custom made by me whereas the RAM, ROM and a few other components are taken from the Logisim library.

## Architecture & Instruction Format

This CPU uses a **variable-length instruction set** (1-byte and 2-byte instructions) to support a full 256-byte (`0x00`–`0xFF`) memory address space:

* **1-Byte Instructions:** Standalone commands that require no extra data (e.g., `HLT`, `NOP`). The opcode occupies a single memory byte.
* **2-Byte Instructions:** Operations requiring an operand (e.g., `LDAI`, `LDA`). The first byte holds the opcode, and the immediate next byte holds the 8-bit literal value or target memory address.

### Addressing Modes Example
* **Immediate (`LDAI n`):** Loads the literal value `n` from the next memory byte directly into the Accumulator.
* **Direct (`LDA n`):** Reads the byte `n` as a pointer, then loads the value stored *at* memory address `n` into the Accumulator.

## Assembly & Usage

The [`assembler/`](./assembler/) directory contains the C source code and a Windows executable (`asm8.exe`). Full opcode lists are located in the [`docs/`](./docs/) folder. To run a program, right-click the RAM component and click on "Load Image" and select the appropriate hex file. Click on the CLR button in the CPU before running any programs.

### Syntax Rules
1. **Operands:** Separate the operand from the mnemonic with one space and use the `0x` hex prefix (do not use square brackets).
2. **Labels:** End label names with a colon(e.g., `start:`).
3. **Memory Placement:** Use `.org` directive to set the current assembly address. Because instructions vary in size, keep byte offsets in mind when placing data (for example, `.org 0x04 LDA 0x01` places the opcode at `0x04` and the operand at `0x05`) and .db to write bytes to memory (for example, `.org 0x0F .db 0x01, 0x02, 0x03` writes the numbers 1, 2, 3 in memory starting with address 0x0F.
4. **Formatting:** Write one instruction per line, with an optional label at the beginning (labels can occupy their own separate line as well)

## ALU
The ALU supports only ADD, SUB, AND, and OR operations. The Flags are stored in a 3 bit register, with Z being the LSD, followed by N, and C the MSD.

### Compiling Programs
Run the assembler from your terminal to convert `.asm` source code into a Logisim v2.0 raw hex image:
`assembler input.asm output.hex`

## Repository Contents
* **[`COMP.circ`](./COMP.circ):** Main processor circuit for Logisim-Evolution.
* **[`assembler/`](./assembler/):** Two-pass C assembler source code and Windows binary.
* **[`docs/`](./docs/):** Full instruction set architecture (ISA) and opcode documentation.
* **[`microcode/`](./microcode/):** Hex images for the control unit ROM.
* **[`examples/`](./examples/):** Sample programs, including a Fibonacci generator and a hardcoded multiplication routine.

## Acknowledgement 
Acknowledgement is due to Mazin-03 github project Veecom, a 32 bit RISC-V style CPU. Admittedly I do not understand much about how it works, but it did inspire me to try to build one of my own, even if on a smaller scale. The book 'Code' by Charles Petzold was also inspiring and educating. I am also grateful to the authors and contributors to the Logisim-Evolution project; I have found it to be a fun and educating application. Thanks is due also to Gemini AI, on which I did rely during this project to look up info or for instance, write the compiler code. Lastly, the Computer Science series at the youtube channel CrashCourse hosted by Ms Carrie-Anne was influential too.

Note: 
This is by no means a complete description of the CPU yet and there's much room for improvement for clarity, depth etc. But I trust it should be easy enough to program and run programs on it for anyone. There are countless other 8-bit CPUs here on github. This is nothing new or ingenius, of course. It was only a hobby project to help broaden my knowledge of Computers and Computing. My designing process was very ad-hoc and so the final product is rather unpolished with wires everywhere and no overarching design philosophy. Though it was not a deliberate choice, it kight have the unintended benefit that because the whole CPU is in front of the user, it might be somewhat more approachable and easy to tinker with. I do not have much formal knowledge of Computer Architecture. The underlying components, such as the ALU and the registers were made after reading the book Code by Charles Petzold, combined with some help from the internet. Other things such as the Program Counter and ROM based decoder were googled and made on the fly. As such, you will see that this README file is rather lacking in formal descriptive terms of how this CPU is meant to eork, but that is because I have no clue. However, over the course of a few days, I did a lot of tinkering and debugging and the final product does not seem to have any bugs. When you load the COMP.circ file, initially all wires will appear RED and show error, but that us resolved by clicking the CLR button provided in the file. 
