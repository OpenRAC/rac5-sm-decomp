/* RAC5 role
 * Symbol: func_163FB8
 * Name: FindPushableNeighbour
 * Kind: descriptive
 * Subsystem: Actors / Groups
 * Confidence: medium
 * Behavior: Looks for a neighbour to push aside. It drops the group
 *   reference when the group object is being removed. Otherwise it walks the
 *   twelve members of the group and, for a member of one class that is closer
 *   than 1.37 on the ground, computes the offset that brings it to that
 *   distance. When the member accepts the push it is stored in the state and 1
 *   is returned; in all other cases 0.
 * Evidence: func_1B3CF0 starts the pushed state of a member and returns
 *   whether it was accepted. The class is tested by the signature 0x6A813BA3,
 *   whose name is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x163FB8; one complete USA placement
 */

/* LEVEL_02.REL:0x163FB8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} Class;

typedef struct {
    Object *object;
    char pad04[0x1C - 0x04];
} Member;

typedef struct {
    Member members[12];
} GroupState;

typedef struct {
    int pad00;
    Object *group;
} Settings;

typedef struct {
    char pad00[0x6C];
    Object *neighbour;
} State;

struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Class *class;
    char pad44[0x54 - 0x44];
    Settings *settings;
    void *state;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
};

extern float sqrtf(float x);
extern int func_1B3CF0(Object *object, Object *source, Vec3 *offset);

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

int func_163FB8(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;
    unsigned int i;

    if (settings->group == 0)
        return 0;
    if (settings->group->flags & 6) {
        settings->group = 0;
        return 0;
    }
    for (i = 0; i < 12; i++) {
        Object *other = ((GroupState *)settings->group->state)->members[i].object;
        Vec3 offset;
        float square;
        float scale;

        if (other == 0 || other->class->id != 0x6A813BA3)
            continue;
        Subtract(&offset, &object->position, &other->position);
        square = offset.x * offset.x + offset.z * offset.z;
        if (square <= 1.8769f) {
            scale = 1.0f - 1.37f / Sqrt(square);
            offset.x *= scale;
            offset.z *= scale;
            if (func_1B3CF0(other, object, &offset)) {
                state->neighbour = other;
                return 1;
            }
        }
    }
    return 0;
}
