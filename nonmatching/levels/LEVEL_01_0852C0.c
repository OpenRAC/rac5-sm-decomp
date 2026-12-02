/* USA LEVEL_01.REL:0x0852C0, 700-byte candidate.
 * Pinned GNU EE tools at -O2 -G0 link 688 bytes at 20 reviewed placements.
 * First differing word +0x00. Retail uses quadword callee-save slots and
 * eight stack arguments in the final draw call. Retry with a qualified
 * level compiler route for the quadword frame and exact draw-record types.
 */
typedef struct {
    float elements[16];
} Matrix;

typedef struct {
    unsigned char pad00[0x12];
    unsigned char layer;
    unsigned char pad13[0xD];
} TransparentPart;

typedef struct {
    unsigned char pad00[2];
    unsigned char material, layer;
    unsigned int draw_word04, draw_word08;
} Part;

typedef struct {
    unsigned char pad00[0x68];
    unsigned int flags;
    unsigned char pad6C[0x18];
    unsigned short draw_id;
    unsigned char pad86[0x72];
} Material;

typedef struct {
    unsigned int field00;
    float scale;
    unsigned int field08, count;
    Part *parts;
    unsigned short transparent_count;
    unsigned char pad16[2];
    TransparentPart *transparent;
    unsigned char pad1C[8];
} Model;

typedef struct {
    unsigned int field00, count;
    Model items[0];
} Models;

typedef struct {
    unsigned int field00, type;
    unsigned int field08;
    Material *materials;
    unsigned char pad10[0xC];
    Models *models;
} Mesh;

extern Matrix D_0023A6F0;
extern void func_128E28(float *, int, float *, float, float, float);
extern void func_126100(float *, Matrix *, float *);
extern void func_08F380(void *, int, unsigned char, unsigned char, unsigned char);
extern int func_090080(void *);
extern void func_090178(float, unsigned short, unsigned short, unsigned short,
                        unsigned int, unsigned int, unsigned int, unsigned int,
                        unsigned int, unsigned int, unsigned int,
                        unsigned char, unsigned char, Material *,
                        unsigned int, unsigned int, unsigned short);

void func_0852C0(float factor, Matrix *object, Mesh *mesh,
                 unsigned int detail, unsigned int layers,
                 unsigned int color, unsigned int option, unsigned int mode,
                 unsigned int draw_flags, unsigned int buffer,
                 unsigned char alpha, unsigned char pass,
                 unsigned int tint, unsigned int context, unsigned short group)
{
    const Model *model;
    Matrix transparent;
    Matrix scaled;
    float target[4];
    float unit;
    unsigned int mode_flags;
    unsigned short index;
    unsigned short depth;
    unsigned int i;

    if (mesh->type != 0x10000004U)
        return;

    model = &mesh->models->items[detail < mesh->models->count ? detail : mesh->models->count - 1];
    func_128E28(transparent.elements, 0, object->elements, 0.01f, 0.01f, 0.01f);
    for (i = 0; i < model->transparent_count; i++) {
        TransparentPart *part = &model->transparent[i];

        if ((1U << (part->layer & 31)) & layers)
            func_08F380(&transparent, (int)part, 0, 0, 0xFF);
    }

    unit = model->scale * 0.01f;
    mode_flags = mode ? 0 : 2;
    func_128E28(scaled.elements, 0, object->elements, unit, unit, unit);
    index = func_090080(&scaled);
    func_126100(target, &D_0023A6F0, object->elements + 12);
    depth = 0x2000 - (int)(target[3] * 4.0f);

    for (i = 0; i < model->count; i++) {
        Part *part = &model->parts[i];

        if ((1U << (part->layer & 31)) & layers) {
            Material *material = &mesh->materials[part->material];

            func_090178((model->scale * 0.01f) * factor, index, material->draw_id,
                        group, color, option, mode_flags | (material->flags & 1),
                        draw_flags, buffer, part->draw_word08, part->draw_word04,
                        alpha, pass, material, tint, context, depth);
        }
    }
}
