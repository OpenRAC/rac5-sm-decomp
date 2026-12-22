/* RAC5 role
 * Symbol: func_1BC8A8
 * Name: SmasherBot::update
 * Kind: recovered
 * Subsystem: Enemy / SmasherBot
 * Confidence: high
 * Behavior: Per-frame update of the smasher bot. State 0 waits, state 1
 *   drives toward the target, state 2 closes in; func_1BD108 picks the next
 *   state from the distance and direction of the target. States 3 to 5 are
 *   attacks: the target is dropped when it has died or left, the bot brakes,
 *   and at the time given by the attack row the blow lands once: sparks at the
 *   contact point, damage around it, and flying debris when something was hit.
 *   After the animation the next state is chosen again. Every frame the roll
 *   angle follows the speed, and a target nearer than 35 units runs a check
 *   over the group.
 * Evidence: The class table names this slot SmasherBot::update. The attack
 *   rows at D_002408A0 hold the time, the offset of the contact point, radius,
 *   strength and damage and the number of sparks. func_1D5200 is the damage
 *   call of LEVEL_04:0x1D8388, func_10C9D0 and func_10B0D0 are particle
 *   emitters. The meaning of flags 0xE of the target is read from its use.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1BC8A8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1BC8A8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct Object Object;

typedef struct {
    float speed_00;
    char pad_04[0x20];
    Object *target_24;
    float distance_28;
} Motion;

typedef struct {
    Object *owner_00;
} Group;

struct Object {
    Matrix matrix;
    char pad_40[5];
    unsigned char state_45;
    unsigned char struck_46;
    char pad_47[0xD];
    Group *group_54;
    Motion *motion_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x10];
    unsigned char roll_78;
};

typedef struct {
    float max_speed_00;
    char pad_04[0x1C];
} Tuning;

typedef struct {
    float time_00;
    Vec3 offset_04;
    float radius_10;
    float strength_14;
    float amount_18;
    int sparks_1C;
} Attack;

typedef struct {
    Vec3 position;
    float start_low;
    float start_high;
    float cosine_low;
    float cosine_high;
    void *style;
} Burst;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    Matrix *basis;
    float low;
    float high;
    float height;
    void *preset;
} Debris;

extern int D_0022244C;
extern int D_00222450;
extern char D_002407F8[];
extern Tuning D_00240830;
extern Attack D_002408A0[3];
extern Matrix D_00240860;
extern char D_003B3250[];

extern void func_031D58(Motion *motion, Object *object, Tuning *tuning, float steer, float throttle);
extern void func_032498(Motion *motion, Object *object, Vec4 *target, Tuning *tuning);
extern float func_07FF08(Object *object);
extern int func_07FF30(Object *object, int mode);
extern void func_0B7738(int owner, unsigned char flag, float value, float amount);
extern void func_10B0D0(int group, Debris *debris, int count, float age, float step);
extern void func_10C9D0(int group, Burst *burst, int count, float age, float step);
extern void func_132058(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern void func_17C230(Motion *motion, Object *object, float *steer, float *direction, Tuning *tuning, void *extra);
extern void func_1BCDE8(Object *object, unsigned char old_state, unsigned char state);
extern int func_1BD108(Object *object);
extern int func_1D5200(Object *owner, Object *excluded, Vec4 *center, Object *source, float radius, float strength, float amount, Vec4 *direction);
extern int func_1D57E0(Object *owner, Object *object, Vec4 *direction, Vec4 *target);
extern int func_1D5BB8(Object *owner, Object *object);

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_1BC8A8(Object *object)
{
    Motion *motion = object->motion_58;
    Group *group = object->group_54;
    Attack *attack;
    Vec4 point;
    float steer[2];
    float turn;
    int next;

    func_0B7738(0x661, 0x5A, 35.0f, motion->distance_28);
    switch (object->state_45) {
    case 0:
        next = func_1BD108(object);
        func_1BCDE8(object, object->state_45, next);
        func_031D58(motion, object, &D_00240830, 0.0f, 0.0f);
        break;
    case 1:
        next = func_1BD108(object);
        if (next != 1) {
            func_1BCDE8(object, object->state_45, next);
        } else {
            int found;

            found = func_1D57E0(group->owner_00, object, &point, &motion->target_24->matrix.pos);
            func_17C230(motion, object, steer, &point.x, &D_00240830, 0);
            if (!found)
                steer[1] = 1.0f;
            func_031D58(motion, object, &D_00240830, steer[0], steer[1]);
        }
        break;
    case 2:
        func_032498(motion, object, &motion->target_24->matrix.pos, &D_00240830);
        next = func_1BD108(object);
        func_1BCDE8(object, object->state_45, next);
        func_031D58(motion, object, &D_00240830, 0.0f, 0.0f);
        break;
    case 3:
    case 4:
    case 5:
        if (motion->target_24 != 0 && (motion->target_24->flags_64 & 0xE))
            motion->target_24 = 0;
        attack = &D_002408A0[object->state_45 - 3];
        if (motion->speed_00 > 0.0f)
            func_031D58(motion, object, &D_00240830, 0.0f, -1.0f);
        else
            func_031D58(motion, object, &D_00240830, 0.0f, 0.0f);
        if (object->struck_46 == 0 && func_07FF08(object) >= attack->time_00) {
            Burst burst;

            object->struck_46 = 1;
            point.w = 1.0f;
            func_132058((Vec3 *)&point, &object->matrix, &attack->offset_04);
            Set(&burst.position, point.x, point.y, point.z);
            burst.start_low = 0.0f;
            burst.style = D_003B3250;
            burst.start_high = 0.3f;
            burst.cosine_low = 0.17f;
            burst.cosine_high = 0.34f;
            func_10C9D0(D_0022244C, &burst, attack->sparks_1C, 0.0f, 0.0f);
            if ((unsigned char)func_1D5200(group->owner_00, object, &point, object, attack->radius_10, attack->strength_14, attack->amount_18, 0)) {
                Debris debris;

                Set(&debris.position, point.x, point.y, point.z);
                debris.position.y += 0.6f;
                debris.preset = D_002407F8;
                debris.height = object->matrix.pos.y;
                debris.low = -0.34f;
                debris.high = 0.34f;
                debris.basis = &D_00240860;
                Set(&debris.velocity, 0.0f, 0.0f, 0.0f);
                func_10B0D0(D_00222450, &debris, 60, 0.0f, 0.0f);
            }
        }
        if (func_07FF30(object, 0)) {
            next = func_1BD108(object);
            func_1BCDE8(object, 0xFF, next);
        }
        break;
    }
    turn = -3.0f / D_00240830.max_speed_00;
    object->roll_78 += (int)(turn * motion->speed_00);
    if (motion->distance_28 < 35.0f)
        func_1D5BB8(group->owner_00, object);
}
