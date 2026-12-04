/* LEVEL_04.REL 0x178520. Isolated gnu-ee-trial-divpad link gives 684/776
 * bytes and 127 differing words from +0x0. Pair separation tests two
 * candidate positions and runs the selected actor's position callback. Both
 * memset calls and sqrtf retain their named import sites. Recover the
 * vector temporary lifetimes and the separate position commit branches.
 */
struct Position {
    float x;
    float y;
    float z;
    float w;
};

struct Actor;

struct ActorMethods {
    char prefix[0x28];
    void (*position_changed)(struct Actor *);
};

struct ActorClass {
    char prefix[0x10];
    const struct ActorMethods *methods;
};

struct Actor {
    char prefix[0x20];
    struct Position side;
    struct Position position;
    const struct ActorClass *class_data;
};

struct PairMember {
    struct Actor *actor;
    unsigned char *query;
};

extern void *clear_pair(void *, int, unsigned int) __asm__("memset");
extern float sqrtf(float);
extern int func_030460(unsigned char *, float *, int, float);

void func_178520(struct PairMember *first, struct PairMember *second,
                 float *difference, float distance_squared, float distance)
{
    float first_delta[2];
    float second_delta[2];
    float first_length;
    float second_length;
    float offset_x;
    float offset_z;
    struct PairMember *preferred;
    struct PairMember *other;
    struct Actor *moved;
    union {
        struct Position position;
        float component[4];
    } probe;

    clear_pair(first_delta, 0, sizeof(first_delta));
    first_delta[0] = ((float *)first->query)[0] - first->actor->position.x;
    first_delta[1] = ((float *)first->query)[1] - first->actor->position.z;
    first_length = first_delta[0] * first_delta[0] + first_delta[1] * first_delta[1];

    clear_pair(second_delta, 0, sizeof(second_delta));
    second_delta[0] = ((float *)second->query)[0] - second->actor->position.x;
    second_delta[1] = ((float *)second->query)[1] - second->actor->position.z;
    second_length = second_delta[0] * second_delta[0] + second_delta[1] * second_delta[1];

    if (distance_squared > 0.00001f) {
        float length = sqrtf(distance_squared);
        float scale = (distance - length) / length;
        difference[1] *= scale;
        difference[0] *= scale;
    } else {
        difference[0] = distance * first->actor->side.x;
        difference[1] = distance * first->actor->side.z;
    }

    if (first_length < second_length) {
        preferred = second;
        other = first;
        offset_x = difference[0];
        offset_z = difference[1];
    } else {
        preferred = first;
        other = second;
        offset_x = -difference[0];
        offset_z = -difference[1];
    }

    probe.position = preferred->actor->position;
    probe.position.x += offset_x;
    probe.position.z += offset_z;
    if (func_030460(preferred->query, probe.component, 1, 0.75f)) {
        moved = preferred->actor;
    } else {
        probe.position = other->actor->position;
        probe.position.x -= offset_x;
        probe.position.z -= offset_z;
        if (!func_030460(other->query, probe.component, 1, 0.75f))
            return;
        moved = other->actor;
    }

    moved->position = probe.position;
    if (moved->class_data->methods->position_changed != 0)
        moved->class_data->methods->position_changed(moved);
}
