/* RAC5 role
 * Symbol: func_1566A0
 * Name: SetupMootatorResources
 * Kind: descriptive
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Packs two entries of a global table into the high halves of two
 *   words, then creates four handles from other entries combined with fixed
 *   tags and one from a fixed hash, and stores all results in globals.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of Mootator. func_17D1D0
 *   submits an effect record for its packed key. The results of func_17EAB8
 *   and func_17D170 are stored here although their accepted sources declare
 *   void. The packed tags still need a format description.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1566A0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1566A0 */
extern unsigned int D_0023F540[];
extern unsigned int D_001B138C;
extern unsigned int D_001B1394;
extern int D_001B1390;
extern void *D_001B1388;
extern void *D_001B1398;
extern void *D_001B139C;
extern void *D_001B1384;
extern int D_001B13A0;

extern void func_17EAB8(int a, int b, int c, int d, int e, int f);
extern void func_17D170(unsigned int value);
extern void func_17D1D0(unsigned int value);
extern int func_106410(unsigned int value);

void func_1566A0(void)
{
    D_001B1394 = (D_001B1394 & 0xF800FFFFu) | (D_0023F540[47] << 16);
    D_001B138C = (D_001B138C & 0xF800FFFFu) | (D_0023F540[37] << 16);
    D_001B1390 = ((int (*)(int a, int b, int c, int d, int e, int f))func_17EAB8)(0xB, D_0023F540[13], 0, 0, 1, 1);
    D_001B1388 = (void *)((int (*)(unsigned int value))func_17D170)((D_0023F540[79] << 16) | 0x80005041u);
    D_001B1398 = (void *)((int (*)(unsigned int value))func_17D1D0)((D_0023F540[77] << 16) | 0x80005041u);
    D_001B139C = (void *)((int (*)(unsigned int value))func_17D1D0)((D_0023F540[78] << 16) | 0x80005041u);
    D_001B1384 = (void *)((int (*)(unsigned int value))func_17D1D0)((D_0023F540[76] << 16) | 0x80003044u);
    D_001B13A0 = func_106410(0x71EE0217u);
}
