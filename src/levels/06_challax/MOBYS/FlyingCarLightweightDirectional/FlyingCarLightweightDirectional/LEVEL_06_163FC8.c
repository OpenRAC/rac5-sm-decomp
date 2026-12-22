/* RAC5 role
 * Symbol: func_163FC8
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_105D70 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_163F80 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x163FC8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x163FC8 */
typedef struct {
    int w0;
    void *w4;
    char pad_08[0x2C];
} Ent;

typedef struct {
    char pad_00[4];
    Ent *ents;
    char pad_08[0x34];
    unsigned char count;
} Owner;

extern char D_0020EF20[];
extern char *D_001F654C;
extern unsigned int D_001F6550;
extern void *memset(void *, int, unsigned int);
extern void *func_105D70(int size, int zero, char *file, int line);
extern void func_163F80(char *record, void *resource);

void func_163FC8(Owner *o)
{
    unsigned int i;
    char *p;

    p = func_105D70(o->count * 0xCC, 0, D_0020EF20, 0x9B);
    D_001F654C = p;
    memset(p, 0, o->count * 0xCC);
    D_001F6550 = o->count;
    for (i = 0; i < D_001F6550; i++) {
        func_163F80(D_001F654C + i * 0xCC, o->ents[i].w4);
    }
}
