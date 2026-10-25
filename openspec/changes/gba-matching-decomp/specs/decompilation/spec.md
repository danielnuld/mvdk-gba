## ADDED Requirements

### Requirement: Verified C per function
A function SHALL count as decompiled only when its C, compiled with agbcc and the project's flags, produces exactly
the function's original bytes; a check command SHALL verify one function in isolation in seconds.

#### Scenario: Match one function
- **WHEN** `tools/check.py <function>` runs
- **THEN** it compiles the function's C, diffs its instructions against the ROM and reports match or the first
  differing instruction

#### Scenario: Equivalent but not matching
- **WHEN** a function's C behaves the same but does not match
- **THEN** it stays marked `NONMATCHING` with its assembly still used by the build, so the ROM keeps matching

### Requirement: Measurable progress
The project SHALL report decompiled functions and bytes as a share of all code, overall and per priority group.

#### Scenario: Progress report
- **WHEN** `tools/progress.py` runs
- **THEN** it prints matched functions / total, matched code bytes / total, and the same for the "player" and
  "enemies" groups

### Requirement: Priority order
Decompilation SHALL proceed by priority: Mario's movement and state, then enemies and objects, then level logic,
then menus, sound and the rest.

#### Scenario: Next target
- **WHEN** choosing the next function
- **THEN** it comes from the highest-priority group with functions left, smallest first
