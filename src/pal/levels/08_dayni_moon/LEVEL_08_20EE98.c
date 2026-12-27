/* RAC5 role
 * Symbol: func_20EE98
 * Name: UpdatePickupEffect
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Plays a cue, spawns an offset effect and updates object state.
 * Evidence: Calls to func_0BD568 pass two as the second argument. The pickup type is uncertain.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x210400
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Pos {
    char pad[0x30];
    float x, y, z;
} Pos;

typedef struct Self {
    char pad0[0x29];
    unsigned char state;
} Self;

extern float sqrtf(float x);
extern int func_08FFD8(int k);
extern void func_0BD568(int a, int b);
extern Pos *func_1FDD68(void *b, void *c);
extern Pos *func_003480(void);
extern float func_1FC3A8(Pos *p);
extern void func_07FE28(char *p, float *e, int a, int b);
extern int func_1FDBF0(void *b, void *c, void *d, Pos *p, float f);
extern void func_20EA98(Self *s, void *b, void *c, float t);
extern void func_20EA18(Self *s, void *b);

void func_20EE98(Self *self, void *b, void *c, float t)
{
    int bit;
    Pos *p;
    Pos *q;
    float *pp;
    float d[3];
    float e[3];
    float len2;
    float inv;

    bit = (func_08FFD8(0x10) >> 13) & 1;
    if (!bit) {
        switch (self->state) {
        case 1:
            func_0BD568(3, 2);
            break;
        case 0:
            func_0BD568(2, 2);
            break;
        case 2:
            func_0BD568(1, 2);
            break;
        }
    }
    if (self->state == 1) {
        p = func_1FDD68(b, c);
        if (p != 0) {
            pp = &p->x;
            q = func_003480();
            d[0] = p->x - q->x;
            d[2] = pp[2] - q->z;
            t = func_1FC3A8(p) * -1.2f;
            len2 = d[0] * d[0] + d[2] * d[2];
            if (!(len2 < 2.3841858e-07f)) {
                len2 = t / sqrtf(d[0] * d[0] + d[2] * d[2]);
                d[0] = len2 * d[0];
                d[2] = len2 * d[2];
            }
            d[1] = 0.5f;
            e[0] = pp[0] + d[0];
            e[1] = pp[1] + d[1];
            e[2] = pp[2] + d[2];
            func_07FE28((char *)self + 0x2C, e, 2, 0);
        }
        if (bit) {
            func_1FDBF0(b, c, b, p, (0.5f * STEP));
            self->state = 3;
            func_0BD568(0, 2);
        }
    } else {
        if (bit) {
            func_20EA98(self, b, c, t);
            func_0BD568(0, 2);
        }
    }
    func_20EA18(self, b);
}
