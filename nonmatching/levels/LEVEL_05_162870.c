/* USA LEVEL_05.REL body at 0x162870. Retained C reconstruction.
 * Linked using the gnu-ee-trial-divpad compiler route and GNU EE as.
 * 644 of 672 bytes, 151 differing words.
 * First differing word at +0x30 in the representative placement.
 * Resolve the forwarded callback contract before revisiting the sqrtf schedule.
 */
typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Object *child;
    char unknown_04[4];
    float position[3];
    float forward[3];
    unsigned char kind;
    char unknown_21[3];
    unsigned int timer;
} ChildEntry;

struct Object {
    Vec4 right, up, forward, position;
    char unknown_40[5];
    unsigned char kind;
    char unknown_46[0x12];
    ChildEntry *children;
    char unknown_5c[8];
    unsigned int flags;
};

extern const Vec4 D_00206D88;
extern void func_079CF8(Object *object, int notify);
extern int func_079EA8(Object *object, int *code);
extern int func_079F48(Object *object);
extern void func_07E378(int code);
extern void func_07FB30(Object *object);
extern void func_07FF08(int code, int status);
extern float sqrtf(float);

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

void func_162870(Object *object, int index)
{
    ChildEntry *entry = &object->children[(unsigned char)index];
    Object *child;
    int code;
    int status;
    float len2;

    entry->timer = 0;
    if (object->flags & 8) {
        func_079CF8(entry->child, 1);
        return;
    }

    code = 0x400;
    status = func_079EA8(entry->child, &code);
    func_07E378(func_079F48(entry->child));
    func_07FB30(entry->child);
    entry->child->flags &= ~0x20000;
    func_07FF08(code, status);
    entry->child->kind = entry->kind;
    child = entry->child;
    child->position.x = entry->position[0];
    child->position.y = entry->position[1];
    child->position.z = entry->position[2];
    child = entry->child;
    child->forward.x = entry->forward[0];
    child->forward.y = entry->forward[1];
    child->forward.z = entry->forward[2];

    child = entry->child;
    Cross(&child->right, &D_00206D88, &child->forward);
    len2 = child->right.x * child->right.x + child->right.y * child->right.y
         + child->right.z * child->right.z;
    if (!(len2 < 0.0000002384185791015625f)) {
        float inv = 1.0f / sqrtf(len2);
        child->right.x *= inv;
        child->right.y *= inv;
        child->right.z *= inv;
    }
    Cross(&child->up, &child->forward, &child->right);
    entry->child->flags |= 0x20;
    entry->child->flags |= 0x10;
    entry->child->flags &= ~(0x08000000 | 0x40);
}
