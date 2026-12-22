/* RAC5 role
 * Symbol: func_02CB00
 * Name: StepParticleAndTrackId
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: medium
 * Behavior: Lowers the particle's life counter by one, moves the position by
 *   its velocity plus half the acceleration on the vertical axis and adds the
 *   acceleration to the vertical velocity. When only flag 0x10 of 0x15 is set
 *   it also lowers the second counter and calls func_02C548. A particle
 *   without flags 0x19 has its id pushed into the ring buffer and gets flag 8.
 *   When only flag 8 of 0x19 is set and the id is found in the ring, or can be
 *   added below the limit, func_02C790 is called.
 * Evidence: The ring record holds a buffer, mask, capacity, head, count and
 *   limit, and the id at 0x02 of the particle is what is stored and searched.
 *   The work done by func_02C548 and func_02C790, and the meaning of the flag
 *   bits, are not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x02CB00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x02CB00 */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 flags;
    u8 pad1;
    u16 id;
    float vel[3];
    char pad10[0x14];
    float life;
    char pad28[0xC];
    float fade;
} Part;

typedef struct {
    u16 *buf;
    char pad4[4];
    unsigned int mask;
    unsigned int cap;
    unsigned int head;
    unsigned int count;
    char pad18[0xC];
    unsigned int limit;
} Ring;

extern void func_02C548(Part *p, float *v, float *w, float x);
extern void func_02C790(Part *p, float *v, int a, float *w, float x, float y);

static inline u8 ring_push(Ring *r, Part *p)
{
    unsigned int n = r->count;

    if (n == r->cap)
        return 0;
    r->buf[(r->head + n) & r->mask] = p->id;
    r->count = n + 1;
    return 1;
}

static inline int ring_push2(Ring *r, Part *p)
{
    unsigned int n = r->count;

    if (n == r->cap)
        return 0;
    r->buf[(r->head + n) & r->mask] = p->id;
    r->count = n + 1;
    return 1;
}

static inline int ring_visit(Ring *r, Part *p)
{
    int count = r->count;
    int limit = r->limit;
    unsigned int head = r->head;
    int n = count < limit ? count : limit;
    unsigned int mask = r->mask;
    u16 *buf = r->buf;
    unsigned int end = head + n;
    unsigned int i;

    for (i = head; i != end; i++) {
        if (buf[i & mask] == p->id)
            return 1;
    }
    if (count < limit)
        return ring_push2(r, p);
    return 0;
}

void func_02CB00(Part *p, Ring *r, float *v, int a, float *w, float x, float y)
{
    p->life = p->life - 1.0f;
    v[0] = v[0] + p->vel[0];
    v[1] = v[1] + p->vel[1] + w[0] * 0.5f;
    v[2] = v[2] + p->vel[2];
    p->vel[1] = p->vel[1] + w[0];
    if ((p->flags & 0x15) == 0x10) {
        p->fade = p->fade - 1.0f;
        func_02C548(p, v, w, x);
    }
    if ((p->flags & 0x19) == 0) {
        if (ring_push(r, p))
            p->flags |= 8;
    }
    if ((p->flags & 0x19) == 8) {
        if (ring_visit(r, p))
            func_02C790(p, v, a, w, x, y);
    }
}
