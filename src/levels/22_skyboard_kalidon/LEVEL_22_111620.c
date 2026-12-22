/* RAC5 role
 * Symbol: func_111620
 * Name: UpdateDistanceFadeAndSound
 * Kind: descriptive
 * Subsystem: Actors / Follower
 * Confidence: medium
 * Behavior: Stores the vector and distance from the object to the reference
 *   position in D_00186D40 and turns the distance into a fade factor clamped
 *   over 48 units. It advances the object's timer by one thirtieth and, every
 *   quarter second, queries the ground height under the object, storing -1
 *   when the query fails. When the object is closer than 35 units and in mode
 *   1 it starts the positional sound once; otherwise it releases the running
 *   sound.
 * Evidence: The sound descriptor D_002E73F0 and the handle field are passed
 *   to func_0733A8, which creates positional sounds, and the handle goes to
 *   func_073510 for release. The query result comes from func_01BED0, and the
 *   meaning of its two integer arguments is still unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x111620; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x111620 */
typedef struct { float x, y, z; } V3;
typedef struct { char pad0[0x30]; V3 pos; } Src;
typedef struct { char pad0[0x14]; float a, b, c, d; } Sound;
typedef struct {
    char pad0[0x148];
    V3 dir;
    char pad154[0x1DC - 0x154];
    float t;
    char pad1E0[4];
    float fade;
    float dist;
    float ground;
    char pad1F0[0x20C - 0x1F0];
    int fx;
} St;
typedef struct {
    char pad0[0x30];
    V3 pos;
    char pad3C[0x45 - 0x3C];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    float *fp;
    St *st;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;
extern Src D_00186D40;
extern Sound *D_002E73F0;
extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_01BED0(float *height, float *hit, float range, V3 *pos, int mask, int skip);
extern void func_0733A8(Obj *o, Sound *sound, int *handle, int loop, int a, int b, unsigned char priority, int c,
                        float g, float h, float i, float j);
extern void func_073510(int fx);

static __inline__ void StartSound(Obj *o, Sound *sound, int *handle)
{
    if (sound != 0) {
        func_0733A8(o, sound, handle, 0, 0, 0, 0, 1, sound->a, sound->b, sound->c, sound->d);
    }
}

void func_111620(Obj *o)
{
    float *fp;
    St *s;
    Src *t;
    V3 *pos;
    V3 *dir;
    V3 *tp;
    float len;
    float d;
    float x;
    float y;
    float hit[8];

    t = &D_00186D40;
    fp = o->fp;
    s = o->st;
    if (fp == 0 || s == 0 || t == 0) {
        return;
    }
    pos = &o->pos;
    tp = &t->pos;
    dir = &s->dir;
    dir->x = tp->x - pos->x;
    dir->y = tp->y - pos->y;
    dir->z = tp->z - pos->z;
    len = sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
    d = len / 24.0f;
    s->dist = len;
    x = d + 0.0f + fabsf(0.0f - d);
    y = x + 2.0f - fabsf(2.0f - x);
    s->fade = 1.0f - y * 0.25f;
    o->f70 = o->f70 + 0.033333335f;
    s->t = s->t - 0.033333335f;
    if (s->t <= 0.0f) {
        s->t = 0.25f;
        if (func_01BED0(&s->ground, hit, *fp, pos, 0x78, 0) == 0) {
            s->ground = -1.0f;
        }
    }
    if (s->dist < 35.0f && o->mode == 1) {
        if (s->fx == 0) {
            StartSound(o, D_002E73F0, &s->fx);
        }
    } else {
        if (s->fx != 0) {
            func_073510(s->fx);
        }
    }
}
