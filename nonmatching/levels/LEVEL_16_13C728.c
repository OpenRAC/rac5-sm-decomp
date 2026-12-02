/* USA LEVEL_16.REL 0x13C728, 456-byte body.
 * Measured pinned links 424 bytes with 81 differing words.
 * The first differing byte is at +0x14.
 * Trace live argument forwarding in both callees and recover the original camera temporaries before retrying.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char prefix[4];
    Vec3 center;
} Bounds;

typedef struct Obj Obj;

typedef struct {
    char prefix[0x10];
    Obj *child;
} State;

struct Obj {
    char prefix[0x4c];
    Bounds *bounds;
    char padding50[4];
    State *state;
    char padding58[0xc];
    unsigned int flags;
    char padding68[0x18];
};

typedef struct {
    char prefix[0xc];
    Obj *objects;
    char padding10[0x20];
    unsigned int count;
} ObjectList;

extern char D_002E49A8[];
extern float D_001D2D38;
extern void func_185BE8(void *value);
extern void func_000BF0(int index);
extern char *func_000DD0(void);
extern void func_06F940(Obj *obj);
extern void func_13CA10(Obj *obj);

static inline int contains(const Bounds *bounds, const Vec3 *pos, float radiusSquared)
{
    if (bounds) {
        float x = pos->x - bounds->center.x;
        float y = pos->y - bounds->center.y;
        float z = pos->z - bounds->center.z;

        return x * x + y * y + z * z < radiusSquared;
    }
    return 0;
}

void func_13C728(ObjectList *list)
{
    char *camera0, *camera1;
    const Vec3 *pos0, *pos1;
    Obj *obj, *end;
    float radiusSquared;

    func_185BE8(D_002E49A8);
    func_000BF0(0);
    camera0 = func_000DD0();
    func_000BF0(1);
    camera1 = func_000DD0();

    if (camera0) {
        pos0 = (const Vec3 *)(camera0 + 0x30);
        pos1 = (const Vec3 *)(((unsigned int)camera1 + 0x30U));
        radiusSquared = D_001D2D38 * D_001D2D38;
        obj = list->objects;
        end = obj + list->count;
        for (; obj != end; ++obj) {
            if ((obj->flags & 7U) == 1U) {
                Bounds *bounds = obj->bounds;
                if (contains(bounds, pos0, radiusSquared) ||
                    contains(bounds, pos1, radiusSquared)) {
                    func_13CA10(obj);
                } else if (obj->state->child) {
                    State *state = obj->state;
                    func_06F940(state->child);
                    state->child = 0;
                }
            }
        }
    }
}
