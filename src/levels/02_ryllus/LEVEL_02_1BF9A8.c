/* RAC5 role
 * Symbol: func_1BF9A8
 * Name: ClassifyApproachToPlayer
 * Kind: inferred
 * Subsystem: Actors / Movement decision
 * Confidence: medium
 * Behavior: Returns 7 when the trigger test of the object fails. Otherwise
 *   it measures the horizontal distance and the facing to the point returned
 *   by func_01ACB0. It returns 18 when the point is within 2 units and faced,
 *   19 within 3 units, 13 when it is out of range or not faced, and 14 or 15
 *   by whether func_1BFBB8 accepts a step of at most 5 units toward it.
 * Evidence: The direction is normalized together with its length and the
 *   length is compared with 2, 3 and 14, or 12 when the byte at +0x45 is 13.
 *   The meaning of the returned state codes is still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BF9A8; one complete USA placement
 */

/* LEVEL_02.REL:0x1BF9A8 */
typedef struct Info {
    char pad0[0x10];
    void *trigger_10;
} Info;

typedef struct Obj {
    char pad0[0x20];
    float dir_20[3];
    char pad2c[4];
    float pos_30[3];
    char pad3c[9];
    unsigned char kind_45;
    char pad46[0xE];
    Info *info_54;
} Obj;

extern int func_01ADF0(void *trigger);
extern float *func_01ACB0(void);
extern int func_1BFBB8(Obj *o, float *pos, float *dir, float dist);
extern float sqrtf(float x);

static __inline__ const float *MinRef(const float *a, const float *b)
{
    if (*a < *b) {
        return a;
    }
    return b;
}

static __inline__ void Sub2(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[2] - b[2];
}

static __inline__ float Normalize2(float *v)
{
    float d2;
    float one = 1.0f;
    float len;

    d2 = v[0] * v[0] + v[1] * v[1];
    if (d2 < 2.384185791015625e-07f)
        return 0.0f;
    len = sqrtf(d2);
    d2 = one / len;
    v[0] = d2 * v[0];
    v[1] = d2 * v[1];
    return len;
}

static __inline__ int InReach(Obj *o, float dist)
{
    if (o->kind_45 == 0xD) {
        return dist <= 12.0f;
    }
    return dist <= 14.0f;
}

int func_1BF9A8(Obj *o)
{
    float dir[3];
    float dist;
    float cap;
    float len;
    float dot;

    if (!func_01ADF0(o->info_54->trigger_10)) {
        return 7;
    }
    Sub2(dir, func_01ACB0(), o->pos_30);
    len = Normalize2(dir);
    dist = len;
    dot = dir[0] * o->dir_20[0] + dir[1] * o->dir_20[2];
    if (dist <= 2.0f && dot >= 0.8999999761581421f) {
        return 0x12;
    }
    if (dist <= 3.0f) {
        return 0x13;
    }
    if (dot < 0.9800000190734863f) {
        return 0xD;
    }
    if (!InReach(o, dist)) {
        return 0xD;
    }
    cap = 5.0f;
    if (func_1BFBB8(o, o->pos_30, dir, *MinRef(&dist, &cap))) {
        return 0xF;
    }
    return 0xE;
}
