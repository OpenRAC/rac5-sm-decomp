/* LEVEL_07.REL:0x175A60.
 * Resolves horizontal separation and tests the preferred correction before the fallback.
 * pinned / gnu-ee-trial links 752 of 776 bytes.
 * 192 differing words, first at +0x0.
 * A successful preferred move updates the other actor's callback in retail.
 * Reopen by reviewing the following condition.
 * Recover inline vector-temporary lifetimes and the square-root fallback call site.
 */
extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern int func_030940(unsigned char *, float *, int, float);

struct Actor;

struct MovementCallbacks {
    char pad00[0x28];
    void (*position_changed)(struct Actor *);
};

struct MovementClass {
    char pad00[0x10];
    const struct MovementCallbacks *callbacks;
};

struct Actor {
    char pad00[0x20];
    float forward[4];
    float position[4];
    const struct MovementClass *movement;
};

struct Contact {
    struct Actor *actor;
    unsigned char *constraint;
};

struct Horizontal {
    float x;
    float z;
};

static __inline__ float distance_squared(const struct Contact *contact)
{
    struct Horizontal displacement;
    const float *position;

    memset(&displacement, 0, sizeof(displacement));
    position = contact->actor->position;
    displacement.x = ((const float *)contact->constraint)[0] - position[0];
    displacement.z = ((const float *)contact->constraint)[1] - position[2];
    return displacement.x * displacement.x + displacement.z * displacement.z;
}

static __inline__ void update_position(struct Contact *moved,
                                       struct Contact *notified,
                                       const float *position)
{
    void (*changed)(struct Actor *);
    struct Actor *actor;

    moved->actor->position[0] = position[0];
    moved->actor->position[1] = position[1];
    moved->actor->position[2] = position[2];
    moved->actor->position[3] = position[3];
    actor = notified->actor;
    changed = actor->movement->callbacks->position_changed;
    if (changed)
        changed(actor);
}

void func_175A60(struct Contact *first, struct Contact *second,
                  struct Horizontal *normal, float distance_squared_value,
                  float required_distance)
{
    float first_length = distance_squared(first);
    float second_length = distance_squared(second);
    struct Horizontal movement;
    struct Contact *preferred;
    struct Contact *other;
    const float *old;
    float position[4];

    if (distance_squared_value > 0.00001f) {
        float distance = sqrtf(distance_squared_value);
        float scale = (required_distance - distance) / distance;

        normal->z *= scale;
        normal->x *= scale;
    } else {
        normal->x = required_distance * first->actor->forward[0];
        normal->z = required_distance * first->actor->forward[2];
    }

    if (first_length < second_length) {
        preferred = second;
        other = first;
        movement = *normal;
    } else {
        preferred = first;
        other = second;
        movement.z = -normal->z;
        movement.x = -normal->x;
    }

    old = preferred->actor->position;
    position[0] = old[0];
    position[1] = old[1];
    position[2] = old[2];
    position[3] = old[3];
    position[0] += movement.x;
    position[2] += movement.z;
    if (func_030940(preferred->constraint, position, 1, 0.75f)) {
        update_position(preferred, other, position);
    } else {
        old = other->actor->position;
        position[0] = old[0];
        position[1] = old[1];
        position[2] = old[2];
        position[3] = old[3];
        position[0] -= movement.x;
        position[2] -= movement.z;
        if (func_030940(other->constraint, position, 1, 0.75f))
            update_position(other, other, position);
    }
}
