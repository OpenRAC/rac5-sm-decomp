/* RAC5 role
 * Symbol: func_1A14F8
 * Name: Lvl07Tower::level_setup
 * Kind: recovered
 * Subsystem: Dreamtime / Tower
 * Confidence: high
 * Behavior: Prepares the towers at the start of the level. It looks up the
 *   particle group of the shots and two sounds, and gives each loaded sound a
 *   range of 100000 in both distance fields.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of Lvl07Tower. func_105380 returns the number of a
 *   particle group and func_12D068 finds a sound by its key. That the two
 *   fields are distances is inferred from their size.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A14F8; one complete USA placement
 */

/* LEVEL_07.REL:0x1A14F8 */
typedef struct Rec {
    char pad_00[0x18];
    float a;
    float b;
} Rec;

typedef struct Holder {
    Rec *first;
} Holder;

typedef struct Holder2 {
    Rec *second;
} Holder2;

extern unsigned int D_002AD750;
extern int D_0021D0BC;
extern Holder D_0021D0F8;
extern Holder2 D_0021D0FC;
extern int func_105380(unsigned int);
extern struct GDE_Sound *func_12D068(unsigned int value);

void func_1A14F8(void)
{
    int *slot = &D_0021D0BC;

    *slot = func_105380((D_002AD750 << 16) | 0xA00070D9u);
    D_0021D0F8.first = (Rec *)((int)func_12D068(0x4EC03E70u));
    if (D_0021D0F8.first != 0) {
        D_0021D0F8.first->b = 100000.0f;
        D_0021D0F8.first->a = 100000.0f;
    }
    D_0021D0FC.second = (Rec *)((int)func_12D068(0x9075D047u));
    if (D_0021D0FC.second != 0) {
        D_0021D0FC.second->b = 100000.0f;
        D_0021D0FC.second->a = 100000.0f;
    }
}
