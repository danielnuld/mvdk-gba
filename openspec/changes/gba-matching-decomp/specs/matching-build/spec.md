## ADDED Requirements

### Requirement: Byte-identical ROM
The build SHALL produce `build/mvdk.gba` identical to the user's ROM (md5 `ceda12928a686878795def3b413ccfc2`) at
every commit, and SHALL fail with the first differing address when it is not.

#### Scenario: Clean build matches
- **WHEN** `make` runs with `baserom.gba` in the repo root
- **THEN** it prints `mvdk.gba: OK` and exits 0

#### Scenario: A change breaks the match
- **WHEN** a C or assembly change makes any byte differ
- **THEN** `make` exits non-zero and prints the first differing ROM address and the symbol containing it

### Requirement: No ROM data in git
The repository SHALL NOT contain the ROM or any bytes extracted from it (graphics, levels, sound, raw data);
the build SHALL extract them from `baserom.gba` into the ignored `build/` directory.

#### Scenario: Data comes from the user's ROM
- **WHEN** the build needs a data block
- **THEN** it reads it from `baserom.gba` by address and size listed in the repo, not from a committed file

#### Scenario: Wrong ROM
- **WHEN** `baserom.gba` has a different md5
- **THEN** the build stops before compiling and names the expected md5
