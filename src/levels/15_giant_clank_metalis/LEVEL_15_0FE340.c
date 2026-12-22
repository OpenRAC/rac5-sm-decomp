/* RAC5 role
 * Symbol: func_0FE340
 * Name: PrepareGiantClankEffectTables
 * Kind: descriptive
 * Subsystem: Giant Clank / Effect tables
 * Confidence: medium
 * Behavior: Prepares several fixed tables of settings once. It derives the
 *   working values of three emitter settings and of two effect records with a
 *   nested settings block, binds two objects to their settings, and refreshes
 *   and binds one further object. It takes no input and returns nothing.
 * Evidence: func_1203D8 and func_0FCA58 store the settings pointer in an
 *   object and derive reciprocals and products from it, func_0FC878 inserts
 *   texture values into the settings at D_0015BD34, and func_0CD0B0 turns a
 *   duration and a packed color into a reciprocal and float channels. What the
 *   objects at D_002ECDD8 and D_002ECE98 show on screen is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FE340, LEVEL_21.REL + 0x0FE340; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FE340 */
typedef struct {
    int f0;
    char f4[0x64];
} A;
typedef struct {
    char pad0[0x64];
    char f64[0x4C];
} B;
typedef struct {
    char b[0x60];
} D;
typedef struct {
    char b[0x80];
} E;
typedef struct {
    char b[0x154];
} H;
extern A D_0015BAAC[3];
extern B D_0015BBCC[2];
extern D D_002ECDD8[2];
extern E D_0016F840[2];
extern D D_002ECE98[1];
extern H D_0015BD34[1];
extern void func_0CD0B0(void *p);
extern void func_123E20(void *p);
extern void func_1203D8(void *d, void *e);
extern void func_0FC878(void *p);
extern void func_0FCA58(void *d, void *h);

void func_0FE340(void)
{
    unsigned int i;
    unsigned int j;
    unsigned int k;
    A *a;
    B *b;
    char *list;

    for (j = 0; j < 3; j++) {
        a = &D_0015BAAC[j];
        func_0CD0B0(a->f4);
    }
    for (k = 0; k < 2; k++) {
        b = &D_0015BBCC[k];
        list = b->f64;
        func_123E20(b);
        func_0CD0B0(list);
    }
    for (i = 0; i < 2; i++)
        func_1203D8(&D_002ECDD8[i], &D_0016F840[i]);
    for (i = 0; i < 1; i++) {
        func_0FC878(&D_0015BD34[i]);
        func_0FCA58(&D_002ECE98[i], &D_0015BD34[i]);
    }
}
