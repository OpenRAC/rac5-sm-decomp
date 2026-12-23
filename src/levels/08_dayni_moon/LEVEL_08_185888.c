/* RAC5 role
 * Symbol: func_185888
 * Name: EnemyElectroTorso::activate
 * Kind: recovered
 * Subsystem: Enemies / Electro torso
 * Confidence: high
 * Behavior: Activates the electro torso of a robot. It clears the record and
 *   resolves the stored offset of the legs; without legs, or for a kind of 3
 *   and more, it returns 0. Otherwise it creates its beam handles, resets the
 *   helper records, starts animation 0, attaches itself to the legs, takes the
 *   next part number of the legs and installs the draw and the pose handler.
 *   It sets a value to 20, writes 2 into a four-bit field of the flags and
 *   returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of EnemyElectroTorso. func_1F9D08 enters the object in
 *   the part list of the legs with the handler table D_003E5B60, func_186030
 *   draws the health bar, the trail and the glow, func_185FE0 updates the
 *   wobble and func_2089D0 creates the handles. The meaning of the value 20 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x185888; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x185888 */
typedef struct {
    char pad[0x44];
} Obj07CC28;

typedef struct {
    char pad_00[0x58];
    char *f_58;
} Outer;

typedef struct {
    char pad_00[0x64];
    int f_64;
} Target;

typedef void (*Hook)(Target *a0, int a1);

typedef struct Link {
    int entry;
    int count;
} Link;

typedef struct Owner {
    char pad_00[0xDC];
    void (*cb_a)(void *object);
    void (*cb_b)(void *actor);
} Owner;

typedef struct Obj {
    char pad_00[0x48];
    Owner *owner;
    char pad_4C[0x54 - 0x4C];
    Link *link;
    char *data;
    char pad_5C[0x78 - 0x5C];
    unsigned int flags;
} Obj;

typedef struct Data {
    char pad_00[0xD1];
    unsigned char bD1;
    char pad_D2[0xE0 - 0xD2];
    char block_a[0xEC - 0xE0];
    int wEC;
    int wF0;
    int wF4;
    char block_b[0x154 - 0xF8];
    float f154;
    unsigned int w158;
} Data;

extern char *D_0024FC54;
extern char D_0026BAB8[];
extern char D_003E5B60[];
extern void *memset(void *, int, unsigned int);
extern void func_186030(void *object);
extern void func_185FE0(void *actor);
extern void func_2089D0(char *d);
extern void func_21AEA0(char *object);
extern void func_20F168(char *record);
extern float func_084B98(Obj07CC28 *o, unsigned int idx);
extern void func_1F9D08(Outer *a0, Target *a1, Hook *a2, int a3);

static __inline__ int Reloc(int *slot)
{
    int off;
    char *e;

    off = *slot;
    if (off == 0) {
        return 0;
    }
    e = D_0024FC54 + off;
    if (*(int *)(e + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)e;
    return 1;
}

static __inline__ void Zero3(int *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}

int func_185888(Obj *o)
{
    Data *d;
    Link *link;
    unsigned char *counter;
    unsigned int old;

    d = (Data *)o->data;
    memset(d, 0, 0x160);
    link = o->link;
    if (!Reloc(&link->entry)) {
        return 0;
    }
    if (!(link->count < 3)) {
        return 0;
    }
    ((void (*)(char *, Obj *, char *))func_2089D0)((char *)d, o, D_0026BAB8);
    func_21AEA0((char *)d + 0xE0);
    Zero3(&d->wEC);
    func_20F168((char *)d + 0xF8);
    d->bD1 = 0;
    func_084B98((Obj07CC28 *)o, 0);
    func_1F9D08((Outer *)link->entry, (Target *)o, (Hook *)D_003E5B60, 0);
    counter = (unsigned char *)(((Outer *)link->entry)->f_58 + 0x4A);
    old = *counter;
    *counter = old + 1;
    d->w158 = old;
    o->owner->cb_a = func_186030;
    o->owner->cb_b = func_185FE0;
    d->f154 = 20.0f;
    o->flags = (o->flags & 0xFFF0FFFF) | 0x20000;
    return 1;
}
