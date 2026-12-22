/* RAC5 role
 * Symbol: func_14B8E0
 * Name: UpdateLampFade
 * Kind: inferred
 * Subsystem: Level object / Lamp trigger
 * Confidence: medium
 * Behavior: Tests whether the sender stands in either of two trigger
 *   volumes. On the first call for a lamp it sets full or zero brightness
 *   directly. Later it counts up to 30 consecutive ticks before a lamp starts
 *   fading in or out, then changes the brightness by 8.5 per call until it
 *   reaches 255 or 0 and stores the final state.
 * Evidence: func_075B30 is the point-in-volume test and gets the two volumes
 *   of the info record and the position of the sender. That the object is a
 *   lamp is inferred from the 0 to 255 ramp; which system reads the values is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x14B8E0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x14B8E0 */
typedef struct Obj Obj;

typedef struct {
    Obj *src;
    int pad4;
    int idx;
} Msg;

typedef struct {
    char pad0[0x40B];
    unsigned char cnt[2];
    unsigned char state[3];
    float amt[3];
} State;

typedef struct {
    int a;
    int b;
} Info;

struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad3C[0x18];
    Info *info;
    State *st;
};

extern int func_075B30(int target, float *pos);

static __inline__ void SetOn(Obj *o, int idx)
{
    State *s = o->st;
    s->amt[idx] = 255.0f;
    s->state[idx] = 1;
}

static __inline__ void SetOff(Obj *o, int idx)
{
    State *s = o->st;
    s->amt[idx] = 0.0f;
    s->state[idx] = 2;
}

void func_14B8E0(Obj *o, Msg *m)
{
    Info *info;
    State *s;
    int r;

    info = o->info;
    s = o->st;
    if (info->a == 0)
        return;
    r = func_075B30(info->a, m->src->pos);
    if (r == 0 && info->b != 0)
        r = func_075B30(info->b, m->src->pos);
    if (s->state[m->idx] == 0) {
        if (r != 0)
            SetOn(o, m->idx);
        else
            SetOff(o, m->idx);
        return;
    }
    if (r != 0) {
        if (s->state[m->idx] == 2 || s->state[m->idx] == 4) {
            s->cnt[m->idx]++;
            if (s->cnt[m->idx] >= 30) {
                s->state[m->idx] = 3;
                s->cnt[m->idx] = 0;
            }
        } else {
            s->cnt[m->idx] = 0;
        }
    } else {
        if (s->state[m->idx] == 1 || s->state[m->idx] == 3) {
            s->cnt[m->idx]++;
            if (s->cnt[m->idx] >= 30) {
                s->state[m->idx] = 4;
                s->cnt[m->idx] = 0;
            }
        } else {
            s->cnt[m->idx] = 0;
        }
    }
    if (s->state[m->idx] == 3) {
        s->amt[m->idx] += 8.5f;
        if (s->amt[m->idx] >= 255.0f)
            SetOn(o, m->idx);
    } else if (s->state[m->idx] == 4) {
        s->amt[m->idx] -= 8.5f;
        if (s->amt[m->idx] <= 0.0f)
            SetOff(o, m->idx);
    }
}
