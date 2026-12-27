/* RAC5 role
 * Symbol: func_1AB4C8
 * Name: InitObjectTrack
 * Kind: descriptive
 * Subsystem: Animation / Track requests
 * Confidence: high
 * Behavior: Copies the object position into the track record, sets steps of 0.08 and
 *   about -0.12 and prepares the track request.
 * Evidence: SetupTrackRequest receives the embedded record, count four and selectors
 *   0x47 and 0x48. The track names are unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1ACA00
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

struct Rec {
    char pad00[0x10];
    Vec3 pos;
    char pad1C[0];
    float f1C;
    char pad20[0x10];
    float f30;
    char sub34[0x40];
};

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x1C];
    struct Rec *f58;
};

extern char D_00240610[];
extern void func_077FC8(char *a0, int a1, int a2, int a3, char *t0);

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

int func_1AB4C8(struct Obj *o)
{
    struct Rec *r = o->f58;

    Copy3(&r->pos, &o->pos);
    r->f30 = -(0.10000000894069672f * STEP);
    r->f1C = (2.0f / 25.0f);
    func_077FC8(r->sub34, 4, 0x47, 0x48, D_00240610);
    return 1;
}
