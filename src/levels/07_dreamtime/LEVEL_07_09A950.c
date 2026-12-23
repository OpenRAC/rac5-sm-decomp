/* RAC5 role
 * Symbol: func_09A950
 * Name: DRAW_AllocNextMesh
 * Kind: recovered
 * Subsystem: Drawing / Mesh records
 * Confidence: high
 * Behavior: Appends one mesh record to a draw context. When the record table
 *   is full it returns 0. Otherwise the record gets its key, depth, kind,
 *   vertex count, vertex address and index. If a material is given, its flags
 *   are copied and an optional packet with matrix, clamp and color parts is
 *   built in the vertex buffer, provided the remaining space suffices; the
 *   record stores its address or 0. It returns 1.
 * Evidence: The boot symbol table names the same routine at 0x01E78540 and
 *   gives its parameter types. func_0A3A20 and func_0A3968 write the packet
 *   parts and return the advanced pointer; D_002B1F08, D_002B1F10, D_002B1F18
 *   and D_002B1F20 hold the buffer position, the bytes left, the current
 *   record and the last one.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x09A950; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x09A950 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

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
    const void *matrix;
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

extern char *D_002B1F08[];
extern int D_002B1F10[];
extern Rec *D_002B1F18[];
extern Rec *D_002B1F20[];
extern Pool D_002B07F8[];
extern Q D_002256D8;
extern Q D_002256E8;
extern char *func_0A3A20(char *p, int slot, const void *matrix, int end);
extern char *func_0A3968(char *p, int a, Q *q, int c);

static __inline__ char *AddClamp(char *p, Src *src, unsigned int flags)
{
    Q q = D_002256D8;

    if (flags & 2) {
        q.f[2] = src->f8;
        q.f[3] = src->fC;
        q.f[0] = src->f10;
        q.f[1] = src->f14;
    }
    return func_0A3968(p, 0x14, &q, 1);
}

static __inline__ char *AddColor(char *p, Src *src)
{
    Q q = D_002256E8;

    q.f[0] = src->color[0] * 0.00390625f;
    q.f[1] = src->color[1] * 0.00390625f;
    q.f[2] = src->color[2] * 0.00390625f;
    q.f[3] = src->color[3] * 0.00390625f;
    return func_0A3968(p, 0x15, &q, 1);
}

static __inline__ char *AddEnd(char *p)
{
    *(u128 *)p = qpack(0, 0, 0, 0x60000000);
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
    char *old = D_002B1F08[ch];

    D_002B1F08[ch] = p;
    D_002B1F10[ch] -= p - old;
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
    if (D_002B1F10[ch] < size)
        return 0;
    start = (char *)(((int)D_002B1F08[ch] + 3) & ~3);
    p = start;
    if (flags & 1)
        p = func_0A3A20(start, 2, src->matrix, 0);
    if (flags & 6)
        p = AddClamp(p, src, flags);
    if (flags & 8)
        p = AddColor(p, src);
    end = AddEnd(p);
    Commit(ch, end);
    return start;
}

int func_09A950(int w, int h, int p, int b, int t0, Src *src, int ch)
{
    Rec *e;
    int index;

    if (D_002B1F18[ch] >= D_002B1F20[ch])
        return 0;
    e = ++D_002B1F18[ch];
    index = e - D_002B07F8[ch].base;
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
