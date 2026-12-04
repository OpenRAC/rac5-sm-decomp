/*
 * USA LEVEL_01.REL:0x1DB4E0, pinned -O2 -G0.
 * 312/316 linked bytes, 73 differing words,
 * first difference at +0x0.
 * Reopen when evidence can reconcile the returned pointer declaration and
 * recover the ordered float selection blocks.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[9];
    unsigned char state;
    char pad46[0x1E];
    unsigned int flags;
    char pad68[0x18];
} Object;

typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x20];
    int count;
} ObjectPool;

extern Object D_00235140;
extern Object *func_07C558(ObjectPool *pool, int kind, void *context, unsigned int mask);
extern void func_07C670(Object *object, int notify);
extern void func_07C7D0(char *object);

Object *func_1DB4E0(ObjectPool *pool, int kind, void *context)
{
    Object *object;
    Object *end;
    Object *choice = 0;
    float best = -1.0f;

    object = func_07C558(pool, kind, context, 0xFF);
    if (object != 0)
        return object;

    end = pool->objects + pool->count;
    for (object = pool->objects; object != end; object++) {
        float x, y, z;
        float distance;

        if ((unsigned int)(object->state - 3) < 3)
            continue;
        x = object->position.x - D_00235140.position.x;
        y = object->position.y - D_00235140.position.y;
        z = object->position.z - D_00235140.position.z;
        distance = (x * x + y * y) + z * z;
        if (best < distance)
            continue;
        best = distance;
        choice = object;
    }

    if (choice == 0)
        return 0;
    func_07C670(choice, 1);
    if (choice->flags & 6)
        func_07C7D0((char *)choice);
    return func_07C558(pool, kind, context, 0xFF);
}
