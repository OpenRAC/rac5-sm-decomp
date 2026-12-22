/* RAC5 role
 * Symbol: func_1157D0
 * Name: AnnounceDominantLead
 * Kind: inferred
 * Subsystem: Multiplayer / Lead announcement
 * Confidence: medium
 * Behavior: Does nothing and returns 0 when an announcement was already made
 *   or no side is selected. Otherwise, depending on the match mode, it
 *   compares the count of the selected side with the best count of the other
 *   side and calls the announcement function when the selected side has at
 *   least two against zero or more than double the other. Returns 1 when it
 *   announced.
 * Evidence: func_112590 returns the mode, the counts are the seventh word of
 *   the 28-byte records at D_002D0CB8, and func_114D50 writes the hint text
 *   and sets the already-announced byte D_001AB96E read here. What the count
 *   measures is unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1157D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1157D0 */
struct Slot {
    int pad[6];
    int cnt;
};

extern struct Slot D_002D0CB8[];
extern int D_001AB950;
extern unsigned char D_001AB96E;
extern unsigned int func_112590(void);
extern void func_114D50(int idx);

int func_1157D0(void)
{
    unsigned int max;
    unsigned int j;
    unsigned int other;

    if (D_001AB96E != 0 || D_001AB950 == -1) {
        return 0;
    }
    if (func_112590() == 1) {
        max = 0;
        for (j = 0; j < 2; j++) {
            if (j != D_001AB950) {
                if (max < D_002D0CB8[j].cnt) {
                    max = D_002D0CB8[j].cnt;
                }
            }
        }
        if (max == 0) {
            if (D_002D0CB8[D_001AB950].cnt < 2) {
                return 0;
            }
        } else {
            if (!(max * 2 < D_002D0CB8[D_001AB950].cnt)) {
                return 0;
            }
        }
        func_114D50(D_001AB950);
        return 1;
    }
    if (func_112590() == 2) {
        other = D_001AB950 == 0;
        if ((D_002D0CB8[other].cnt == 0 && D_002D0CB8[D_001AB950].cnt >= 2)
            || (D_002D0CB8[other].cnt != 0 && D_002D0CB8[other].cnt * 2 < D_002D0CB8[D_001AB950].cnt)) {
            func_114D50(D_001AB950);
            return 1;
        }
    }
    return 0;
}
