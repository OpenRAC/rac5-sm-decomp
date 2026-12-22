/* RAC5 role
 * Symbol: func_15DD60
 * Name: FireWeaponShot
 * Kind: descriptive
 * Subsystem: Weapons / Shot launch
 * Confidence: medium
 * Behavior: Copies the object's matrix, moves its position to the muzzle
 *   offset D_001D65E8, and when a target position is given turns the forward
 *   axis towards it and rebuilds the other two axes. It then asks func_15F2A8
 *   for a shot in that frame. When one is created it sets the reload timer to
 *   0.33, plays the sound held in D_001BF264, updates the linked object and
 *   stores the shot in the state.
 * Evidence: The caller counts the same timer down before firing again and
 *   passes either a stored target or 0. func_072BC8 is the common play-sound
 *   routine with volume, pitch, distance and falloff ratios, and func_159D50
 *   raises a one-shot byte and lowers a timer of the linked object. The weapon
 *   itself is not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15DD60; one complete USA placement
 */

/* LEVEL_18.REL:0x15DD60 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat;

typedef struct State {
    char pad00[0x1C];
    float timer;
    char pad20[8];
    int shot;
} State;

typedef struct Obj {
    float m[16];
    char pad40[0x14];
    struct Obj **link;
    State *state;
} Obj;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float distance;
    float falloff;
} Sound;

extern float D_001D65E8[];
extern Vec3 D_001CE2C8;
extern Sound *D_001BF264[1];

extern float sqrtf(float x);
extern void func_103040(float *out, Obj *o, float *v);
extern int func_15F2A8(Obj *o, void *owner, Mat *frame);
extern void func_072BC8(void *owner, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_159D50(Obj *o);

static __inline__ void Cross(Vec3 *a, Vec3 *b, Vec3 *out)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

void func_15DD60(Obj *o, float *target, void *owner)
{
    Mat l;
    int shot;
    State *s;
    Obj **link;

    s = o->state;
    link = o->link;
    l.m[8] = o->m[8];
    l.m[9] = o->m[9];
    l.m[10] = o->m[10];
    l.m[11] = o->m[11];
    l.m[0] = o->m[0];
    l.m[1] = o->m[1];
    l.m[2] = o->m[2];
    l.m[3] = o->m[3];
    l.m[4] = o->m[4];
    l.m[5] = o->m[5];
    l.m[6] = o->m[6];
    l.m[7] = o->m[7];
    l.m[12] = o->m[12];
    l.m[13] = o->m[13];
    l.m[14] = o->m[14];
    l.m[15] = o->m[15];
    func_103040(&l.m[12], o, D_001D65E8);
    if (target != 0) {
        l.m[8] = target[0] - l.m[12];
        l.m[9] = target[1] - l.m[13];
        l.m[10] = target[2] - l.m[14];
        Normalize((Vec3 *)&l.m[8]);
        Cross(&D_001CE2C8, (Vec3 *)&l.m[8], (Vec3 *)&l.m[0]);
        Normalize((Vec3 *)&l.m[0]);
        Cross((Vec3 *)&l.m[8], (Vec3 *)&l.m[0], (Vec3 *)&l.m[4]);
    }
    shot = func_15F2A8(o, owner, &l);
    if (shot != 0) {
        s->timer = 0.33f;
        if (D_001BF264[0] != 0) {
            func_072BC8(o, D_001BF264[0], 0, 0, 0, 0, 0, 1, D_001BF264[0]->volume, D_001BF264[0]->pitch, D_001BF264[0]->distance, D_001BF264[0]->falloff);
        }
        func_159D50(*link);
        s->shot = shot;
    }
}
