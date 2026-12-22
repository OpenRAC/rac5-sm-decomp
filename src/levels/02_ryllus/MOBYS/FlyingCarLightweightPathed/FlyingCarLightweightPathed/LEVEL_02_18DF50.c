/* RAC5 role
 * Symbol: func_18DF50
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_115AE8 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_18DF08 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18DF50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x18DF50 */
extern void *memset(void *p, int c, unsigned long n);

typedef struct {
    char pad00[4];
    char *tab;
    char pad08[0x34];
    unsigned char count;
} Obj;

extern char *D_0021CB3C;
extern unsigned int D_0021CB40;
extern char D_00238E38[];

extern void *func_115AE8(int size, int a, char *file, int line);
extern void func_18DF08(char *record, void *resource);

void func_18DF50(Obj *o)
{
    unsigned int i;

    D_0021CB3C = func_115AE8(o->count * 0xCC, 0, D_00238E38, 0xA0);
    memset(D_0021CB3C, 0, o->count * 0xCC);
    D_0021CB40 = o->count;
    for (i = 0; i < D_0021CB40; i++) {
        func_18DF08(D_0021CB3C + i * 0xCC, *(void **)(o->tab + i * 0x34 + 4));
    }
}
