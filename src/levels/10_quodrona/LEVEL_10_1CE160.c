/* RAC5 role
 * Symbol: func_1CE160
 * Name: SweepAttackHit
 * Kind: inferred
 * Subsystem: Enemies / Melee attack
 * Confidence: medium
 * Behavior: Hit callback of a sweeping melee attack. In state 2 it refuses
 *   two target classes and returns -1. Otherwise it reads the damage of the
 *   current level and slot from the tuning table, computes the planar
 *   direction from the hitbox to the target, calls the target's hit slot with
 *   kind 1 or 2, one hit, the hit point, the direction, the hitbox and the
 *   damage, adds the target to the list of struck objects and returns the
 *   result of the slot.
 * Evidence: The attack step at LEVEL_10:0x1CE328 passes a preset with this
 *   function to the sweep test, whose handler has this parameter list.
 *   D_00222D90 is the per-level tuning table indexed by the level number and
 *   func_027B98. The names of the two refused classes and the meaning of the
 *   kind values are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1CE160; one complete USA placement
 */

/* LEVEL_10.REL:0x1CE160 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;

typedef struct {
    char pad00[0x20];
    int (*hit)(Actor *target, int kind, int count, Vec3 *point, Vec4 *direction, Actor *source, float damage);
    unsigned int id;
} ActorClass;

typedef struct {
    Actor *struck[49];
    char padC4[2];
    unsigned char struck_count;
    char padC7[5];
    Actor *hitbox;
} AttackState;

struct Actor {
    char pad00[0x30];
    Vec4 position;
    ActorClass *actor_class;
    char pad44;
    unsigned char state;
    char pad46[0x12];
    AttackState *attack;
};

typedef struct {
    char pad00[0x20];
    float values[4][4][4];
} TuningTable;

extern TuningTable D_00222D90;
extern const int D_00223780;

extern float sqrtf(float x);
extern int func_027B98(void);

static __inline__ float GetTuning(int column)
{
    return D_00222D90.values[D_00223780 - 1][func_027B98()][column];
}

static __inline__ void Copy3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void PlanarOffset(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
    out->w = 0.0f;
}

static __inline__ void SetPlanarLength(Vec4 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 2.3841858e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

int func_1CE160(Actor *actor, Actor *target, Vec3 *point)
{
    AttackState *attack = actor->attack;
    Vec4 direction;
    Vec3 position;
    float damage;
    int kind;
    int result;

    if (actor->state == 2 && (target->actor_class->id == 0xC036BEB8 || target->actor_class->id == 0x6513E0ED))
        return -1;
    damage = GetTuning(2);
    PlanarOffset(&direction, &target->position, &attack->hitbox->position);
    SetPlanarLength(&direction, 1.0f);
    Copy3(&position, point);
    kind = 2;
    if (actor->state == 1)
        kind = 1;
    result = target->actor_class->hit(target, kind, 1, &position, &direction, attack->hitbox, damage);
    attack->struck[attack->struck_count] = target;
    attack->struck_count++;
    return result;
}
