/* RAC5 role
 * Symbol: func_18DFE8
 * Name: UpdateFarmerVehicle
 * Kind: descriptive
 * Subsystem: Vehicles / FarmerVehicle
 * Confidence: high
 * Behavior: Per-frame update of a farmer vehicle. In animation 10 it stands
 *   still, hits everything around a point 0.7 in front of it once the
 *   animation reaches 0.5333, and returns to the driving animations when the
 *   animation has ended. Otherwise it picks a target, steers toward a point on
 *   the way to it, selects the driving animation from its speed, and starts
 *   animation 10 when the target is closer than 1.5625 and in front of it.
 * Evidence: Class callback FarmerVehicle::update. func_18E4B8 selects a
 *   target, func_1FA760 returns the next point, func_182F10 moves the object,
 *   func_035958 selects an animation by speed, func_084C98 starts one and
 *   func_1FA180 receives the hit point and direction. The front test compares
 *   with the square root of the distance; the reason is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x18F340
 */

/* LEVEL_08.REL:0x18F340 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int weapon_00;
} Links;

typedef struct {
    char pad_00[0x18];
    char sound_18[0x2C];
    unsigned char anim_44;
} State;

typedef struct {
    char pad_00[0x20];
    Vec3 forward_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[0x45 - 0x3C];
    unsigned char mode_45;
    unsigned char hit_46;
    char pad_47[0x54 - 0x47];
    Links *links_54;
    State *state_58;
} Obj;

typedef struct {
    char pad_00[0xC];
    float blend_0C;
} Anims;

extern char D_0026C6F8[];
extern const Anims D_0026C728;

extern float sqrtf(float x);
extern void func_21FF38(void *sound);
extern void func_034FD0(State *st, Obj *o, char *motion, float x, float y);
extern float func_084A18(Obj *o);
extern void func_1FA180(int weapon, Obj *o, Vec4 *point, Obj *owner, Vec3 *dir, float radius, float height, float time);
extern int func_084A40(Obj *o, int layer);
extern void func_035958(State *st, Obj *o, unsigned char *anim, char *motion, const Anims *anims);
extern Obj *func_18E4B8(Obj *o);
extern int func_1FA760(int weapon, Obj *o, Vec3 *out, Vec3 *target);
extern void func_182F10(State *st, Obj *o, Vec3 *goal, char *motion, int flags);
extern void func_084C98(Obj *o, unsigned int anim, float blend, int a, int b, float time);

static __inline__ void AddScaled(Vec4 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->w = 1.0f;
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Flat(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

void func_18DFE8(Obj *o)
{
    State *st = o->state_58;
    Links *links = o->links_54;

    func_21FF38(st->sound_18);
    if (o->mode_45 == 1)
        return;
    if (st->anim_44 == 10) {
        func_034FD0(st, o, D_0026C6F8, 0.0f, 0.0f);
        if (o->hit_46 == 0) {
            if (func_084A18(o) >= 0.53333336f) {
                Vec4 point;

                AddScaled(&point, &o->pos_30, &o->forward_20, 0.7f);
                func_1FA180(links->weapon_00, o, &point, o, &o->forward_20, 0.5f, 2.5f, (0.33333334f * STEP));
                o->hit_46 = 1;
            }
        }
        if (func_084A40(o, 0) != 0)
            func_035958(st, o, &st->anim_44, D_0026C6F8, &D_0026C728);
    } else {
        Obj *target = func_18E4B8(o);

        if (o->mode_45 != 1) {
            Vec3 goal;
            Vec2 delta;
            float length;
            float ahead;

            func_1FA760(links->weapon_00, o, &goal, &target->pos_30);
            func_182F10(st, o, &goal, D_0026C6F8, 0);
            func_035958(st, o, &st->anim_44, D_0026C6F8, &D_0026C728);
            Flat(&delta, &target->pos_30, &o->pos_30);
            length = sqrtf(delta.x * delta.x + delta.z * delta.z);
            if (length < 1.5625f) {
                ahead = delta.x * o->forward_20.x + delta.z * o->forward_20.z;
                if (ahead >= sqrtf(length) * 0.8660254f) {
                    st->anim_44 = 10;
                    func_084C98(o, 10, D_0026C728.blend_0C, 0, 1, 0.0f);
                    o->hit_46 = 0;
                }
            }
        }
    }
}
