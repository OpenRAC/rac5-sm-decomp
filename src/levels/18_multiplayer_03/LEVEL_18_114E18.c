/* RAC5 role
 * Symbol: func_114E18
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
 * Evidence: func_111BB8 returns the mode, the counts are the seventh word of
 *   the 28-byte records at D_002DFD38, and func_114398 writes the hint text
 *   and sets the already-announced byte D_001B97F6 read here. What the count
 *   measures is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x114E18; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x114E18 */
struct Slot {
    int pad[6];
    int cnt;
};

extern struct Slot D_002DFD38[];
extern int D_001B97D8;
extern unsigned char D_001B97F6;
extern unsigned int func_111BB8(void);
extern void func_114398(int idx);

int func_114E18(void)
{
    unsigned int max;
    unsigned int j;
    unsigned int other;

    if (D_001B97F6 != 0 || D_001B97D8 == -1) {
        return 0;
    }
    if (func_111BB8() == 1) {
        max = 0;
        for (j = 0; j < 2; j++) {
            if (j != D_001B97D8) {
                if (max < D_002DFD38[j].cnt) {
                    max = D_002DFD38[j].cnt;
                }
            }
        }
        if (max == 0) {
            if (D_002DFD38[D_001B97D8].cnt < 2) {
                return 0;
            }
        } else {
            if (!(max * 2 < D_002DFD38[D_001B97D8].cnt)) {
                return 0;
            }
        }
        func_114398(D_001B97D8);
        return 1;
    }
    if (func_111BB8() == 2) {
        other = D_001B97D8 == 0;
        if ((D_002DFD38[other].cnt == 0 && D_002DFD38[D_001B97D8].cnt >= 2)
            || (D_002DFD38[other].cnt != 0 && D_002DFD38[other].cnt * 2 < D_002DFD38[D_001B97D8].cnt)) {
            func_114398(D_001B97D8);
            return 1;
        }
    }
    return 0;
}
