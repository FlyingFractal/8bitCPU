# 8bitCPU

An 8-bit accumulator processor built in Logisim-Evolution, featuring a shared internal bus, a ROM-based microcode control unit, and a custom two-pass C assembler (vibe-coded with Gemini).

## Architecture & Instruction Format

This CPU uses a **variable-length instruction set** (1-byte and 2-byte instructions) to support a full 256-byte (`0x00`–`0xFF`) memory address space:

* **1-Byte Instructions:** Standalone commands that require no extra data (e.g., `HLT`, `NOP`). The opcode occupies a single memory byte.
* **2-Byte Instructions:** Operations requiring an operand (e.g., `LDAI`, `LDA`). The first byte holds the opcode, and the immediate next byte holds the 8-bit literal value or target memory address.

### Addressing Modes Example
* **Immediate (`LDAI n`):** Loads the literal value `n` from the next memory byte directly into the Accumulator.
* **Direct (`LDA n`):** Reads the byte `n` as a pointer, then loads the value stored *at* memory address `n` into the Accumulator.

## Assembly & Usage

The [`assembler/`](./assembler/) directory contains the C source code and a Windows executable (`asm8.exe`). Full opcode lists are located in the [`docs/`](./docs/) folder.

### Syntax Rules
1. **Operands:** Separate the operand from the mnemonic with one space and use the `0x` hex prefix (do not use square brackets).
2. **Labels:** End label names with a colon (e.g., `start:`).
3. **Memory Placement:** Use `.org` to set the current assembly address. Because instructions vary in size, keep byte offsets in mind when placing data (for example, `.org 0x04 LDA 0x01` places the opcode at `0x04` and the operand at `0x05`).
4. **Formatting:** Write one instruction per line, with an optional label at the beginning.

### Compiling Programs
Run the assembler from your terminal to convert `.asm` source code into a Logisim v2.0 raw hex image:
`assembler input.asm output.hex`

## Repository Contents
* **[`COMP.circ`](./COMP.circ):** Main processor circuit for Logisim-Evolution.
* **[`assembler/`](./assembler/):** Two-pass C assembler source code and Windows binary.
* **[`docs/`](./docs/):** Full instruction set architecture (ISA) and opcode documentation.
* **[`microcode/`](./microcode/):** Hex images for the control unit ROM.
* **[`examples/`](./examples/):** Sample programs, including a Fibonacci generator and a hardcoded multiplication routine.

PS. This is by no means a complete descruption of the CPU. I am still editing this.

