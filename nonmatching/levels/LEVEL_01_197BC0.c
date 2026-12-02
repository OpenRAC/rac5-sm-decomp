/* USA LEVEL_01.REL:0x197BC0, 544-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0. Linked 528 bytes,
 * 111 differing words, first at +0x20. No matching credit.
 * The query consumes the incoming radius.
 * The reaction gets the item position, direction and owner.
 * Reopen with the callback reload and normalization flow established before changing the FP route.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Item Item;

typedef struct ItemClass {
    char pad_00[0x20];
    int (*react)(Item *item, int element, int hit_class,
                 const Vec3 *source, float scale, const Vec3 *direction,
                 Item *owner);
} ItemClass;

struct Item {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    ItemClass *cls;
};

typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct OwnerState {
    char pad_00[0x59C];
    Item *owner;
} OwnerState;

extern DamageInfo D_00218D58[];
extern OwnerState D_00235140;
extern unsigned int func_01C3E8(Item **out, int cap, const Vec3 *at,
                                 int mask, int flags, int filter,
                                 int enabled, float radius);
extern float sqrtf(float value);
extern long long func_074128(char *item);
extern void func_074340(int item, int attack, int a, int b, float scale);

void func_197BC0(const Vec3 *at, float radius)
{
    Item *items[32];
    unsigned int count;
    unsigned int index;
    OwnerState *state;
    DamageInfo *table;

    count = func_01C3E8(items, 32, at, 0x129, 0x101, 6, 1, radius);
    state = &D_00235140;
    table = D_00218D58;
    for (index = 0; index < count; ++index) {
        Item *item = items[index];
        const Vec3 *source;
        ItemClass *cls = item->cls;
        Vec3 direction;
        float length_squared;
        float inverse;
        int result;

        if (cls == 0 || cls->react == 0)
            continue;

        source = &item->pos;
        direction.x = at->x - source->x;
        direction.y = at->y - source->y;
        direction.z = at->z - source->z;
        length_squared = direction.x * direction.x +
                         direction.y * direction.y +
                         direction.z * direction.z;
        if (!(length_squared < 0x1p-22f)) {
            inverse = 1.0f / sqrtf(length_squared);
            direction.x *= inverse;
            direction.y *= inverse;
            direction.z *= inverse;
        }

        cls = item->cls;
        if (cls->react != 0) {
            DamageInfo *info = &table[252];
            float scale;

            if (info->kind < 0)
                scale = info->damage;
            else if (info->kind < 2)
                scale = info->damage;
            else if (info->kind == 2)
                scale = info->damage * 0.5f;
            else
                scale = info->damage;

            result = cls->react(item, info->element, info->hit_class,
                                source, scale, &direction, state->owner);
        } else {
            result = -1;
        }

        if (func_074128((char *)item) && result != 0)
            func_074340((int)item, 253, 0, 0, 0.0f);
    }
}
