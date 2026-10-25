## ADDED Requirements

### Requirement: Own code/data separation
The project's own disassembler SHALL find the ROM's code by following control flow from the entry point and from
pointers to code, mark ARM and Thumb functions with their address and size, and leave everything else as data.

#### Scenario: Coverage report
- **WHEN** the disassembler runs on the ROM
- **THEN** it reports the number of functions found (ARM and Thumb) and the bytes of code and of data

#### Scenario: Reassembles identically
- **WHEN** every found function is emitted as assembly and the rest as extracted data
- **THEN** the matching build still produces the identical ROM

### Requirement: One symbol file
Names, sizes and types of functions and data SHALL live in one text file the disassembler and the build both read,
so renaming a symbol is a one-line change.

#### Scenario: Rename
- **WHEN** a symbol is renamed in the symbol file
- **THEN** the next build uses the new name everywhere and still matches
