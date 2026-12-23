/* RAC5 role
 * Symbol: func_080640
 * Name: AddSparkleEffect
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Starts the sparkle effect on an object. It clears the table of
 *   the effect at the first use, takes the first free of 16 entries and stores
 *   the object, two arguments and the current update callback of the object,
 *   and then installs the callback of the effect. Nothing happens when all
 *   entries are taken.
 * Evidence: func_0805E0 clears the table D_00289530, D_0023EFAC counts its
 *   entries, and func_0807F0 is the callback that draws sparkles along the
 *   bones of the object. LEVEL_01:0x078F00 returns the stored callback.
 *   LEVEL_01:0x042078, the state function of the player, starts the effect.
 *   The meaning of the two arguments is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x080640; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x080640 */
extern unsigned char D_0023EFB4;
extern int D_0023EFAC;
extern void func_0805E0(void);
extern void func_0807F0(void *object);

typedef struct {
    int f0;
    int f1;
    int f2;
    int f3;
} Slot;

extern Slot D_00289530[];

void func_080640(int param_1, int param_2, int param_3)
{
    unsigned int i;
    Slot *p;

    if (D_0023EFB4 == 0)
        func_0805E0();
    if (D_0023EFAC == 0x10)
        return;
    p = D_00289530;
    i = 0;
    do {
        i++;
        if (p->f0 == 0) {
            p->f2 = param_2;
            p->f0 = param_1;
            p->f1 = *(int *)(*(int *)(param_1 + 0x48) + 0xDC);
            p->f3 = param_3;
            *(int *)(*(int *)(param_1 + 0x48) + 0xDC) = (int)func_0807F0;
            D_0023EFAC++;
            return;
        }
        p++;
    } while (i < 0x10);
}
