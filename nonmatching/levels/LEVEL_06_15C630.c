/* USA LEVEL_06.REL at 0x15C630, gnu-ee-trial-divpad / gnu-ee-trial.
 * Linked 752/776 bytes. 194 differing words, first at +0x0.
 * Revisit branch-local vector lifetimes, the two clear call sites, and floating-point comparison scheduling.
 */

typedef struct Object Object;
typedef struct {
    char pad00[0x28];
    void (*moved)(Object *);
} MoveCallbacks;

typedef struct {
    char pad00[0x10];
    MoveCallbacks *callbacks;
} ObjectClass;

struct Object {
    char pad00[0x20];
    float direction[4];
    float position[4];
    ObjectClass *class_info;
};

typedef struct {
    Object *object;
    unsigned char *limits;
} Entry;

typedef struct {
    float x, z;
} Offset;

extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern int func_02EC38(unsigned char *, float *, int, float);

static __inline__ float displacement(Offset *delta, const Entry *entry)
{
    const float *aim = (const float *)entry->limits;
    const float *position = entry->object->position;
    memset(delta, 0, sizeof(*delta));
    delta->x = aim[0] - position[0];
    delta->z = aim[1] - position[2];
    return delta->x * delta->x + delta->z * delta->z;
}

static __inline__ void copy_position(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_15C630(Entry *first, Entry *second, Offset *offset,
                 float distance_sq, float radius)
{
    Offset first_delta;
    Offset second_delta;
    Offset step;
    float trial[4];
    Entry *move;
    Entry *other;
    Object *notify;
    float first_sq = displacement(&first_delta, first);
    float second_sq = displacement(&second_delta, second);

    if (distance_sq > 0.00001f) {
        float distance = sqrtf(distance_sq);
        float scale = (radius - distance) / distance;
        offset->z *= scale;
        offset->x *= scale;
    } else {
        offset->x = radius * first->object->direction[0];
        offset->z = radius * first->object->direction[2];
    }

    if (first_sq < second_sq) {
        step = *offset;
        move = second;
        other = first;
    } else {
        step.z = -offset->z;
        step.x = -offset->x;
        move = first;
        other = second;
    }

    copy_position(trial, move->object->position);
    trial[0] += step.x;
    trial[2] += step.z;
    if (func_02EC38(move->limits, trial, 1, 0.75f)) {
        copy_position(move->object->position, trial);
    } else {
        copy_position(trial, other->object->position);
        trial[0] -= step.x;
        trial[2] -= step.z;
        if (!func_02EC38(other->limits, trial, 1, 0.75f))
            return;
        copy_position(other->object->position, trial);
    }

    notify = other->object;
    if (notify->class_info->callbacks->moved != 0)
        notify->class_info->callbacks->moved(notify);
}
