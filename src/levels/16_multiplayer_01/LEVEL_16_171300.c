/* RAC5 role
 * Symbol: func_171300
 * Name: UpdateSentryTurret
 * Kind: descriptive
 * Subsystem: Objects / SentryTurretMP
 * Confidence: high
 * Behavior: Advances the state timer of a multiplayer sentry turret and runs
 *   its state. State 0 rewinds the finished animation and opens (state 2) when
 *   a target is available; state 2 enters state 3 when its animation ends;
 *   state 3 returns to state 0 without a target, else it turns the forward
 *   axis toward the target at 90 degrees per second, rebuilds the right axis
 *   and fires a shot at each of the two animation times in D_001D7980, then
 *   marks the turret as fired; state 1 returns to state 0 after 45 seconds. It
 *   returns nothing.
 * Evidence: It is the update callback of the original class SentryTurretMP.
 *   func_1715E0 changes the state, func_171EC0 looks for a target, func_1039E8
 *   rotates a vector about the vertical axis and func_06FB28 returns the
 *   animation time. A raised copy of the position is computed but not used.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x171300; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x171300 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Target;

typedef struct {
    Target *target_00;
    char pad_04[0x30];
    unsigned char fired_34;
} Turret;

typedef struct {
    float time_00;
    char pad_04[0x24];
} Channel;

typedef struct {
    char pad_00[0x64];
    Channel channels_64[2];
} Anim;

typedef struct {
    Vec3 right_00;
    char pad_0C[0x14];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[9];
    unsigned char state_45;
    unsigned char shot_46;
    char pad_47;
    Anim *anim_48;
    char pad_4C[0xC];
    Turret *turret_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float timer_70;
} Obj;

extern float D_001D7980[2];

extern int func_0140C0(float *a, float *b);
extern float func_06FB28(void *obj);
extern int func_06FB50(void *obj, int flag);
extern void func_1039E8(void *out, void *in, float angle);
extern void func_1715E0(Obj *o, int state);
extern void func_171B40(Obj *o);
extern int func_171EC0(char *o);

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void FlatDelta(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->y = 0.0f;
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

void func_171300(Obj *o, float step)
{
    Turret *turret = o->turret_58;
    Target *target;

    o->timer_70 += step;
    target = turret->target_00;
    switch (o->state_45) {
    case 0:
        if (func_06FB28(o) <= 0.0f) {
            o->anim_48->channels_64[(o->flags_64 >> 8) & 1].time_00 = 0.0f;
            o->flags_64 |= 0x800;
        }
        if (func_171EC0((char *)o)) {
            func_1715E0(o, 2);
        }
        break;
    case 2:
        if (func_06FB50(o, 0)) {
            func_1715E0(o, 3);
        }
        break;
    case 3:
        if (!func_171EC0((char *)o)) {
            func_1715E0(o, 0);
        } else {
            Vec3 from;
            Vec3 delta;
            float angle;
            float time;
            float shotTime;

            CopyVec(&from, &o->pos_30);
            from.y += 1.0f;
            angle = step * 1.5707964f;
            FlatDelta(&delta, &o->pos_30, &target->pos_30);
            if (func_0140C0(&o->dir_20.x, &delta.x)) {
                angle = -angle;
            }
            func_1039E8(&o->dir_20, &o->dir_20, angle);
            o->right_00.x = o->dir_20.z;
            o->right_00.y = 0.0f;
            o->right_00.z = -o->dir_20.x;
            time = func_06FB28(o);
            shotTime = D_001D7980[o->shot_46];
            if (o->shot_46 < 2) {
                if (time >= shotTime) {
                    func_171B40(o);
                    o->shot_46++;
                }
            } else if (func_06FB50(o, 1)) {
                o->shot_46 = 0;
                turret->fired_34 = 1;
            }
        }
        break;
    case 1:
        if (o->timer_70 > 45.0f) {
            func_1715E0(o, 0);
        }
        break;
    }
}
