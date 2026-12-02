/* USA LEVEL_16:0x163C00. Forward a hit through a linked object.
 *
 * The first difference is in the entry register saves. Revisit the lowered
 * raised-point calculation and call lifetimes once the linked-object ABI is
 * verified at every placement.
 * The default link emits 676 of 708 bytes, with 158 differing words from +0x4.
 */
typedef struct Object Object;

typedef struct Class {
    char pad0[0x24];
    unsigned int id;
    char pad28[0x3F - 0x28];
    unsigned char kind;
} Class;

typedef struct Link {
    Object *object;
} Link;

struct Object {
    char pad0[0x10];
    float up[4];
    char pad20[0x10];
    float position[4];
    Class *class_info;
    char pad44[0x14];
    Link *link;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x96C - 0x68];
    float hit_timer;
    char pad970[0xFDC - 0x970];
    unsigned short collision_flags;
};

extern int func_0247D0(float *origin, float *point);
extern int func_0383A8(char *object);
extern int func_163F38(char *object);
extern int func_0383B8(Object *target, Object *source);
extern int func_037458(Object *target, int event, int element,
                       const float *point, const float *normal, Object *source, float damage);
extern void func_163EC8(char *object, int element);
extern void func_116FE8(void *object, void *target, char *source, int unused);
extern void func_117268(char *object);

static __inline__ void RaisedPoint(float *out, const Object *object)
{
    out[0] = object->position[0];
    out[1] = object->position[1];
    out[2] = object->position[2];
    out[0] += object->up[0] * 0.6f;
    out[1] += object->up[1] * 0.6f;
    out[2] += object->up[2] * 0.6f;
}

int func_163C00(Object *object, int event, int element, const float *point,
                const float *normal, Object *source, float damage)
{
    Link *link = object->link;
    int forced;
    int linked_source;

    if (!link->object)
        return 0;
    if (!source)
        return 1;
    if (source->class_info->id == 0x93AC39D8u) {
        float origin[4];
        float target[4];
        Object *source_object = source->link->object;
        unsigned char result;

        RaisedPoint(origin, source_object);
        RaisedPoint(target, link->object);
        source_object->collision_flags |= 8;
        result = func_0247D0(origin, target);
        source_object->collision_flags &= ~8;
        if (!result)
            return 0;
    }
    forced = func_0383A8((char *)link->object) != 0 || (object->flags & 8) != 0;
    linked_source = source->class_info->kind == 11 || source->class_info->kind == 13 ||
        func_163F38((char *)source) != 0;
    if (linked_source && source->link->object && !func_0383B8(link->object, source))
        return 0;

    func_037458(link->object, event, element, point, normal, source, damage);
    if (linked_source)
        func_163EC8((char *)object, element);
    if (forced || link->object->hit_timer == 0.0f)
        return 2;

    if (linked_source) {
        Object *owner = source->link->object;
        if (owner)
            func_116FE8(owner, link->object, (char *)source, 0);
    } else if (source != object) {
        func_117268((char *)link->object);
    }
    object->flags |= 8;
    return 3;
}
