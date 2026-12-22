/* RAC5 role
 * Symbol: func_127E10
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_0EB508 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_127DC8 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x127E10; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x127E10 */
extern void *memset(void *p, int c, unsigned long n);

typedef struct {
    char pad00[4];
    char *tab;
    char pad08[0x34];
    unsigned char count;
} Obj;

extern char *D_001666AC;
extern unsigned int D_001666B0;
extern char D_0017A948[];

extern void *func_0EB508(int size, int a, char *file, int line);
extern void func_127DC8(char *record, void *resource);

void func_127E10(Obj *o)
{
    unsigned int i;

    D_001666AC = func_0EB508(o->count * 0xCC, 0, D_0017A948, 0xA0);
    memset(D_001666AC, 0, o->count * 0xCC);
    D_001666B0 = o->count;
    for (i = 0; i < D_001666B0; i++) {
        func_127DC8(D_001666AC + i * 0xCC, *(void **)(o->tab + i * 0x34 + 4));
    }
}
