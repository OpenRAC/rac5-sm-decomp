/* RAC5 role
 * Symbol: func_10FE58
 * Name: RefreshAttachmentState
 * Kind: descriptive
 * Subsystem: Object animation / Attachments
 * Confidence: medium
 * Behavior: Recomputes three cached offsets from a base value. Starts the
 *   fixed ring entry unless it is already the newest one, then refreshes three
 *   attachment blocks from the owner's data and clears a word.
 * Evidence: func_0FCE88 pushes an entry into a three-slot ring and
 *   func_0FD100 initializes it from a preset. The newest entry's tag is
 *   compared with the address of D_000FD140. The attached parts are not
 *   identified.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10FE58, LEVEL_21.REL + 0x10FE58; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10FE58 */
typedef struct { void *tag; char pad[0x58 - 4]; } Ring;
typedef struct { Ring items[3]; unsigned int head; unsigned int count; } Queue;
typedef struct {
    char pad0[0x50];
    float base;
    float aux;
    char pad1[0x5C - 0x58];
    float off[6];
} Sub;
typedef struct {
    char pad[0xC];
    float v[3];
    char pad1[0xFC - 0x18];
    Queue q;
    char pad2[0x244 - 0x20C];
    char blk0[0x30];
    char blk1[0x30];
    char blk2[0x30];
    char pad3[0x2D4 - 0x2D4];
    Sub *sub;
    char pad4[0x3B8 - 0x2D8];
    int clear;
} Obj;

extern char D_000FD140;
extern char *func_0FCE88(Queue *ring, int tag, float t);
extern void func_0FD100(char *p, char *q);
extern void func_0FE8D8(char *blk, char *src, int n);
extern void func_0FE850(char *blk, char *src, float a, float b);

static __inline__ unsigned char LastTagIs(Queue *q, void *tag)
{
    if (q->count == 0)
        return 0;
    return q->items[(q->head + q->count - 1) % 3].tag == tag;
}

void func_10FE58(Obj *o)
{
    Sub *s;
    int i;
    float base;
    char *p;

    s = o->sub;
    base = s->base;
    for (i = 0; i < 3; i++)
        o->v[i] = base + s->off[i * 3];
    if (!LastTagIs(&o->q, &D_000FD140)) {
        p = func_0FCE88(&o->q, (int)&D_000FD140, 0.095238097012043f);
        func_0FD100(p, (char *)s + 0x7C);
    }
    func_0FE8D8(o->blk0, (char *)o->sub + 0x58, 1);
    func_0FE850(o->blk1, (char *)o->sub + 0x64, s->base, s->aux);
    func_0FE850(o->blk2, (char *)o->sub + 0x70, s->base, s->aux);
    o->clear = 0;
}
