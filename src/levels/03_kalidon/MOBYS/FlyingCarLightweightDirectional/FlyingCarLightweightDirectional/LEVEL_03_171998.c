/* RAC5 role
 * Symbol: func_171998
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_10D468 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_171950 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x171998; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x171998 */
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

extern char D_0023A530[];
extern char *D_00220054;
extern unsigned int D_00220058;
extern void *memset(void *, int, unsigned int);
extern void *func_10D468(int size, int zero, char *file, int line);
extern void func_171950(char *record, void *resource);

void func_171998(Owner *o)
{
    unsigned int i;
    char *p;

    p = func_10D468(o->count * 0xCC, 0, D_0023A530, 0x9B);
    D_00220054 = p;
    memset(p, 0, o->count * 0xCC);
    D_00220058 = o->count;
    for (i = 0; i < D_00220058; i++) {
        func_171950(D_00220054 + i * 0xCC, o->ents[i].w4);
    }
}
