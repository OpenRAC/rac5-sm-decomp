/* RAC5 role
 * Symbol: func_158EE0
 * Name: SetCaptureState
 * Kind: inferred
 * Subsystem: Multiplayer / Level controller
 * Confidence: medium
 * Behavior: Changes the state of a control object. State 0 clears its
 *   counter. State 4 shuts down the running effect, shows one of two messages
 *   depending on whether the event player is the local one, gives points to
 *   that player and starts a follow-up. The new state is stored in every case.
 * Evidence: func_113490 returns a player record, func_10F9D0 a text and
 *   func_115AC8 the name of a player, and func_0A78A8 shows the message for 90
 *   frames. That func_115CD8 counts a score is an inference.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x158EE0; one complete USA placement
 */

/* LEVEL_19.REL:0x158EE0 */
extern char D_002E5758[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void *func_113490(int index);
extern void func_06F9A8(int h, int f);
extern char *func_10F9D0(int id);
extern char *func_115AC8(int t);
extern void func_0A78A8(int slot, char *text, int a, int b);
extern void func_115CD8(int t);
extern void func_115BB0(int a, int b, int c, int d);

void func_158EE0(char *o, unsigned char st)
{
    char *ply;
    char *ctl;

    ctl = *(char **)(o + 0x58);
    ply = func_113490(*(int *)(*(char **)(o + 0x54) + 0x10));
    switch (st) {
    case 0:
        *(int *)(ctl + 4) = 0;
        break;
    case 4:
        if (*(int *)ctl != 0) {
            func_06F9A8(*(int *)ctl, 1);
            *(int *)ctl = 0;
        }
        if (*(int *)(ctl + 8) == *(int *)(ply + 0xFC)) {
            sprintf(D_002E5758, func_10F9D0(0x28B), func_115AC8(*(int *)(ctl + 8)));
            func_0A78A8(*(int *)(ply + 0xF4) - 1, D_002E5758, 0, 0x5A);
        } else {
            sprintf(D_002E5758, func_10F9D0(0x28C), func_115AC8(*(int *)(ctl + 8)));
            func_0A78A8(*(int *)(ply + 0xF4) - 1, D_002E5758, 0, 0x5A);
        }
        func_115CD8(*(int *)(ctl + 8));
        func_115BB0(1, 0, 0x5A, 0);
        break;
    }
    *(unsigned char *)(o + 0x45) = st;
}
