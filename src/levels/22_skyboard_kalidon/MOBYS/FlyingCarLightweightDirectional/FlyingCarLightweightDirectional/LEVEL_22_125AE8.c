/* RAC5 role
 * Symbol: func_125AE8
 * Name: CreateFlyingCarTable
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Allocates and clears one slot of 0xCC bytes for every model of
 *   an object class, keeps the table and its count in two globals, and
 *   prepares each slot with the resource of its model.
 * Evidence: func_0EB508 allocates the table with the name of a source file,
 *   whose folder is a FlyingCarLightweight class, and func_125AA0 sets up one
 *   slot. The models are the 0x34-byte entries of the class record with their
 *   count at 0x3C.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x125AE8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x125AE8 */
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

extern char D_0017A3D0[];
extern char *D_0016668C;
extern unsigned int D_00166690;
extern void *memset(void *, int, unsigned int);
extern void *func_0EB508(int size, int zero, char *file, int line);
extern void func_125AA0(char *record, void *resource);

void func_125AE8(Owner *o)
{
    unsigned int i;
    char *p;

    p = func_0EB508(o->count * 0xCC, 0, D_0017A3D0, 0x9B);
    D_0016668C = p;
    memset(p, 0, o->count * 0xCC);
    D_00166690 = o->count;
    for (i = 0; i < D_00166690; i++) {
        func_125AA0(D_0016668C + i * 0xCC, o->ents[i].w4);
    }
}
