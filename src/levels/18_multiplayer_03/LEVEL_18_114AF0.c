/* LEVEL_18:0x114AF0 -- placement copy of LEVEL_16_115D48.c: once the elapsed count since a reference time reaches one of two thresholds, sends a message to both ports and latches the matching flag. */
extern int D_001B97E4;
extern float D_001E09A0;
extern unsigned char D_001B97F4;
extern unsigned char D_001B97F5;
extern char D_001D0ED8[];
extern char D_001D0EF0[];

extern void func_0A6F20(int index, int previous, int id);

void func_114AF0(void)
{
    unsigned int d;
    int i;

    d = D_001B97E4 - (int)D_001E09A0;
    if (D_001B97F5 == 0 && d < 0x1E) {
        for (i = 0; i < 2; i++) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 57 words differ */
                func_0A6F20(i, (int)D_001D0ED8, 0x67A);
            } while (0);
        }
        D_001B97F5 = 1;
        return;
    }
    if (D_001B97F4 == 0 && d < 10) {
        for (i = 0; i < 2; i++) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 57 words differ */
                func_0A6F20(i, (int)D_001D0EF0, 0x67B);
            } while (0);
        }
        D_001B97F4 = 1;
    }
}

/* RAC5 role
 * Symbol: func_114AF0
 * Name: AnnounceTimeLeft
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: high
 * Behavior: Announces that the match time runs out. When fewer than 30
 *   seconds are left, both players hear and read the 30 seconds message;
 *   when fewer than 10 are left, they get the 10 seconds message. A flag
 *   for each message keeps it from coming twice.
 * Evidence: D_001D0ED8 and D_001D0EF0 are mp11_30_remaining and
 *   mp12_10_remaining. D_001B97E4 is the time limit and D_001E09A0 the
 *   clock that the match rules at LEVEL_16:0x114F00 compare before they end
 *   the match. func_0A6F20 plays a voice file and shows a text on the hint
 *   line of a player. Without a time limit the unsigned difference is too
 *   large for either message.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x114AF0; 5 complete USA placements
 *   share this behavior
 */
