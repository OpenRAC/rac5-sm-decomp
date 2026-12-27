/* RAC5 role
 * Symbol: func_04C160
 * Name: ApplySourceVector
 * Kind: inferred
 * Subsystem: Level logic
 * Confidence: low
 * Behavior: Copies the vector of the source block into the record when the block has a
 *   rate, stores the rate and its step of 0.08 for 1/30 s, loads three globals and
 *   updates.
 * Evidence: The body copies four floats and ends with func_044178. The meaning of the
 *   vector is not known.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x04C270
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct V4 {
    float x;
    float y;
    float z;
    float w;
};

struct Src {
    struct V4 v;
    float f10;
};

extern float D_001A22F4;
extern float D_001A22F8;
extern float D_001A22FC;
extern void func_044178(char *a);

static __inline__ void CopyV4(struct V4 *d, struct V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

void func_04C160(char *a0)
{
    struct Src *src;
    struct V4 tmp;
    float x;

    src = (struct Src *)(a0 + 0xC0);
    if (src != 0) {
        x = src->f10;
        tmp = src->v;
        if (x != 0.0f) {
            CopyV4((struct V4 *)(a0 + 0x210), &tmp);
            x = 1.0f;
        }
        *(float *)(a0 + 0x240) = x * (0.08f * STEP);
        *(float *)(a0 + 0x26C) = x;
    }
    *(float *)(a0 + 0x230) = D_001A22F4;
    *(float *)(a0 + 0x234) = D_001A22F8;
    *(float *)(a0 + 0x238) = D_001A22FC;
    func_044178(a0);
}
