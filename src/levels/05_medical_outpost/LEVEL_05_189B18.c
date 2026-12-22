/* RAC5 role
 * Symbol: func_189B18
 * Name: UpdateAttachedSparks
 * Kind: descriptive
 * Subsystem: Effects / Sparks
 * Confidence: medium
 * Behavior: Advances up to three attached sparks by their velocities,
 *   animates them and draws a short trail while they are within 9 units of the
 *   owner's target. Each spark loses 0.1333 of its life per call; its alpha
 *   and brightness follow the life once it drops below 1, and at zero the
 *   spark and its sound are released. Returns 1 when no spark is left.
 * Evidence: The state holds three spark pointers, three velocity vectors at
 *   0x0C and three sound records at 0x34. The released sound goes to the
 *   accepted record stop 0x7E1D8 and the spark to 0x79CF8; the color's top
 *   byte is set from the life. That the objects are sparks is inferred from
 *   the trail color and fade.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x189B18; one complete USA placement
 */

/* LEVEL_05.REL:0x189B18 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[0x2C];
    unsigned int color_68;
    char pad_6C[4];
    float life_70;
} Spark;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Owner;

typedef struct {
    Spark *sparks_00[3];
    Vec3 vel_0C[3];
    int pad_30;
    char *sounds_34[3];
} State;

typedef struct {
    char pad_00[0x34];
    float level_34;
    char pad_38[0x1C];
    Owner **owner_54;
    State *state_58;
} Obj;

extern void *D_001F780C;

extern int func_199900(Spark *s);
extern void func_18A028(Spark *s, float level);
extern void func_1C3718(void *obj, Vec3 *p, Vec3 *q, float x0, float x1, float x2, float x3, unsigned int tag, float x4, float x5);
extern void func_07E1D8(char *record);
extern void func_079CF8(Spark *s, int notify);
extern void func_18A0E8(Spark *s, float intensity);

static __inline__ void Add(Vec3 *d, Vec3 *a)
{
    d->x = d->x + a->x;
    d->y = d->y + a->y;
    d->z = d->z + a->z;
}

static __inline__ void MulAdd(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ float DistanceSquared(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ int Lerp(int *a, int *b, float t)
{
    return (int)((*b - *a) * t) + *a;
}

static __inline__ void Raise(float *v, float *lo)
{
    if (*v < *lo) {
        *v = *lo;
    }
}

static __inline__ void SetAlpha(Spark *s, int alpha)
{
    s->color_68 = (s->color_68 & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void LimitLow(float *v, float lo)
{
    Raise(v, &lo);
}

int func_189B18(Obj *o)
{
    Owner **owner = o->owner_54;
    State *state = o->state_58;
    Spark *last = 0;
    Spark *s;
    Vec3 tail;
    unsigned int i;
    float life;
    int lo;
    int hi;
    Spark **slot;

    for (i = 0; i < 3; i++) {
        slot = &state->sparks_00[i];
        s = *slot;
        if (s != 0) {
            last = s;
            Add(&s->pos_30, &state->vel_0C[i]);
            func_199900(s);
            if (DistanceSquared(&(*owner)->pos_30, &s->pos_30) <= 81.0f) {
                func_18A028(s, o->level_34);
                MulAdd(&tail, &s->pos_30, &s->dir_20, -0.25f);
                func_1C3718(D_001F780C, &tail, &s->dir_20, 0.0f, 0.0f, 0.3f, 50.000996f, 0xFF33FF33, 30.000597f, 0.0f);
            }
            s->life_70 -= 0.13333334f;
            LimitLow(&s->life_70, 0.0f);
            life = s->life_70;
            if (life == 0.0f) {
                *slot = 0;
                if (state->sounds_34[i] != 0) {
                    func_07E1D8(state->sounds_34[i]);
                    state->sounds_34[i] = 0;
                }
                func_079CF8(s, 1);
            } else if (life <= 1.0f) {
                lo = 0;
                hi = 255;
                SetAlpha(s, Lerp(&lo, &hi, life));
                func_18A0E8(s, life);
            } else {
                func_18A0E8(s, 1.0f);
            }
        }
    }
    return last == 0;
}
