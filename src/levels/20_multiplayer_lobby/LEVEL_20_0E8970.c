/* RAC5 role
 * Symbol: func_0E8970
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
 * Evidence: func_0E5970 returns the mode, the counts are the seventh word of
 *   the 28-byte records at D_00202F10, and func_0E7EF0 writes the hint text
 *   and sets the already-announced byte D_0011AA16 read here. What the count
 *   measures is unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E8970; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E8970 */
struct Slot {
    int pad[6];
    int cnt;
};

extern struct Slot D_00202F10[];
extern int D_0011A9F8;
extern unsigned char D_0011AA16;
extern unsigned int func_0E5970(void);
extern void func_0E7EF0(int idx);

int func_0E8970(void)
{
    unsigned int max;
    unsigned int j;
    unsigned int other;

    if (D_0011AA16 != 0 || D_0011A9F8 == -1) {
        return 0;
    }
    if (func_0E5970() == 1) {
        max = 0;
        for (j = 0; j < 2; j++) {
            if (j != D_0011A9F8) {
                if (max < D_00202F10[j].cnt) {
                    max = D_00202F10[j].cnt;
                }
            }
        }
        if (max == 0) {
            if (D_00202F10[D_0011A9F8].cnt < 2) {
                return 0;
            }
        } else {
            if (!(max * 2 < D_00202F10[D_0011A9F8].cnt)) {
                return 0;
            }
        }
        func_0E7EF0(D_0011A9F8);
        return 1;
    }
    if (func_0E5970() == 2) {
        other = D_0011A9F8 == 0;
        if ((D_00202F10[other].cnt == 0 && D_00202F10[D_0011A9F8].cnt >= 2)
            || (D_00202F10[other].cnt != 0 && D_00202F10[other].cnt * 2 < D_00202F10[D_0011A9F8].cnt)) {
            func_0E7EF0(D_0011A9F8);
            return 1;
        }
    }
    return 0;
}
