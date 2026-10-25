## ADDED Requirements

### Requirement: Player behaviour documented for the port
When Mario's movement functions are decompiled, the project SHALL document their constants (speeds, gravity,
jump heights, ladder speeds) with units and source addresses, and his state machine, so mvdk-ps2 can replace its
hand-tuned values.

#### Scenario: Port reads real values
- **WHEN** the player group reaches 100 % matched
- **THEN** `docs/player.md` lists every movement constant with its ROM address and the C function that uses it

### Requirement: Enemy behaviours documented
Each decompiled enemy SHALL have its state machine and constants documented in `docs/enemies.md`.

#### Scenario: One enemy
- **WHEN** an enemy's functions are matched
- **THEN** its entry lists its states, transitions, speeds and timers with source addresses
