/* USA LEVEL_17.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_150228.c
   (LEVEL_16.REL 0x150228), placed at 0x149300..+176. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern void func_037A88(int a0, char *a1);
extern void func_116C28(int a0);
extern void func_0A7488(int a0, char *a1, int a2);
extern char D_001C6790[];
extern char D_001C6778[];

void func_150228(char *a0, int a1)
{
    int *s2 = *(int **)(a0 + 0x58);
    int i;

    if (a1 != 0) {
        func_037A88(a1, a0);
        *s2 = a1;
        a0[0x45] = 1;
        func_116C28(a1);
    }

    for (i = 0; i < 2; i++) {
        if (s2[1] != 0) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 11 of 44 words differ */ func_0A7488(i, D_001C6778, 0x69A); } while (0);
        } else {
            func_0A7488(i, D_001C6790, 0x699);
        }
    }
}

/* RAC5 role
 * Symbol: func_150228
 * Name: TakeFlag
 * Kind: descriptive
 * Subsystem: Multiplayer / Capture the flag
 * Confidence: high
 * Behavior: Gives a flag to a player: it stores the flag in the player and
 *   the player in the flag, sets the flag to state 1, carried, and raises
 *   the count of flags taken by this player. Then both players hear and
 *   read that the blue or the red flag was taken, depending on the team of
 *   the flag. Without a player only the messages are sent.
 * Evidence: The strings are mp57_blue_flag_captured and
 *   mp56_red_flag_captured. LEVEL_16:0x150010 calls this function when a
 *   player of another team is within 1.6 units of the flag. func_037A88
 *   stores the carried object at 0x5E4 of the player, func_116C28 raises a
 *   counter of the player, and func_0A7488 plays a voice file and shows a
 *   text on the hint line of a player.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x149300; 4 complete USA placements
 *   share this behavior
 */
