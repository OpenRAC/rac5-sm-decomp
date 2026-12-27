/* RAC5 role
 * Symbol: func_1735A0
 * Name: PulseRiddenActorTint
 * Kind: descriptive
 * Subsystem: Vehicle / Player attachment
 * Confidence: high
 * Behavior: Uses the squared strength and a cosine to pulse two color channels. Reduces
 *   strength by 0.2 and restores white on the first inactive update.
 * Evidence: UpdateRiddenActor applies this pulse. The middle two bytes vary together.
 *   Flag 0x40 enables the tint and clears when strength is no longer positive.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1748F0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Sub1735A0 {
    char pad0[0x64];
    int flags;
    unsigned int color;
};

struct Obj1735A0 {
    struct Sub1735A0 *sub;
    char pad4[0x34];
    float f38;
    float f3C;
};

extern float cosf(float x);

void func_1735A0(struct Obj1735A0 *o)
{
    float t;
    float ang;
    float a;
    int c0;
    int c1;
    unsigned int col;
    struct Sub1735A0 *s;

    t = o->f38;
    s = o->sub;
    if (0.0f < t) {
        ang = o->f3C;
        a = t * t * (cosf(ang) * 0.5f + 0.5f);
        s->flags |= 0x40;
        c1 = (int)((1.0f - a) * 255.0f + a * 255.0f);
        c0 = (int)((1.0f - a) * 255.0f + a * 0.0f);
        col = (c1 << 24) | (c0 << 16);
        col |= (c0 << 8);
        col |= c1;
        s->color = col;
        o->f38 = t - (0.1666666716337204f * STEP);
        if (3.1415927410125732f < ang) {
            ang -= 6.2831854820251465f;
        } else if (ang < -3.1415927410125732f) {
            ang += 6.2831854820251465f;
        }
        o->f3C = ang;
    } else {
        s->color = 0xFFFFFFFF;
        s->flags &= ~0x40;
    }
}
