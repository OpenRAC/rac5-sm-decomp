/* RAC5 role
 * Symbol: func_078DB8
 * Name: AddSparkleEffect
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Starts the sparkle effect on an object. It clears the table of
 *   the effect at the first use, takes the first free of 16 entries and stores
 *   the object, two arguments and the current update callback of the object,
 *   and then installs the callback of the effect. Nothing happens when all
 *   entries are taken.
 * Evidence: func_078D58 clears the table D_0023A2A0, D_001F60EC counts its
 *   entries, and func_078F68 is the callback that draws sparkles along the
 *   bones of the object. LEVEL_01:0x078F00 returns the stored callback.
 *   LEVEL_01:0x042078, the state function of the player, starts the effect.
 *   The meaning of the two arguments is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x078DB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x078DB8 */
extern unsigned char D_001F60F4;
extern int D_001F60EC;
extern void func_078D58(void);
extern void func_078F68(void *object);

typedef struct {
    int f0;
    int f1;
    int f2;
    int f3;
} Slot;

extern Slot D_0023A2A0[];

void func_078DB8(int param_1, int param_2, int param_3)
{
    unsigned int i;
    Slot *p;

    if (D_001F60F4 == 0)
        func_078D58();
    if (D_001F60EC == 0x10)
        return;
    p = D_0023A2A0;
    i = 0;
    do {
        i++;
        if (p->f0 == 0) {
            p->f2 = param_2;
            p->f0 = param_1;
            p->f1 = *(int *)(*(int *)(param_1 + 0x48) + 0xDC);
            p->f3 = param_3;
            *(int *)(*(int *)(param_1 + 0x48) + 0xDC) = (int)func_078F68;
            D_001F60EC++;
            return;
        }
        p++;
    } while (i < 0x10);
}
