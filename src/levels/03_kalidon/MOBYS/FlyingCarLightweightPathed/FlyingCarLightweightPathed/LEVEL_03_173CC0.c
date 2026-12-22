/* RAC5 role
 * Symbol: func_173CC0
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_10D468 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_173C78 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x173CC0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x173CC0 */
extern void *memset(void *p, int c, unsigned long n);

typedef struct {
    char pad00[4];
    char *tab;
    char pad08[0x34];
    unsigned char count;
} Obj;

extern char *D_00220074;
extern unsigned int D_00220078;
extern char D_0023AAA8[];

extern void *func_10D468(int size, int a, char *file, int line);
extern void func_173C78(char *record, void *resource);

void func_173CC0(Obj *o)
{
    unsigned int i;

    D_00220074 = func_10D468(o->count * 0xCC, 0, D_0023AAA8, 0xA0);
    memset(D_00220074, 0, o->count * 0xCC);
    D_00220078 = o->count;
    for (i = 0; i < D_00220078; i++) {
        func_173C78(D_00220074 + i * 0xCC, *(void **)(o->tab + i * 0x34 + 4));
    }
}
