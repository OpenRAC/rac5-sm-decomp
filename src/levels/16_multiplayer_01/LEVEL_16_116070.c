/* RAC5 role
 * Symbol: func_116070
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
 * Evidence: func_112E00 returns the mode, the counts are the seventh word of
 *   the 28-byte records at D_002DF9B8, and func_1155F0 writes the hint text
 *   and sets the already-announced byte D_001B8376 read here. What the count
 *   measures is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x116070; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x116070 */
struct Slot {
    int pad[6];
    int cnt;
};

extern struct Slot D_002DF9B8[];
extern int D_001B8358;
extern unsigned char D_001B8376;
extern unsigned int func_112E00(void);
extern void func_1155F0(int idx);

int func_116070(void)
{
    unsigned int max;
    unsigned int j;
    unsigned int other;

    if (D_001B8376 != 0 || D_001B8358 == -1) {
        return 0;
    }
    if (func_112E00() == 1) {
        max = 0;
        for (j = 0; j < 2; j++) {
            if (j != D_001B8358) {
                if (max < D_002DF9B8[j].cnt) {
                    max = D_002DF9B8[j].cnt;
                }
            }
        }
        if (max == 0) {
            if (D_002DF9B8[D_001B8358].cnt < 2) {
                return 0;
            }
        } else {
            if (!(max * 2 < D_002DF9B8[D_001B8358].cnt)) {
                return 0;
            }
        }
        func_1155F0(D_001B8358);
        return 1;
    }
    if (func_112E00() == 2) {
        other = D_001B8358 == 0;
        if ((D_002DF9B8[other].cnt == 0 && D_002DF9B8[D_001B8358].cnt >= 2)
            || (D_002DF9B8[other].cnt != 0 && D_002DF9B8[other].cnt * 2 < D_002DF9B8[D_001B8358].cnt)) {
            func_1155F0(D_001B8358);
            return 1;
        }
    }
    return 0;
}
