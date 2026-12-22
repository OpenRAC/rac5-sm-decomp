/* RAC5 role
 * Symbol: func_176C28
 * Name: StepAttackCombo
 * Kind: inferred
 * Subsystem: Player / Scripted moves
 * Confidence: medium
 * Behavior: Advances a move made of animation segments. Pressing the button
 *   bit 0x8000 near the end of a segment queues the next one, which then
 *   starts its animation, computes its time window and a velocity ramp that
 *   covers the segment's distance. While the animation time lies inside the
 *   window, adds the ramped speed along the actor's forward vector to its
 *   velocity. Returns -1 while running, and after the last animation ends
 *   returns whether the value at +0x7C is above 0.0001.
 * Evidence: func_1731E8 and func_1731B0 give the current time and the length
 *   of the animation, func_1730A0 starts an animation and func_173168 converts
 *   its length; D_0022A470 holds the window of each segment type. Reading it
 *   as an attack combo is an inference from the queued button press.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x176C28; one complete USA placement
 */

/* LEVEL_10.REL:0x176C28 */
typedef struct Seg {
    int id;
    float dist;
} Seg;

typedef struct Row {
    int anim;
    char pad04[8];
    float lo;
    float hi;
} Row;

typedef struct Move {
    char pad00[4];
    Seg *segs;
    int count;
    int cur;
    unsigned char hold;
    char pad11[3];
    float v;
    float a;
    float lo;
    float hi;
} Move;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Dir {
    char pad00[0x20];
    Vec3 fwd;
} Dir;

typedef struct Actor {
    Dir *dir;
    char pad04[0x74];
    unsigned int input;
    float f7C;
    char pad80[0x4C];
    Vec3 vel;
} Actor;

extern Row D_0022A470[];

extern float func_1731E8(Actor *a);
extern float func_1731B0(Actor *a);
extern void func_1730A0(Actor *act, int anim, float a, float b);
extern float func_173168(Actor *a, int anim);
extern void func_173898(Actor *a);

static __inline__ void AddScaled(Vec3 *d, Vec3 *s, float k)
{
    d->x = d->x + s->x * k;
    d->y = d->y + s->y * k;
    d->z = d->z + s->z * k;
}

static __inline__ void StartSegment(Move *m, Actor *a, int i)
{
    Row *row;
    float len;
    float lo;
    float hi;
    float k;
    float v;

    m->cur = i;
    row = &D_0022A470[m->segs[i].id];
    if (i == 0) {
        func_1730A0(a, row->anim, 0.2f, 0.15f);
    } else {
        func_1730A0(a, row->anim, 0.0f, 0.15f);
    }
    len = func_173168(a, row->anim);
    lo = len * row->lo;
    m->lo = lo;
    hi = len * row->hi;
    m->hi = hi;
    v = m->segs[i].dist;
    k = 1.0f / (hi - lo);
    v = (v + v) * k;
    m->hold = 0;
    m->v = v * 0.033333335f;
    m->a = -v * k * 0.033333335f * 0.033333335f;
    func_173898(a);
}

int func_176C28(Move *m, Actor *a)
{
    float t;
    float acc;
    float v;

    t = func_1731E8(a) + 0.033333335f;
    if (m->cur + 1 < m->count && m->hi - 0.2f < t && (a->input & 0x8000)) {
        m->hold = 1;
    }
    if (m->hold != 0 && m->hi < t) {
        StartSegment(m, a, m->cur + 1);
    } else if (func_1731B0(a) < t) {
        return 0.0001f < a->f7C;
    }
    if (m->lo < t && t < m->hi) {
        acc = m->a;
        v = m->v;
        AddScaled(&a->vel, &a->dir->fwd, acc * 0.5f + v);
        m->v = v + acc;
    }
    return -1;
}
