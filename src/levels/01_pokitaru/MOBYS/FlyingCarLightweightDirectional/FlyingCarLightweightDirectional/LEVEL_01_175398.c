/* RAC5 role
 * Symbol: func_175398
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_10F7A0 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_175350 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x175398; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x175398 */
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

extern char D_00221448[];
extern char *D_002079AC;
extern unsigned int D_002079B0;
extern void *memset(void *, int, unsigned int);
extern void *func_10F7A0(int size, int zero, char *file, int line);
extern void func_175350(char *record, void *resource);

void func_175398(Owner *o)
{
    unsigned int i;
    char *p;

    p = func_10F7A0(o->count * 0xCC, 0, D_00221448, 0x9B);
    D_002079AC = p;
    memset(p, 0, o->count * 0xCC);
    D_002079B0 = o->count;
    for (i = 0; i < D_002079B0; i++) {
        func_175350(D_002079AC + i * 0xCC, o->ents[i].w4);
    }
}
