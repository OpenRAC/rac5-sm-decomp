/* RAC5 role
 * Symbol: func_098970
 * Name: AppendDrawRecord
 * Kind: descriptive
 * Subsystem: Drawing / Packet channels
 * Confidence: high
 * Behavior: Appends one draw record to a channel. When the channel pool is
 *   full it returns 0. Otherwise the record cursor advances and the record
 *   receives its texture word, a shifted parameter, a kind byte, a count
 *   and a data word plus its index in the pool. If a state block is given,
 *   its flags are copied and an optional packet is built in the channel
 *   buffer (texture setup, clamp values, colour) closed by an end tag,
 *   provided the remaining size suffices; the record stores its address or
 *   0. It returns 1.
 * Evidence: Its caller uses it when the last record of the channel cannot
 *   take more elements. func_0A1A20 and func_0A1968 write packet parts and
 *   return the advanced pointer; D_0029C608, D_0029C610, D_0029C618 and
 *   D_0029C620 hold the buffer cursor, the bytes left, the record cursor
 *   and its limit. The exact meaning of the state words is inferred from
 *   their use.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x098970; 20 USA placements
 */

/* USA LEVEL_01.REL:0x098970, 796 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 776 bytes; 159 differing words by position, 54 after alignment; first difference
 * +0x0. No matching credit.
 * Remaining difference: the 128-bit end tag (blocker 16): the compiler folds the constant
 * that retail packs with dsll32 and or. Every other statement gives the retail code.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_01:0x098970 -- appends a draw record to a channel pool and builds its optional packet data in the channel buffer. */
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    float f[4];
} Q;

typedef struct {
    int w0;
    short s4;
    unsigned char b6;
    unsigned char b7;
    short s8;
    short sA;
    int wC;
    char *packet;
} Rec;

typedef struct {
    unsigned int flags;
    int w4;
    float f8;
    float fC;
    float f10;
    float f14;
    unsigned char color[4];
} Src;

typedef struct {
    char pad0[0x28];
    Rec *base;
    char pad2C[0x16E0];
} Pool;

extern char *D_0029C608[];
extern int D_0029C610[];
extern Rec *D_0029C618[];
extern Rec *D_0029C620[];
extern Pool D_0029AEF8[];
extern Q D_002109D8;
extern Q D_002109E8;
extern char *func_0A1A20(char *p, int a, int b, int c);
extern char *func_0A1968(char *p, int a, Q *q, int c);

static __inline__ char *AddClamp(char *p, Src *src, unsigned int flags)
{
    Q q = D_002109D8;

    if (flags & 2) {
        q.f[2] = src->f8;
        q.f[3] = src->fC;
        q.f[0] = src->f10;
        q.f[1] = src->f14;
    }
    return func_0A1968(p, 0x14, &q, 1);
}

static __inline__ char *AddColor(char *p, Src *src)
{
    Q q = D_002109E8;

    q.f[0] = src->color[0] * 0.00390625f;
    q.f[1] = src->color[1] * 0.00390625f;
    q.f[2] = src->color[2] * 0.00390625f;
    q.f[3] = src->color[3] * 0.00390625f;
    return func_0A1968(p, 0x15, &q, 1);
}

static __inline__ char *AddEnd(char *p)
{
    u128 tag = 0x60000000;

    *(u128 *)p = tag;
    return p + 0x10;
}

static __inline__ int PacketSize(unsigned int flags)
{
    int size = 4;

    if (flags & 1)
        size = 0x74;
    if (flags & 6)
        size += 0x40;
    if (flags & 8)
        size += 0x40;
    return size;
}

static __inline__ void Commit(int ch, char *p)
{
    char *old = D_0029C608[ch];

    D_0029C608[ch] = p;
    D_0029C610[ch] -= p - old;
}

static __inline__ char *BuildPacket(Src *src, int ch)
{
    unsigned int flags = src->flags;
    int size;
    char *start;
    char *p;
    char *end;

    if (flags == 0)
        return 0;
    size = PacketSize(flags);
    if (D_0029C610[ch] < size)
        return 0;
    start = (char *)(((int)D_0029C608[ch] + 3) & ~3);
    p = start;
    if (flags & 1)
        p = func_0A1A20(start, 2, src->w4, 0);
    if (flags & 6)
        p = AddClamp(p, src, flags);
    if (flags & 8)
        p = AddColor(p, src);
    end = AddEnd(p);
    Commit(ch, end);
    return start;
}

int func_098970(int w, int h, int p, int b, int t0, Src *src, int ch)
{
    Rec *e;
    int index;

    if (D_0029C618[ch] >= D_0029C620[ch])
        return 0;
    e = ++D_0029C618[ch];
    index = e - D_0029AEF8[ch].base;
    e->w0 = p;
    e->s4 = t0 >> 8;
    e->b6 = b;
    e->sA = h;
    e->wC = w;
    e->s8 = index;
    if (src) {
        e->b7 = src->flags;
        e->packet = BuildPacket(src, ch);
    } else {
        e->b7 = 0;
        e->packet = 0;
    }
    return 1;
}
