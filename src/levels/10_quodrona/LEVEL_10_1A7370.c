/* RAC5 role
 * Symbol: func_1A7370
 * Name: HitWithPsychicHand
 * Kind: descriptive
 * Subsystem: Boss / Psychic hands
 * Confidence: high
 * Behavior: Applies the hit of one of the two psychic hands. It takes a
 *   point at the chosen hand, finds up to four objects within half a unit and
 *   calls the damage callback of each one, with an amount from a table and a
 *   direction along the right axis of the pair, reversed for the right hand.
 *   Returns nothing.
 * Evidence: The update of PsychicHands calls it for single hands.
 *   func_123D68 transforms the point by the hand matrix, func_01BA68 collects
 *   objects in a sphere and func_027B98 returns the index into the damage
 *   table D_0022EFD0. The meaning of that index is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A7370; one complete USA placement
 */

/* LEVEL_10.REL:0x1A7370 */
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
    Vec4 position;
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    int (*damage)(Object *target, int event, int level, float damage, const Vec4 *from, const Vec4 *direction,
                  Object *attacker);
} Class;

typedef struct {
    Object *target;
    Matrix leftHand;
    Matrix rightHand;
} State;

struct Object {
    Matrix matrix;
    Class *class;
    char pad44[0x58 - 0x44];
    State *state;
};

extern const Vec3 D_0022EFB8;
extern const float D_0022EFD0[];

extern unsigned int func_01BA68(Object **out, int max, const Vec3 *position, int include, int exclude, int kinds, int shape,
                                float radius);
extern int func_027B98(void);
extern void func_123D68(Vec3 *out, const Matrix *matrix, const Vec3 *point);

static inline void Set(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

void func_1A7370(Object *object, int left)
{
    State *state = object->state;
    Vec3 center;
    Object *targets[4];
    Vec4 direction;
    unsigned int count;
    unsigned int i;

    if (left)
        func_123D68(&center, &state->leftHand, &D_0022EFB8);
    else
        func_123D68(&center, &state->rightHand, &D_0022EFB8);
    count = func_01BA68(targets, 4, &center, 0x129, 0x101, 0xAE3E, 1, 0.5f);
    for (i = 0; i < count; i++) {
        if (targets[i]->class->damage) {
            if (left)
                Set(&direction, object->matrix.right.x, object->matrix.right.y, object->matrix.right.z,
                    object->matrix.right.w);
            else
                Set(&direction, -object->matrix.right.x, -object->matrix.right.y, -object->matrix.right.z, 0.0f);
            targets[i]->class->damage(targets[i], 0, 3, D_0022EFD0[func_027B98()], &object->matrix.position, &direction,
                                      object);
        }
    }
}
