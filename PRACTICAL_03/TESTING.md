# Test Log

| # | Test | Input | Expected | Actual | Pass? |
|---|------|-------|----------|--------|-------|
| 1 | Explosive direct hit | Explosive, target "2 4", code "DEFCON1" | Missile reaches (2,4), "Target destroyed!" | Missile Reached (2,4) | PASS |
| 2 | Explosive miss | Explosive, target "5 5", code "DEFCON1" | Missile leaves grid, "Target missed" | Missile Left grid and "Target Missed" printed | PASS |
| 3 | Nuclear hit on adjacent square | Nuclear, target "3 5", code "DEFCON1" | Hit when missile reaches (2,4) | Missile hit when reaching (2,4) | PASS |
| 4 | Nuclear miss | Nuclear, target "9 9", code "DEFCON1" | Missile leaves grid, "Target missed" | Missile Left grid and "Target Missed" printed | PASS |
| 5 | Explosive does not hit adjacent square | Explosive, target "3 5", code "DEFCON1" | Miss (only exact square counts) | Missed passed (3,6) and left the grid, "Target Missed" | PASS |
| 6 | Target at launch position | Explosive, target "0 0", code "DEFCON1" | Immediate "Target destroyed!" | "Target Destroyed" printed immediately | PASS |
| 7 | Invalid warhead choice | Enter "7", then "abc", then "1" | Asks again each time, then accepts 1 | Asked again repeatedly and then accepted 1 | PASS |
| 8 | Target out of range | Enter "15 3", then "-1 2", then "abc", then "2 4" | "Invalid position" each time, then accepts 2 4| printed "invalid position" every time then accepted 2 4 | PASS |
| 9 | Wrong code then correct code | "WRONG", then "DEFCON1" | Launches on second attempt | Launched on Second Attempt | PASS |
| 10 | Three wrong codes | "a", "b", "c" | "Launch aborted", no flight | "Launch Aborted" printed and the missile did not fly | PASS |
| 11 | Code is case sensitive | "defcon1" | Rejected as incorrect | rejected as incorrect | PASS |
| 12 | Play again: yes | Answer "y" after a round | New round starts | New Round Started | PASS |
| 13 | Play again: no | Answer "n" after a round | "Game over." and program exits | "Game Over" printed and the program exited | PASS |

## GDB Debugging Session

**Goal** Confirm the nuclear warhead hits adjacent squares.

1. cd into bin and started GDB: "gdb missiledefence.exe"
2. Set a breakpoint: "b checkHit"
3. Ran the game with warhead 2 (nuclear), target (3, 5);
4. Breakpoint hit at src/main.c:71 with the missile at (0,0).
5. Stepped with "next" and watched the missile move to (1,2), and then (2,4).
6. On the third call, missile at (2,4): "p dx" = 1, "p dy" = 1.
7. "dx" is 1 and "dy" is 1, so the game reported "Target Destroyed!"

**Conclusion:**
This test confirms the 3x3 check works as intended and is fit for play.

## Bugs Found and Fixed

| # | Bug | How it was found | Fix |
|---|-----|------------------|-----|
| 1 | Target prompt looped infinitely when letters were typed in | Typed "abc" at the target prompt | Added "clearInput()" after "scanf" in "acquireTarget" |
| 2 | Warhead menu needed Enter pressed once and then a second time after invalid input | Typed "abc" at the warhead menu | Removed the duplicate cleanup loop, kept "clearInput()" |