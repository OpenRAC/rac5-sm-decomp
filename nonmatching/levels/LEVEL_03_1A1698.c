/* USA LEVEL_03.REL:0x1A1698. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 208/244 bytes, 59 differing words, first at
 * +0x4. Recover the original vector-delta temporary and its lifetime with
 * the state lookup.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x3C];
    char *sound;
} Info;

typedef struct {
    char pad00[0x20];
    float plane_x;
    char pad24[4];
    float plane_w;
    char pad2C[4];
    Vec4 pos;
    char pad40[0x14];
    Info *info;
} Obj;

typedef struct EffectObj EffectObj;

extern int func_07CC20(char *obj);
extern void func_080918(char *sound);
extern void func_07CB08(EffectObj *obj, unsigned int index, float time, int reset, int apply, float blend);

void func_1A1698(Obj *obj, const Vec4 *point)
{
    Info *info = obj->info;
    int current = func_07CC20((char *)obj);
    float dx = point->x - obj->pos.x;
    float dz = point->z - obj->pos.z;
    unsigned int next = 0x15;

    if (dz * obj->plane_x - dx - obj->plane_w < 0.0f)
        next = 0x16;

    if (current != next) {
        if (info->sound != 0) {
            func_080918(info->sound);
            info->sound = 0;
        }
        func_07CB08((EffectObj *)obj, next, 0.125f, 0, 1, 0.0f);
    }
}
