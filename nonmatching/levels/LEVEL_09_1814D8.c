/* USA LEVEL_09.REL at 0x1814D8. pinned linked 1640/1656 bytes.
 * 409 differing words. First difference +0x04.
 * Corroborate the platform controller's update table and compare live child-count reloads across callback calls.
 */

typedef struct { float x, y, z, w; } Vec4;
typedef struct Object Object;
typedef struct {
    char pad00[0x28];
    void (*update)(Object *object);
} Methods;
typedef struct {
    char pad00[0x10];
    Methods *methods;
} Model;
typedef struct {
    Object *items[8];
    unsigned char pad20, count;
} Group;
typedef struct {
    char pad00[0x54];
    Group *group;
    char pad58[0xC];
    unsigned int flags;
} Controller;
typedef struct {
    Object *upper_volume;
    Object *lower_volume;
    Controller *lower_group;
    Controller *upper_group;
    Object *lower_link;
    Object *upper_link;
} Params;
struct Object {
    char pad00[0x30];
    Vec4 position;
    Model *model;
    char pad44;
    unsigned char mode, phase;
    char pad47[0xD];
    Params *params;
    char pad58[0xC];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern Object *D_0021CBF4;
extern unsigned int func_026410(int index, unsigned char mask);
extern void func_026488(int index, unsigned char set, unsigned char clear);
extern void func_079108(Object *object, int notify);
extern const Vec4 *func_019740(void);
extern void func_019710(Vec4 *position);
extern int func_0810E8(Object *volume, const Vec4 *position);
extern int func_181B50(Object *object, int direction);

static __inline__ Object *ActiveItem(Controller *controller, unsigned int i)
{
    Object *item = controller->group->items[(unsigned char)i];
    return item->flags & 1 ? item : 0;
}

static __inline__ void ClearStops(Controller **slot)
{
    unsigned int i;
    for (i = 0; i < (*slot)->group->count; ++i) {
        Object *item = ActiveItem(*slot, i);
        if (item != 0)
            item->flags &= ~0x420u;
    }
}

static __inline__ void MoveItems(Object *object, Controller **slot)
{
    unsigned int i;
    for (i = 0; i < (*slot)->group->count; ++i) {
        Object *item = ActiveItem(*slot, i);
        if (item != 0) {
            const Methods *methods = item->model->methods;
            item->position.y = object->position.y;
            if (methods->update != 0)
                methods->update(item);
        }
    }
}

static __inline__ void SetMode(Object *object, unsigned char mode)
{
    object->timer = 0.0f;
    object->mode = mode;
    object->phase = 0;
}

void func_1814D8(Object *object)
{
    Params *params = object->params;
    unsigned char mode = object->mode;

    if (mode == 0) {
        unsigned int lower = params->lower_group->group->count;
        unsigned int upper = params->upper_group->group->count;
        unsigned int count = lower < upper ? upper : lower;
        unsigned int i;

        if (func_026410(0x2E, 0xFF)) {
            for (i = 0; i < count; ++i) {
                Object *item;
                if (i < lower) {
                    item = ActiveItem(params->lower_group, i);
                    if (item != 0) {
                        item->flags |= 0x20000;
                        func_079108(item, 0);
                    }
                }
                if (i < upper) {
                    item = ActiveItem(params->upper_group, i);
                    if (item != 0) {
                        item->flags |= 0x20000;
                        func_079108(item, 0);
                    }
                }
            }
            object->mode = 5;
        } else {
            for (i = 0; i < count; ++i) {
                Object *item;
                if (i < lower) {
                    item = ActiveItem(params->lower_group, i);
                    if (item != 0)
                        item->flags |= 0x420;
                }
                if (i < upper) {
                    item = ActiveItem(params->upper_group, i);
                    if (item != 0)
                        item->flags |= 0x420;
                }
            }
            object->mode = 1;
        }
    } else if (mode == 1) {
        const Vec4 *position = func_019740();
        if (func_0810E8(params->lower_volume, position)) {
            ClearStops(&params->lower_group);
            SetMode(object, 2);
        }
    } else if (mode == 2) {
        if (object->phase == 0) {
            if (func_181B50(object, 0)) {
                object->phase = 1;
                params->lower_link->flags &= ~0x10u;
            } else {
                MoveItems(object, &params->lower_group);
            }
        } else if (object->phase == 1 && !(params->lower_group->flags & 1)) {
            SetMode(object, 3);
        }
    } else if (mode == 3) {
        if (object->phase == 0) {
            const Vec4 *position = func_019740();
            if (!func_0810E8(params->upper_volume, position))
                object->phase = 1;
        } else {
            const Vec4 *position = func_019740();
            if (func_0810E8(params->upper_volume, position)) {
                object->phase = 0;
            } else if (func_181B50(object, 1)) {
                ClearStops(&params->upper_group);
                SetMode(object, 4);
            }
        }
    } else if (mode == 4) {
        if (object->phase == 0) {
            if (func_181B50(object, 0)) {
                object->phase = 1;
                params->upper_link->flags &= ~0x10u;
            } else {
                MoveItems(object, &params->upper_group);
            }
        } else if (object->phase == 1 && !(params->upper_group->flags & 1)) {
            func_026488(0x2E, 1, 0xFF);
            object->phase = 0;
            object->mode = 5;
        }
    } else if (mode == 5) {
        Vec4 position;
        unsigned char next;
        func_019710(&position);
        if (position.y <= 10.0f) {
            if (object->phase == 0 && D_0021CBF4 != object)
                return;
            next = object->phase == 0 ? 6 : 7;
        } else if (position.y >= 10.0f) {
            if (object->phase == 1 && D_0021CBF4 != object)
                return;
            next = object->phase == 1 ? 7 : 6;
        } else {
            return;
        }
        object->timer = 0.0f;
        object->mode = next;
    } else if (mode == 6 || mode == 7) {
        func_181B50(object, mode == 6);
        if (object->timer >= 2.0f)
            object->mode = 5;
    }
}
