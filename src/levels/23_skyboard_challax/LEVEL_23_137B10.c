/* RAC5 role
 * Symbol: func_137B10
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
 *   1. Every state change goes through func_1381B0.
 * Evidence: The class callback names this body AirRaceMine::update.
 *   func_01AEF8 fills the list of nearby objects, and the timer at 0x70 and
 *   the scale at 0x208 drive the fade. What the global D_001DA5C4 and the
 *   check of D_001DBE24 for state 6 mean is not proven.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x137B10; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x137B10 */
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

extern unsigned char D_001DA5C4;
typedef struct {
    char pad00[0x40];
} Actor;

extern char D_002025C0[];
extern Carrier *D_001DBE24;
extern void func_1389D8(Obj *o);
extern void func_138C00(Obj *o);
extern void func_139918(Obj *o);
extern void func_138580(Obj *o);
extern void func_137F90(Obj *o);
extern void func_138DA0(Obj *o);
extern void func_138018(Obj *o);
extern void func_1381B0(Obj *o, int from, int to);
extern void func_070AF8(Obj *o, unsigned int c, int a, int b);
extern int func_01AEF8(int *out, int a, float *p, int b, int c, int d, int e, float f);
extern void func_05ADA8(float f);
extern void func_05ADD8(float *v, int a);
extern int func_05BA28(float *p);
extern int func_17E6E8(int a, void *b, int c);
extern int func_17E778(int a);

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
    func_1381B0(o, o->state, state);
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

void func_137B10(Obj *o)
{
    Cfg *cfg = o->cfg;
    St *st = o->st;
    const char *player = D_002025C0;
    int hits[2];
    Vec4 v;
    int state;
    float part;
    float scale;

    if (cfg == 0 || st == 0 || player == 0 || D_001DA5C4 != 0)
        return;
    func_1389D8(o);
    state = o->state;
    switch (state) {
    case 1:
        func_138C00(o);
        func_139918(o);
        st->f208 = 1.0f;
        if (st->b1FC) {
            func_138580(o);
            st->b1FC = 0;
        }
        func_137F90(o);
        func_138DA0(o);
        if (func_01AEF8(hits, 2, o->pos, 0x469, 0x41, 10, 1, cfg->f0) > 0) {
            st->w1E0 = hits[0];
            SetState(o, cfg->carrier == 1 ? 2 : 3);
        }
        break;
    case 2:
        func_070AF8(o, 0xFF0000FF, 1, 0);
        st->f208 = Fade(o->timer, 3.0f);
        if (st->b1FC) {
            func_138580(o);
            st->b1FC = 0;
        }
        func_137F90(o);
        func_138DA0(o);
        func_05ADA8(o->timer / 3.0f * 0.25f);
        if (o->timer > 3.0f) {
            func_138018(o);
            SetState(o, 4);
        }
        break;
    case 3:
        if (D_001DBE24 == 0 || D_001DBE24->state == 6) {
            SetState(o, 4);
            break;
        }
        if (o->timer < 0.6f) {
            part = o->timer / 0.6f;
            scale = st->f204 * (1.0f - part);
            Scale(&v, scale / Length(&st->vel), &st->vel);
            if (v.y < 0.0f)
                v.y = 0.0f;
            func_05ADD8(&v.x, 2);
        }
        if (o->timer < 3.0f)
            func_05ADA8(o->timer / 3.0f);
        st->f208 = Fade(o->timer, 0.6f);
        if (st->b1FC) {
            func_138580(o);
            st->b1FC = 0;
        }
        func_137F90(o);
        if (o->timer > 0.6f && o->timer > 3.0f)
            SetState(o, 4);
        break;
    case 4:
        if (func_05BA28(&st->f1F0) != 0 || func_17E6E8(0, &st->w1F4, 0) != 0 || func_17E778(0) != 0)
            SetState(o, 1);
        break;
    }
}
