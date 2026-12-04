/* LEVEL_04.REL:0x075A00, isolated USA measurement.
 * The pinned compiler and SN link emit 92 bytes for
 * the 112-byte body, with 28 differing words.
 * First byte difference: +0x0.
 * Revisit when the aggregate views explain the address setup and the second anchor load.
 */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    unsigned char pad_00[0xC];
    Vec3 origin;
    unsigned char pad_18[8];
    Vec3 destination;
    unsigned char pad_2C[0xC];
    const Vec3 *anchor;
    unsigned char pad_3C[8];
    Vec3 offset;
} Effect;

void func_075A00(Effect *effect)
{
    const Vec3 *anchor;
    if (!effect)
        return;
    anchor = effect->anchor;
    effect->origin.x = anchor->x;
    effect->origin.y = anchor->y;
    effect->origin.z = anchor->z;
    anchor = effect->anchor;
    effect->destination.x = anchor->x + effect->offset.x;
    effect->destination.y = anchor->y + effect->offset.y;
    effect->destination.z = anchor->z + effect->offset.z;
}
