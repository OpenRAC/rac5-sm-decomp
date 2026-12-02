/* USA LEVEL_04.REL body at 0x1C6840. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 492 of 572 bytes, 139 differing words.
 * First differing word at +0x4 in the representative placement.
 * Recover the original aliasing and plane-selection expression boundaries.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned int count;
    unsigned int index;
} DrawState;

typedef struct Obj {
    Vec3 lateral;
    char unknown_0c[0x14];
    float v20[3];
    float pad2C;
    float v30[3];
    char unknown_3c[0x18];
    DrawState *drawState;
} Obj;

extern unsigned int D_002225E4;
extern int func_029E98(unsigned int bit);
extern void func_0A0978(Vec3 *pos, unsigned int flags, int color, int mode,
                       float width, float height, float low, float high, float f0, float f1);

void func_1C6840(Obj *o)
{
    unsigned int limit = 9;
    unsigned int index = *(limit < o->drawState->index ? &limit : &o->drawState->index);
    float low = (float)index * 0.1f;
    float high = low + 0.1f;
    Vec3 first;
    Vec3 second;
    float y;

    if (func_029E98(4)) {
        float swap = low;
        low = high;
        high = swap;
    }

    first.x = o->v30[0] + o->lateral.x * 1.15f;
    first.y = o->v30[1] + o->lateral.y * 1.15f;
    first.z = o->v30[2] + o->lateral.z * 1.15f;
    second.x = o->v30[0] + o->lateral.x * -1.15f;
    second.y = o->v30[1] + o->lateral.y * -1.15f;
    second.z = o->v30[2] + o->lateral.z * -1.15f;
    first.x += o->v20[0] * 0.0f;
    first.z += o->v20[2] * 0.0f;
    second.x += o->v20[0] * 0.0f;
    second.y += o->v20[1] * 0.0f;
    second.z += o->v20[2] * 0.0f;
    y = second.y + 0.5f;
    first.y = y;
    second.y = y;
    func_0A0978(&first, D_002225E4, 0xFF0000FF, 0, 0.5f, 0.5f, low, high, 0.0f, 1.0f);
    func_0A0978(&second, D_002225E4, 0xFF0000FF, 0, 0.5f, 0.5f, low, high, 0.0f, 1.0f);
}
