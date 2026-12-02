/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x181D68. 736 of 856 bytes, first differing word at +0x0. Reopen after recovering the channel iteration and the aggregate-copy lowering. */
typedef struct { int first, second; } Pair;
typedef struct { float e[9]; } Basis;

typedef union {
    Basis basis;
    float elements[12];
} Transform;

typedef struct {
    int material_index;
    unsigned int color;
    float pos[3];
    float scale[3];
    Pair texture;
    char pad28[0x0C];
    int mode;
} Record;

typedef struct {
    char pad00[0x228];
    Record *records;
    int count;
} Model;

typedef struct {
    char pad00[0xB8];
    float transform[12];
    char padE8[0x178];
    float gain;
} Obj;

typedef struct {
    int buffer;
    int argument;
    int count;
} Material;

typedef struct {
    int words;
    Transform *matrix;
    Pair coordinates;
    Pair texture;
    unsigned int color;
} DrawPacket;

extern Material D_00396B4C[];
extern unsigned int D_001F6474;
extern int D_0029C628, D_0029C630, D_0029C638;
extern void func_128B50(float *destination, void *unused, const float *source,
                        float x, float y, float z);
extern void func_1290B8(int flag, Basis *basis, float sx, float sy, float sz);
extern int func_098970(int buffer, int argument, int mode, int type,
                        int extra, int packet, unsigned int channel);

void func_181D68(Obj *object, Model *model)
{
    int i;
    int count;
    float gain = object->gain;
    const Pair *coordinates = (const Pair *)((const char *)object + 0x26C);

    if (gain <= 0.0f)
        return;
    count = model->count;
    for (i = 0; i < count; ++i) {
        Record *record = &model->records[i];
        Material *material = &D_00396B4C[record->material_index];
        float sx = record->scale[0] * gain;
        float sy = record->scale[1] * gain;
        float sz = record->scale[2];
        Transform matrix;
        DrawPacket packet;
        unsigned int color;

        func_128B50(matrix.elements, 0, object->transform,
                    record->pos[0], record->pos[1], record->pos[2]);
        func_1290B8(0, &matrix.basis, sx, sy, sz);

        color = record->color;
        packet.words = 15;
        packet.matrix = &matrix;
        packet.coordinates = coordinates[i];
        packet.texture = record->texture;
        packet.color = (unsigned int)(int)((float)(color & 0xffu) * gain)
                     | (unsigned int)(int)((float)((color >> 8) & 0xffu) * gain) << 8
                     | (unsigned int)(int)((float)((color >> 16) & 0xffu) * gain) << 16
                     | (unsigned int)(int)((float)(color >> 24) * gain) << 24;

        if (D_001F6474 & 1u) {
            D_0029C628 = 0;
            D_0029C630 = 0;
            D_0029C638 = -1;
            func_098970(material->buffer, material->argument, record->mode, 0, 0,
                        (int)&packet, 0);
        }
    }
}
