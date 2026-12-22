/* RAC5 role
 * Symbol: func_110758
 * Name: AirRaceMineUpdate
 * Kind: descriptive
 * Subsystem: Actors / Air race mine
 * Confidence: high
 * Behavior: Runs the state machine of a race mine. State 1 looks for up to
 *   two objects within the configured distance, remembers the first one and
 *   goes to state 2 or 3. State 2 turns the mine red, fades its scale over 1.5
 *   seconds and explodes after 3 seconds. State 3 fades it faster while the
 *   racer is in reach, passes the slowed velocity on, and goes to state 4
 *   after 3 seconds. State 4 waits for its effects to end and returns to state
 *   1. Every state change goes through func_110DF8.
 * Evidence: The class callback names this body AirRaceMine::update.
 *   func_018848 fills the list of nearby objects, and the timer at 0x70 and
 *   the scale at 0x208 drive the fade. What the global D_001660CC and the
 *   check of D_001668A4 for state 6 mean is not proven.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x110758; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x110758 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float f0;
    char pad4[8];
    unsigned char carrier;
} Cfg;

typedef struct {
    char pad0[0x45];
    unsigned char state;
} Carrier;

typedef struct {
    char pad0[0x148];
    Vec4 vel;
    char pad158[0x88];
    int w1E0;
    char pad1e4[0xC];
    float f1F0;
    int w1F4;
    char pad1f8[4];
    unsigned char b1FC;
    char pad1fd[7];
    float f204;
    float f208;
} St;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char state;
    char pad46[0xE];
    Cfg *cfg;
    St *st;
    char pad5C[0x14];
    float timer;
} Obj;

extern unsigned char D_001660CC;
typedef struct {
    char pad00[0x40];
} Actor;

extern char D_00186D40[];
extern Carrier *D_001668A4;
extern void func_111620(Obj *o);
extern void func_111848(Obj *o);
extern void func_112560(Obj *o);
extern void func_1111C8(Obj *o);
extern void func_110BD8(Obj *o);
extern void func_1119E8(Obj *o);
extern void func_110C60(Obj *o);
extern void func_110DF8(Obj *o, int from, int to);
extern void func_06C1E0(Obj *o, unsigned int c, int a, int b);
extern int func_018848(int *out, int a, float *p, int b, int c, int d, int e, float f);
extern void func_0571F8(float f);
extern void func_057228(float *v, int a);
extern int func_057E78(float *p);
extern int func_131A08(int a, void *b, int c);
extern int func_131A98(int a);

static inline const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*value > *high)
        return high;
    return value;
}

static inline void SetState(Obj *o, unsigned char state)
{
    func_110DF8(o, o->state, state);
}

static inline float Fade(float time, float span)
{
    float value = (span - (time + time)) / span, low = 0.0f, high = 1.0f;

    return *Clamp(&value, &low, &high);
}

static inline void Scale(Vec4 *out, float scale, const Vec4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline float Length(const Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_110758(Obj *o)
{
    Cfg *cfg = o->cfg;
    St *st = o->st;
    const char *player = D_00186D40;
    int hits[2];
    Vec4 v;
    int state;
    float part;
    float scale;

    if (cfg == 0 || st == 0 || player == 0 || D_001660CC != 0)
        return;
    func_111620(o);
    state = o->state;
    switch (state) {
    case 1:
        func_111848(o);
        func_112560(o);
        st->f208 = 1.0f;
        if (st->b1FC) {
            func_1111C8(o);
            st->b1FC = 0;
        }
        func_110BD8(o);
        func_1119E8(o);
        if (func_018848(hits, 2, o->pos, 0x469, 0x41, 10, 1, cfg->f0) > 0) {
            st->w1E0 = hits[0];
            SetState(o, cfg->carrier == 1 ? 2 : 3);
        }
        break;
    case 2:
        func_06C1E0(o, 0xFF0000FF, 1, 0);
        st->f208 = Fade(o->timer, 3.0f);
        if (st->b1FC) {
            func_1111C8(o);
            st->b1FC = 0;
        }
        func_110BD8(o);
        func_1119E8(o);
        func_0571F8(o->timer / 3.0f * 0.25f);
        if (o->timer > 3.0f) {
            func_110C60(o);
            SetState(o, 4);
        }
        break;
    case 3:
        if (D_001668A4 == 0 || D_001668A4->state == 6) {
            SetState(o, 4);
            break;
        }
        if (o->timer < 0.6f) {
            part = o->timer / 0.6f;
            scale = st->f204 * (1.0f - part);
            Scale(&v, scale / Length(&st->vel), &st->vel);
            if (v.y < 0.0f)
                v.y = 0.0f;
            func_057228(&v.x, 2);
        }
        if (o->timer < 3.0f)
            func_0571F8(o->timer / 3.0f);
        st->f208 = Fade(o->timer, 0.6f);
        if (st->b1FC) {
            func_1111C8(o);
            st->b1FC = 0;
        }
        func_110BD8(o);
        if (o->timer > 0.6f && o->timer > 3.0f)
            SetState(o, 4);
        break;
    case 4:
        if (func_057E78(&st->f1F0) != 0 || func_131A08(0, &st->w1F4, 0) != 0 || func_131A98(0) != 0)
            SetState(o, 1);
        break;
    }
}
