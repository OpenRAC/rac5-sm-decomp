/* USA LEVEL_05 0x18D390, pinned / gnu-ee-trial, -O2 -G0.
 * 212/212 linked bytes. Nine differing words start at +0x80 in flag-mask setup.
 * Recheck the flag storage type and register lifetimes across the drawing call. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3c[0x28];
    unsigned int flags;
} DrawObject;

extern int func_07C790(DrawObject *object, int unused, int flags, int mode);

void func_18D390(DrawObject *object, const Vec3 *normal, const Vec3 *origin, int flags)
{
    Vec3 delta;
    unsigned int old_bit;

    if (object != 0) {
        delta.x = object->position.x - origin->x;
        delta.y = object->position.y - origin->y;
        delta.z = object->position.z - origin->z;
        if (delta.x * normal->x + delta.y * normal->y + delta.z * normal->z > 0.0f) {
            old_bit = object->flags >> 5;
            object->flags &= ~0x20U;
            func_07C790(object, -1, flags, 0);
            object->flags = (object->flags & ~0x20U) | ((old_bit & 1U) << 5);
        }
    }
}
