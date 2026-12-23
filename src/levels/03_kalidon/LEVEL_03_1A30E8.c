/* RAC5 role
 * Symbol: func_1A30E8
 * Name: MungoDrone_Activate
 * Kind: descriptive
 * Subsystem: Enemies / Mungo drone
 * Confidence: medium
 * Behavior: Activates a drone. Resolves its path record with func_02F6C0,
 *   sets three object flags and a packed state field, installs func_1A5BF0 in
 *   the callback record of the object, clears the 24-byte state record, links
 *   it to the object and sets its proxy kind to 2. Always returns 1.
 * Evidence: The class table names this function MungoDrone::activate.
 *   func_02F6C0 turns the stored offsets of a path record into addresses; its
 *   result is not used here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A30E8; one complete USA placement
 */

/* LEVEL_03.REL:0x1A30E8 */
extern void *memset(void *p, int c, unsigned int n);

typedef struct {
    char pad0[0xDC];
    void *handler;
} Owner;

typedef struct {
    unsigned int w0;
    char pad4[0xA];
    unsigned char b0E;
    char pad0F;
    void *back;
    unsigned int w14;
} Sub;

typedef struct {
    char pad0[0x48];
    Owner *owner;
    char pad4C[8];
    char *p54;
    Sub *sub;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int packed;
} Obj;

extern int func_02F6C0(char *p, Obj *o);
extern void func_1A5BF0(void *object);

int func_1A30E8(Obj *o)
{
    Sub *s;

    o->packed = (o->packed & 0xFFF0FFFF) | 0x10000;
    func_02F6C0(o->p54 + 0x14, o);
    o->flags |= 0x430;
    o->owner->handler = (void *)func_1A5BF0;
    o->packed = (o->packed & 0xFFF0FFFF) | 0x10000;
    s = o->sub;
    memset(s, 0, 0x18);
    s->back = o;
    s->b0E = 2;
    s->w14 = 0;
    s->w0 = 0;
    return 1;
}
