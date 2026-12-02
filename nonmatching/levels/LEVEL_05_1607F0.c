/* LEVEL_05.REL 0x1607F0, 776-byte body.
 * Tries moving the farther actor first. Both successful paths use the other actor for the callback.
 * The gnu-ee-trial-divpad route links 728 of 776 bytes, with 192 differing words from +0x4.
 * Recover the two-dimensional temporary lifetimes and duplicate callback tails before retrying the shifted sqrtf site.
 */
typedef struct {
    float x;
    float z;
} Horizontal;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Point;

typedef struct Actor Actor;
typedef struct {
    char pad00[0x28];
    void (*moved)(Actor *);
} ActorMethods;
typedef struct {
    char pad00[0x10];
    ActorMethods *methods;
} ActorClass;

struct Actor {
    char pad00[0x20];
    Point forward;
    Point position;
    ActorClass *actor_class;
};

typedef struct {
    Actor *actor;
    unsigned char *destination;
} Movement;

extern int func_02E5C8(unsigned char *, float *, int, float);
extern float sqrtf(float);
extern void *memset(void *, int, unsigned int);

void func_1607F0(Movement *first, Movement *second, Horizontal *delta,
                 float length_squared, float distance)
{
    Horizontal offset_first;
    Horizontal offset_second;
    Horizontal step;
    float position[4];
    Movement *move;
    Movement *other;
    float first_distance;
    float second_distance;

    memset(&offset_first, 0, sizeof(offset_first));
    offset_first.x = ((float *)first->destination)[0] - first->actor->position.x;
    offset_first.z = ((float *)first->destination)[1] - first->actor->position.z;
    first_distance = offset_first.x * offset_first.x + offset_first.z * offset_first.z;

    memset(&offset_second, 0, sizeof(offset_second));
    offset_second.x = ((float *)second->destination)[0] - second->actor->position.x;
    offset_second.z = ((float *)second->destination)[1] - second->actor->position.z;
    second_distance = offset_second.x * offset_second.x + offset_second.z * offset_second.z;

    if (length_squared > 1.0e-5f) {
        float length = sqrtf(length_squared);
        float scale = (distance - length) / length;
        delta->x *= scale;
        delta->z *= scale;
    } else {
        delta->x = distance * first->actor->forward.x;
        delta->z = distance * first->actor->forward.z;
    }

    if (first_distance < second_distance) {
        move = second;
        other = first;
        step.x = delta->x;
        step.z = delta->z;
    } else {
        move = first;
        other = second;
        step.x = -delta->x;
        step.z = -delta->z;
    }

    position[0] = move->actor->position.x;
    position[1] = move->actor->position.y;
    position[2] = move->actor->position.z;
    position[3] = move->actor->position.w;
    position[0] += step.x;
    position[2] += step.z;
    if (func_02E5C8(move->destination, position, 1, 0.75f)) {
        move->actor->position.x = position[0];
        move->actor->position.y = position[1];
        move->actor->position.z = position[2];
        move->actor->position.w = position[3];
    } else {
        position[0] = other->actor->position.x;
        position[1] = other->actor->position.y;
        position[2] = other->actor->position.z;
        position[3] = other->actor->position.w;
        position[0] -= step.x;
        position[2] -= step.z;
        if (!func_02E5C8(other->destination, position, 1, 0.75f))
            return;
        other->actor->position.x = position[0];
        other->actor->position.y = position[1];
        other->actor->position.z = position[2];
        other->actor->position.w = position[3];
    }

    /* The old implementation notifies the other actor on either success path. */
    if (other->actor->actor_class->methods->moved != 0)
        other->actor->actor_class->methods->moved(other->actor);
}
