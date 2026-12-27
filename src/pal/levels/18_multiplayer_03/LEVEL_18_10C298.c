/* RAC5 role
 * Symbol: func_10C298
 * Name: ReportSweptHits
 * Kind: descriptive
 * Subsystem: Weapons / Melee
 * Confidence: medium
 * Behavior: Bounds a chain of equal spheres, collects the scene objects near
 *   it and tests each one that can react, is not the ignored object and was
 *   not struck before. For every touched object, at most 32, it plays the
 *   owner's sound and calls the report handler with the object and the point.
 *   When the attack has not started its effect yet, it starts it at the first
 *   hit, or on even steps at the point where the averaged chain meets the
 *   level, and it increases the step count.
 * Evidence: func_085FD0 gathers the candidates from the two grids of
 *   D_001DE778, func_01CAE8 and func_0F2A68 test shapes and collision mesh,
 *   func_01CF08 tests the level, func_10CD68 starts particle effect 14. Which
 *   weapon calls it is not established.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x10D4E8
 */

/* LEVEL_18.REL:0x10D4E8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char count;
    char pad01[3];
    void *items;
} Shapes;

typedef struct {
    char pad00[0x10];
    Shapes *shapes;
    void *mesh;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x18];
    void *handler;
} Model;

typedef struct {
    char pad00[0x40];
    Model *model;
    unsigned char part;
} Object;

typedef struct {
    int pad00;
    Object *object;
} Entry;

typedef struct {
    char pad00[0x68];
} Cell;

typedef struct {
    Object *struck[49];
    char padC4[2];
    unsigned char count;
    unsigned char steps;
    char padC8;
    unsigned char started;
} Attack;

typedef struct {
    char pad00[8];
    int (*report)(void *owner, Object *object, Vec3 *position);
} Handler;

typedef struct {
    Object *object;
    float x, y, z;
} Hit;

extern Entry **D_001DE848;
extern Cell D_001DE778[2];

extern void func_0F9ED0(Vec3 *low, Vec3 *high, Vec3 *point, float radius);
extern int func_085FD0(Entry **list, Cell *cell, Vec3 *low, Vec3 *high, int a, int b);
extern int func_01CAE8(Vec3 *point, float radius, void *items, int count, Object *object);
extern int func_0F2A68(Vec3 *point, float radius, void *mesh, Object *object);
extern void func_10CFA8(void *owner);
extern void func_10CD68(void *owner, Vec4 *position);
extern int func_01CF08(Vec4 *surface, Vec4 *outside, Vec4 *point, int a, int b, float radius);

static __inline__ Entry **Gather(Entry **list, Vec3 *low, Vec3 *high, int a, int b)
{
    Cell *cell = D_001DE778;

    do {
        list += func_085FD0(list, cell, low, high, a, b);
        cell++;
    } while (cell < D_001DE778 + 2);
    return list;
}

static __inline__ void Set(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void AddScaled(Vec4 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

void func_10C298(Attack *attack, void *owner, Object *ignore, Vec3 *points, unsigned int count, Handler *handler, float radius)
{
    Vec4 start;
    Vec4 low;
    Vec4 high;
    Hit hits[32];
    Vec4 outside;
    Vec4 center;
    Entry **list;
    Entry **first;
    Hit *found;
    Vec3 *point;
    Entry **p;
    Entry **end;
    unsigned int n;
    unsigned int i;

    low.x = points[0].x - radius;
    low.y = points[0].y - radius;
    low.z = points[0].z - radius;
    high.x = points[0].x + radius;
    high.y = points[0].y + radius;
    high.z = points[0].z + radius;
    for (i = 1; i < count; i++)
        func_0F9ED0((Vec3 *)&low, (Vec3 *)&high, &points[i], radius);
    first = D_001DE848;
    found = hits;
    list = Gather(first, (Vec3 *)&low, (Vec3 *)&high, 0x129, 0x101);
    p = D_001DE848;
    end = p + (list - D_001DE848);
    n = 0;
    for (; p != end; p++) {
        Object *object = (*p)->object;
        Part *part;
        unsigned int j;

        if (object->model->handler == 0)
            continue;
        if (object == ignore)
            continue;
        for (j = 0; j < attack->count; j++) {
            if (attack->struck[j] == object)
                goto next;
        }
        part = &object->model->parts[object->part];
        if (part->shapes) {
            Shapes *shapes = part->shapes;
            unsigned int k;

            for (k = 0; k < count; k++) {
                if ((unsigned char)func_01CAE8(&points[k], radius, shapes->items, shapes->count, object)) {
                    if (n < 32) {
                        point = &points[k];
                        hits[n].object = object;
                        *(Vec3 *)&hits[n].x = *point;
                        n++;
                    }
                    break;
                }
            }
        } else {
            void *mesh = part->mesh;
            unsigned int k;

            for (k = 0; k < count; k++) {
                if (func_0F2A68(&points[k], radius, mesh, object)) {
                    if (n < 32) {
                        point = &points[k];
                        hits[n].object = object;
                        *(Vec3 *)&hits[n].x = *point;
                        n++;
                    }
                    break;
                }
            }
        }
    next:;
    }
    {
        Hit *hit = found;
        Hit *last = found + n;

        for (; hit != last; hit++) {
            func_10CFA8(owner);
            handler->report(owner, hit->object, (Vec3 *)&hit->x);
        }
    }
    if (n != 0)
        Set(&start, hits[0].x, hits[0].y, hits[0].z, 1.0f);
    if (!attack->started) {
        if (attack->count) {
            func_10CD68(owner, &start);
            attack->started = 1;
        } else {
            float weight = 1.0f / (float)count;
            unsigned int k;

            center.x = weight * points[0].x;
            center.y = weight * points[0].y;
            center.z = weight * points[0].z;
            for (k = 1; k < count; k++) {
                AddScaled(&center, &points[k], weight);
            }
            center.w = 0.3f;
            if (func_01CF08(&center, &outside, &center, 0x28, 0, center.w)) {
                func_10CFA8(owner);
                func_10CD68(owner, &outside);
                attack->started = 1;
            }
        }
    }
    attack->steps++;
}
