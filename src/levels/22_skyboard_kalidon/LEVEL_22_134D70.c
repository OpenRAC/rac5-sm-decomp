/* RAC5 role
 * Symbol: func_134D70
 * Name: EnterObjectMode
 * Kind: descriptive
 * Subsystem: Actors / State
 * Confidence: medium
 * Behavior: Switches an object into mode 0, 1 or 2 and stores the mode in
 *   its byte at 0x45. Mode 0 calls func_136F60. Mode 1 sets flag 8 in the
 *   state record and, unless the second argument is set, starts the sound at
 *   D_002E80B8 when there is one. Mode 2 records whether the linked record is
 *   ready, calls func_136F60 or clears flag 8 accordingly, and then requests
 *   state 3 through func_134CE8.
 * Evidence: The flag word at 0x100 is mirrored into the halfword at 0xF4 in
 *   modes 1 and 2, and func_0733A8 is the positional sound start, called with
 *   the four floats of the sound record. What the three modes stand for in
 *   play is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x134D70; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x134D70 */
extern char *D_002E80B8;

extern void func_136F60(void *o);
extern void func_134CE8(void *o, int a1);
extern void func_0733A8(void *a0, void *a1, int a2, int a3, int t0, int t1, int t2, int t3,
                        float f12, float f13, float f14, float f15);

void func_134D70(char *a0, unsigned char a1, unsigned char a2)
{
    char *a3;
    char *s0;
    char *g;
    unsigned int fl;

    a3 = *(char **)(a0 + 0x54);
    s0 = *(char **)(a0 + 0x58);
    switch (a2) {
    case 0:
        func_136F60(a0);
        break;
    case 1:
        fl = *(unsigned int *)(s0 + 0x100) | 8;
        *(unsigned int *)(s0 + 0x100) = fl;
        *(short *)(s0 + 0xF4) = fl;
        if (a1 == 0) {
            g = D_002E80B8;
            if (g != 0) {
                func_0733A8(a0, g, 0, 0, 0, 0, 0, 1, ((float *)g)[5], ((float *)g)[6], ((float *)g)[7], ((float *)g)[8]);
            }
        }
        break;
    case 2:
        *(unsigned char *)(s0 + 0x106) = (*(int *)a3 != 0 && *(unsigned char *)(*(int *)a3 + 0x16) == 3 && *(int *)(a3 + 4) != 0);
        if (*(unsigned char *)(s0 + 0x106)) {
            func_136F60(a0);
        } else {
            *(unsigned int *)(s0 + 0x100) &= ~8;
        }
        fl = *(unsigned int *)(s0 + 0x100);
        *(short *)(s0 + 0xF4) = fl;
        func_134CE8(a0, 3);
        break;
    }
    *(unsigned char *)(a0 + 0x45) = a2;
}
