/* Treehouse proximity prompt render callback. */
typedef struct DrawContext DrawContext;

typedef struct V {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x1C];
    void *link_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float t_70;
} Obj;

extern void func_0E1850(int effect_word, int preset, Vec3 *position, int flags,
                        float f0, float f1, float f2, float scale);

void func_19A760(DrawContext *context, Obj *object)
{
    func_0E1850((int)object->link_58, 0, &object->pos_30, 0,
                0.65f, 2.5f, 1.0f, 0.39000002f);
}
