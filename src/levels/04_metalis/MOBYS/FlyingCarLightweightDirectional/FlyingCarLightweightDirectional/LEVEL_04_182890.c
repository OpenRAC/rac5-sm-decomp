/* RAC5 role
 * Symbol: func_182890
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_11AD08 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_182848 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x182890; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x182890 */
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

extern char D_0023B0E8[];
extern char *D_002211CC;
extern unsigned int D_002211D0;
extern void *memset(void *, int, unsigned int);
extern void *func_11AD08(int size, int zero, char *file, int line);
extern void func_182848(char *record, void *resource);

void func_182890(Owner *o)
{
    unsigned int i;
    char *p;

    p = func_11AD08(o->count * 0xCC, 0, D_0023B0E8, 0x9B);
    D_002211CC = p;
    memset(p, 0, o->count * 0xCC);
    D_002211D0 = o->count;
    for (i = 0; i < D_002211D0; i++) {
        func_182848(D_002211CC + i * 0xCC, o->ents[i].w4);
    }
}
