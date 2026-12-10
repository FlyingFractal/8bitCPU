# 8bitCPU
An 8-bit CPU simulated in the logic simulator app "Logisim-Evolution". It's a custom 8-bit accumulator CPU with a shared internal bus, and ROM-based microprogrammed control unit, paired with a custom two-pass C assembler (vibe-coded using free version of Gemini AI).

# Assembly
The assembler directory contains the assembler source code in C, as well as ab  exe file (asm8.exe) compiled for windows.
The instruction set is described in the C file as well as in the instruction set file in docs directory. 

Syntax: 1. Write the operand, if any, separated from the instruction by one whitespace and prefixed with the hexadecimal prefix 0x. Do not           wrap it in square brackets.     
        2. Labels terminate in a colon, e.g., "loop:"                     
        3. Use the directive .org to move the assembler address to any desired value, e.g., 
           ".org 0x4 
           LDA 0x1"
           writes this instruction at the address 0x04.
        4. Each line should contain only one instruction with an optional label at the start.

The assembler takes as input a plain text file with extension .asm and outputs a logisim v.2 raw hex file with extension .hex.
Example:
Entering
"assembler program.asm program.hex"
in bash takes the assembly code in program.asm and outputs the hex to a new file program.hex

# Microcode
The microcode directory contains the hexcode for the control unit ROM.

# Examples
Contains assembly source code for generating the fibonacci sequence and its assembled hex image; a hex image for a multiplication program, the operands are hard coded to 0x05 and 0x03 at memory addresses 0x01 and 0x03

PS. I do not yet know how to format .md files properly, and this is by no means a complete documentation of how this CPU is meant to work, but I will make it more exhaustive with time.
