/* USA LEVEL_17.REL:0x144988.
 * Pinned -O2 -G0 SN link: 772/776 bytes, 131 differing words. First byte
 * differs at +0x8.
 * The first successful push notifies the other contact, as in the retail
 * callback path. Both explicit memset sites and sqrtf preserve their
 * original import relocations. Recover the saved-register allocation and
 * stack vector lifetimes.
 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

struct Actor;

typedef struct {
    char pad_00[0x28];
    void (*moved)(struct Actor *);
} ActorCallbacks;

typedef struct {
    char pad_00[0x10];
    ActorCallbacks *callbacks;
} ActorClass;

typedef struct Actor {
    char pad_00[0x20];
    Vec4 direction;
    Vec4 position;
    ActorClass *klass;
} Actor;

typedef struct {
    Actor *actor;
    unsigned char *collision;
} Contact;

extern void *clear_memory(void *dest, int value, unsigned int size) __asm__("memset");
extern float sqrtf(float x);
extern int func_02E100(unsigned char *collision, float *position, int check, float tolerance);

static __inline__ void update_position(Actor *moved, Vec4 *position, Actor *notify)
{
    void (*callback)(Actor *);

    moved->position.x = position->x;
    moved->position.y = position->y;
    moved->position.z = position->z;
    moved->position.w = position->w;
    callback = notify->klass->callbacks->moved;
    if (callback)
        callback(notify);
}

void func_144988(Contact *first, Contact *second, Vec2 *push, float distance_squared, float gap)
{
    Vec2 delta_first, delta_second, offset;
    float squared_first, squared_second, scale;
    Vec4 position;
    Contact *primary, *secondary;

    clear_memory(&delta_first, 0, sizeof(delta_first));
    delta_first.x = ((float *)first->collision)[0] - first->actor->position.x;
    delta_first.z = ((float *)first->collision)[1] - first->actor->position.z;
    squared_first = delta_first.x * delta_first.x + delta_first.z * delta_first.z;

    clear_memory(&delta_second, 0, sizeof(delta_second));
    delta_second.x = ((float *)second->collision)[0] - second->actor->position.x;
    delta_second.z = ((float *)second->collision)[1] - second->actor->position.z;
    squared_second = delta_second.x * delta_second.x + delta_second.z * delta_second.z;

    if (distance_squared > 0.00001f) {
        float distance = sqrtf(distance_squared);
        scale = (gap - distance) / distance;
        push->z *= scale;
        push->x *= scale;
    } else {
        push->x = gap * first->actor->direction.x;
        push->z = gap * first->actor->direction.z;
    }

    if (squared_first < squared_second) {
        primary = first;
        secondary = second;
        offset = *push;
    } else {
        primary = second;
        secondary = first;
        offset.x = -push->x;
        offset.z = -push->z;
    }

    position = secondary->actor->position;
    position.x += offset.x;
    position.z += offset.z;
    if (func_02E100(secondary->collision, &position.x, 1, 0.75f)) {
        update_position(secondary->actor, &position, primary->actor);
    } else {
        position = primary->actor->position;
        position.x -= offset.x;
        position.z -= offset.z;
        if (func_02E100(primary->collision, &position.x, 1, 0.75f))
            update_position(primary->actor, &position, primary->actor);
    }
}
