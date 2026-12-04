/* USA LEVEL_16.REL at 0x1580A0. Initializes the Hookshot behavior and applies the multiplayer slot check.
 * Adapted from the related LEVEL_02_191B78.c implementation in this repository.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link reproduces the 332-byte representative body.
 * Review the first callback slot and integrate the two verified placement bindings.
 */

typedef struct {
    char pad_00[0x14];
    unsigned short count;
} Link;

typedef union {
    unsigned int offset;
    Link *link;
} LinkRef;

typedef struct {
    LinkRef ref;
    char pad_04[0x0C];
    float timer;
    char pad_14[4];
    float radius;
    char pad_1C;
    unsigned char hot;
    unsigned char age;
    unsigned char restrict_slot[3];
} Rec;

typedef struct {
    int w00;
    char pad_04[10];
    unsigned char b0E;
    unsigned char b0F;
    int w10;
    int w14;
    float f18;
} Sub;

typedef struct {
    char pad_00[0x30];
    char pos[0x14];
    char pad_44[2];
    unsigned char b46;
    char pad_47[0x0D];
    Rec *rec;
    Sub *sub;
    char pad_5C[0x10];
    unsigned int color;
    char pad_70[6];
    unsigned char b76;
    unsigned char b77;
} Obj;

typedef struct Pool Pool;

extern int D_001BDBF8;
extern unsigned char *D_001B48A4;
extern Pool D_001DE3F8;
extern int func_106E98(unsigned int value);
extern int func_112A88(int a, int b, int c);
extern void func_086158(Pool *pool, Sub *sub, char *a, char *b, unsigned int flags);

static __inline__ int Rebase(LinkRef *ref)
{
    int ok;

    if (ref->offset == 0) {
        ok = 0;
    } else {
        ref->link = (Link *)(D_001B48A4 + ref->offset);
        ok = 1;
    }
    return ok;
}

int func_1580A0(Obj *o)
{
    Rec *rec = o->rec;
    Sub *sub = o->sub;

    if (D_001BDBF8 == 0) {
        D_001BDBF8 = func_106E98(0x8de63d54u);
    }
    rec->timer = rec->timer * 0.033333335f;
    sub->f18 = rec->radius * rec->radius;
    if (Rebase(&rec->ref) && rec->ref.link->count <= rec->age) {
        rec->age = 0;
    }
    if (func_112A88(rec->restrict_slot[0], rec->restrict_slot[1], rec->restrict_slot[2]))
        return -1;
    sub->w10 = (int)o;
    sub->w14 = 0;
    sub->w00 = 0;
    sub->b0F = 0;
    sub->b0E = 5;
    func_086158(&D_001DE3F8, sub, o->pos, o->pos, 0x1410);
    o->b76 = 0x40;
    o->b77 = 0x80;
    o->b46 = 0;
    if (rec->hot != 0) {
        o->color = 0xFF00FFFF;
    } else {
        o->color = 0xFF00FF00;
    }
    return 1;
}
