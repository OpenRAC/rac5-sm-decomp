/* LEVEL_09.REL 0x161098..0x1613A0 (exclusive).
 * 792/776 linked bytes, first differing byte +0x4.
 * Review the lifetimes and aliasing of the two candidate position vectors.
 */
struct Entity;

struct EventTable {
    char leading[0x28];
    void (*on_move)(struct Entity *);
};

struct EntityClass {
    char leading[0x10];
    struct EventTable *events;
};

struct Vec2 {
    float x, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Entity {
    char leading[0x20];
    struct Vec4 axis;
    struct Vec4 position;
    struct EntityClass *class;
};

struct Query {
    struct Entity *entity;
    unsigned char *record;
};

extern void *clear_bytes(void *, int, unsigned int) __asm__("memset");
extern float sqrtf(float);
extern int func_02F468(unsigned char *, float *, int, float);

void func_161098(struct Query *first, struct Query *second,
                 struct Vec2 *offset, float squared_distance, float clearance)
{
    struct Vec2 from_first;
    struct Vec2 from_second;
    struct Vec2 correction;
    struct Vec4 candidate;
    float first_length, second_length;
    struct Query *selected;
    struct Query *other;
    void (*callback)(struct Entity *);

    clear_bytes(&from_first, 0, sizeof(from_first));
    from_first.x = ((float *)first->record)[0] - first->entity->position.x;
    from_first.z = ((float *)first->record)[1] - first->entity->position.z;
    first_length = from_first.x * from_first.x + from_first.z * from_first.z;
    clear_bytes(&from_second, 0, sizeof(from_second));
    from_second.x = ((float *)second->record)[0] - second->entity->position.x;
    from_second.z = ((float *)second->record)[1] - second->entity->position.z;
    second_length = from_second.x * from_second.x + from_second.z * from_second.z;

    if (squared_distance > 0.00001f) {
        float distance = sqrtf(squared_distance);
        float factor = (clearance - distance) / distance;
        offset->z *= factor;
        offset->x *= factor;
    } else {
        offset->x = clearance * first->entity->axis.x;
        offset->z = clearance * first->entity->axis.z;
    }

    if (first_length < second_length) {
        selected = second;
        other = first;
        correction.x = offset->x;
        correction.z = offset->z;
    } else {
        selected = first;
        other = second;
        correction.x = -offset->x;
        correction.z = -offset->z;
    }

    candidate.x = selected->entity->position.x + correction.x;
    candidate.y = selected->entity->position.y;
    candidate.z = selected->entity->position.z + correction.z;
    candidate.w = selected->entity->position.w;
    if (func_02F468(selected->record, &candidate.x, 1, 0.75f)) {
        selected->entity->position.x = candidate.x;
        selected->entity->position.y = candidate.y;
        selected->entity->position.z = candidate.z;
        selected->entity->position.w = candidate.w;
        callback = other->entity->class->events->on_move;
        if (callback != 0)
            callback(other->entity);
    } else {
        candidate.x = other->entity->position.x - correction.x;
        candidate.y = other->entity->position.y;
        candidate.z = other->entity->position.z - correction.z;
        candidate.w = other->entity->position.w;
        if (func_02F468(other->record, &candidate.x, 1, 0.75f)) {
            other->entity->position.x = candidate.x;
            other->entity->position.y = candidate.y;
            other->entity->position.z = candidate.z;
            other->entity->position.w = candidate.w;
            callback = other->entity->class->events->on_move;
            if (callback != 0)
                callback(other->entity);
        }
    }
}
