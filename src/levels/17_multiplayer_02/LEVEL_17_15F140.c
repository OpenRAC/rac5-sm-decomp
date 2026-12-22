/* RAC5 role
 * Symbol: func_15F140
 * Name: ActivatePlayerTurretShot
 * Kind: descriptive
 * Subsystem: Moby / PlayerTurretShot
 * Confidence: high
 * Behavior: Clears the object's counter and two record fields, sets flag
 *   0x20, copies the third axis over the first and rebuilds the third as the
 *   cross product of the first two. Refreshes the global projection record and
 *   returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of PlayerTurretShot.
 *   func_160840 derives projection constants from the record at D_001B1590. A
 *   halfword of D_0023F7C4 is also merged into the word before that record.
 *   The meaning of the packed word is open.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15F140; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x15F140 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} V4;

typedef struct {
    int w0;
    char pad04[0x10 - 4];
    unsigned char b10;
} Rec;

typedef struct {
    V4 r0;
    V4 r1;
    V4 r2;
    char pad30[0x58 - 0x30];
    Rec *rec;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[0x70 - 0x68];
    int w70;
} Obj;

typedef struct Proj Proj;

extern unsigned int D_001B158C[];
extern Proj D_001B1590;
extern unsigned int D_0023F7C4[];
extern void func_160840(Proj *r);

static __inline__ void Copy3(V4 *d, V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Cross(V4 *out, V4 *a, V4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

int func_15F140(Obj *o)
{
    Rec *rec;

    o->w70 = 0;
    D_001B158C[0] = (D_001B158C[0] & 0xF800FFFFu) | (D_0023F7C4[0] << 16);
    rec = o->rec;
    rec->w0 = 0;
    rec->b10 = 0;
    o->flags |= 0x20;
    Copy3(&o->r0, &o->r2);
    Cross(&o->r2, &o->r0, &o->r1);
    func_160840(&D_001B1590);
    return 1;
}
