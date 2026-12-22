/* RAC5 role
 * Symbol: func_1776C0
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_10F7A0 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_177678 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1776C0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1776C0 */
extern void *memset(void *p, int c, unsigned long n);

typedef struct {
    char pad00[4];
    char *tab;
    char pad08[0x34];
    unsigned char count;
} Obj;

extern char *D_002079CC;
extern unsigned int D_002079D0;
extern char D_002219C0[];

extern void *func_10F7A0(int size, int a, char *file, int line);
extern void func_177678(char *record, void *resource);

void func_1776C0(Obj *o)
{
    unsigned int i;

    D_002079CC = func_10F7A0(o->count * 0xCC, 0, D_002219C0, 0xA0);
    memset(D_002079CC, 0, o->count * 0xCC);
    D_002079D0 = o->count;
    for (i = 0; i < D_002079D0; i++) {
        func_177678(D_002079CC + i * 0xCC, *(void **)(o->tab + i * 0x34 + 4));
    }
}
