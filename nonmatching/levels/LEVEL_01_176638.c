/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x176638. 648 of 636 bytes, first differing word at +0x0. Reopen with an independent scratch-buffer contract and a comparison of the nested-loop exits. */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    char pad00[4];
    float radius;
    char pad08[5];
    unsigned char padding_radius;
} Config;

typedef struct {
    char pad00[4];
    unsigned int frame;
    int visible;
} Visibility;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x18];
    Config *config;
    Visibility *visibility;
} Obj;

typedef struct {
    Obj *object;
    char pad04[0x18];
} Item;

typedef struct Group Group;
struct Group {
    Group *next;
    char pad04[8];
    Item *items;
    int count;
};

typedef struct {
    char pad00[0x10];
    float scale;
    char pad14[0x24];
} ModelData;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    ModelData material;
} Model;

typedef struct {
    float basis[3][3];
    Vec3 translation;
} Transform;

typedef struct {
    char storage[0x90];
} Output;

typedef struct {
    char pad00[0x1A9C];
    Output *cursor;
    Output *limit;
} Scratch;

extern Scratch D_002330F8;
extern unsigned int D_001F3FB8;
extern void func_034098(char *preset, int first, int second, unsigned char state);
extern int func_07B3A8(Sphere *volume);
extern int func_07B460(Sphere *volume);
extern float func_176B08(Item *item, Transform *transform);
extern void func_034880(Output *out, int material, int matrix, int translation,
                        int mode, int visibility, float inverse_length);
extern void func_035788(int mode, int first, int count, char *material, int *preset,
                        int index, int extra);
extern float sqrtf(float x);

void func_176638(Model *model)
{
    Output *first = D_002330F8.cursor;
    Output *cursor = first;
    int available = ((char *)D_002330F8.limit - (char *)first) / (int)sizeof(*first);
    Output *limit = first + available;
    int preset[8];
    Group *group;
    int count;

    if (first >= limit)
        return;

    func_034098((char *)preset, -1, -1, 1);
    for (group = model->groups; group != 0; group = group->next) {
        Item *item = group->items;
        Item *end = item + group->count;
        for (; item != end; ++item) {
            Obj *object = item->object;
            Config *config = object->config;
            Visibility *cache = object->visibility;
            Transform transform;
            Sphere volume;
            int visibility;

            if (cache->frame != D_001F3FB8) {
                cache->frame = D_001F3FB8;
                volume.center = object->pos;
                volume.radius = config->radius + config->padding_radius;
                cache->visible = func_07B3A8(&volume);
            }
            if (!cache->visible)
                continue;

            volume.radius = func_176B08(item, &transform) * model->material.scale;
            volume.center = transform.translation;
            visibility = func_07B460(&volume);
            if (visibility != 0) {
                float *axis = transform.basis[2];
                float length = sqrtf(axis[0] * axis[0] + axis[1] * axis[1]
                                   + axis[2] * axis[2]);
                func_034880(cursor, (int)&model->material, (int)&transform,
                            (int)&transform.translation, -1, visibility, 1.0f / length);
                if (++cursor == limit)
                    break;
            }
        }
    }
    count = cursor - first;
    D_002330F8.cursor += count;
    if (count > 0)
        func_035788(0, (int)first, count, (char *)&model->material, preset, 0, 0);
}
