/* LEVEL_20:0x0E8648 -- placement copy of LEVEL_16_115D48.c: once the elapsed count since a reference time reaches one of two thresholds, sends a message to both ports and latches the matching flag. */
extern int D_0011AA04;
extern float D_00137FA0;
extern unsigned char D_0011AA14;
extern unsigned char D_0011AA15;
extern char D_001309C8[];
extern char D_001309E0[];

extern void func_092498(int index, int previous, int id);

void func_0E8648(void)
{
    unsigned int d;
    int i;

    d = D_0011AA04 - (int)D_00137FA0;
    if (D_0011AA15 == 0 && d < 0x1E) {
        for (i = 0; i < 2; i++) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 57 words differ */
                func_092498(i, (int)D_001309C8, 0x67A);
            } while (0);
        }
        D_0011AA15 = 1;
        return;
    }
    if (D_0011AA14 == 0 && d < 10) {
        for (i = 0; i < 2; i++) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 57 words differ */
                func_092498(i, (int)D_001309E0, 0x67B);
            } while (0);
        }
        D_0011AA14 = 1;
    }
}

/* RAC5 role
 * Symbol: func_0E8648
 * Name: AnnounceTimeLeft
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: high
 * Behavior: Announces that the match time runs out. When fewer than 30
 *   seconds are left, both players hear and read the 30 seconds message;
 *   when fewer than 10 are left, they get the 10 seconds message. A flag
 *   for each message keeps it from coming twice.
 * Evidence: D_001309C8 and D_001309E0 are mp11_30_remaining and
 *   mp12_10_remaining. D_0011AA04 is the time limit and D_00137FA0 the
 *   clock that the match rules at LEVEL_16:0x114F00 compare before they end
 *   the match. func_092498 plays a voice file and shows a text on the hint
 *   line of a player. Without a time limit the unsigned difference is too
 *   large for either message.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E8648; 5 complete USA placements
 *   share this behavior
 */
