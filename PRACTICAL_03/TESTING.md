# Test Log

| # | Test | Input | Expected | Actual | Pass? |
|---|------|-------|----------|--------|-------|
| 1 | Explosive direct hit | Explosive, target "2 4", code "DEFCON1" | Missile reaches (2,4), "Target destroyed!" | | |
| 2 | Explosive miss | Explosive, target "5 5", code "DEFCON1" | Missile leaves grid, "Target missed" | | |
| 3 | Nuclear hit on adjacent square | Nuclear, target "3 5", code "DEFCON1" | Hit when missile reaches (2,4) | | |
| 4 | Nuclear miss | Nuclear, target "9 9", code "DEFCON1" | Missile leaves grid, "Target missed" | | |
| 5 | Explosive does not hit adjacent square | Explosive, target "3 5", code "DEFCON1" | Miss (only exact square counts) | | |
| 6 | Target at launch position | Explosive, target "0 0", code "DEFCON1" | Immediate "Target destroyed!" | | |
| 7 | Invalid warhead choice | Enter "7", then "abc", then `"" | Asks again each time, then accepts 1 | | |
| 8 | Target out of range | Enter "15 3", then "-1 2", then "abc", then "2 4" | "Invalid position" each time, then accepts | | |
| 9 | Wrong code then correct code | "WRONG", then "DEFCON1" | Launches on second attempt | | |
| 10 | Three wrong codes | "a", "b", "c" | "Launch aborted", no flight | | |
| 11 | Code is case sensitive | "defcon1" | Rejected as incorrect | | |
| 12 | Play again: yes | Answer "y" after a round | New round starts | | |
| 13 | Play again: no | Answer "n" after a round | "Game over." and program exits | | |

## GDB Debugging Session

**Goal** Confirm the nuclear warhead hits adjacent squares.

1. cd into bin and started GDB: "gdb missiledefence.exe"
2. Set a breakpoint: "b checkHit"
3. Ran the game with warhead 2 (nuclear), target (3, 5);
4. Breakpoint hit at src/main.c:71 with the missile at (0,0).
5. Stepped with "next" and watched the missile move to (1,2), and then (2,4).
6. On the third call, missile at (2,4): "p dx" = 1, "p dy" = 1.
7. "dx" is 1 and "dy" is 1, so the game reported "Target Destroyed!"

**Conclusion:"" 
This test confirms the 3x3 check works as intended and is fit for play.