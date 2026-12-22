/* RAC5 role
 * Symbol: func_175398
 * Name: SentryTurretMPShot_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Sentry turret
 * Confidence: high
 * Behavior: Per-frame update of a sentry turret shot. Moves the shot along
 *   its velocity by ten times the frame time, queues it for both players, adds
 *   the step to its age, drops links to objects that have ended, and shuts the
 *   shot down when func_1756D0 reports a hit or the end of its range.
 * Evidence: The class table names this callback SentryTurretMPShot::update.
 *   An ended object has flag 2 or 4. func_0899A0 receives the shot and the
 *   player number, and func_06F008 shuts an object down.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x175398; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x175398 */
struct Tgt {
    char pad00[0x64];
    unsigned int w64;
};

struct Rec {
    struct Tgt *f00;
    struct Tgt *f04;
    float f08;
};

struct Obj {
    char pad00[0x20];
    float vel[3];
    char pad2C[4];
    float pos[3];
    char pad3C[0x18];
    struct Rec *f54;
};

extern char D_00175948[];

extern void func_0899A0(char *a, struct Obj *o, int b, int idx);
extern int func_1756D0(struct Obj *o);
extern void func_06F008(struct Obj *o, int flag);

static __inline__ void Scale3(float *out, float *in, float k)
{
    out[0] = k * in[0];
    out[1] = k * in[1];
    out[2] = k * in[2];
}

static __inline__ void Add3(float *a, float *b)
{
    a[0] = a[0] + b[0];
    a[1] = a[1] + b[1];
    a[2] = a[2] + b[2];
}

void func_175398(struct Obj *o, float dt)
{
    float v[3];
    float s = dt * 10.0f;
    unsigned int i;
    struct Rec *r = o->f54;

    Scale3(v, o->vel, s);
    Add3(o->pos, v);
    for (i = 0; i < 2; i++) {
        func_0899A0(D_00175948, o, 0, i);
    }
    r->f08 = r->f08 + s;
    if (r->f00 != 0) {
        if ((r->f00->w64 & 6) != 0) {
            r->f00 = 0;
        }
    }
    if (r->f04 != 0) {
        if ((r->f04->w64 & 6) != 0) {
            r->f04 = 0;
        }
    }
    if (func_1756D0(o) != 0) {
        func_06F008(o, 1);
    }
}
