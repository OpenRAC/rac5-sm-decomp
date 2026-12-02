/* USA LEVEL_15 and LEVEL_21 at 0x106420. Measured 2 December 2026.
 * gnu-ee-trial-divpad, gnu-ee-trial assembler, -quiet -O2 -G0.
 * Linked 808 of 836 bytes at each placement.
 * 194 differing words, first at +0x0.
 * Reopen after the following review.
 * Resolve the accepted 060200 return contract, then compare the color
 * conversion and visibility loop with the related render callbacks.
 */

/* The render callback walks each model list, clips each part, and submits
 * a lightweight-model record for parts whose visibility bit survives. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Part {
    struct Part *next;
    char pad04[5];
    unsigned char disabled;
    unsigned char visibility;
    char pad0B[0xC0 - 0x0B];
    Vec3 center;
    char padCC[0xFC - 0xCC];
    char transform[0x18];
    Vec3 axis;
    char modelMatrix[0x260 - 0x120];
    float scale;
    char pad264[0x270 - 0x264];
    float tint;
    char pad274[0x438 - 0x274];
    struct ModelRenderData *renderData;
} Part;

typedef struct {
    Part *first;
} PartList;

typedef struct DrawGroup {
    struct DrawGroup *next;
    char pad04[8];
    PartList *parts;
} DrawGroup;

typedef struct {
    unsigned int word00;
    int word04;
    int word08;
    float value0C;
    float value10;
    unsigned char byte14;
    unsigned char byte15;
    unsigned char byte16;
    unsigned char byte17;
} DrawParameters;

struct DrawContext {
    unsigned int word00;
    void *view;
};
struct ModelRenderData;

typedef struct {
    char pad00[8];
    DrawGroup *groups;
    char pad0C[0x1C - 0x0C];
    DrawParameters parameters;
    struct DrawContext context;
} DrawOwner;

typedef struct {
    float x, y, z, w;
} Plane;

typedef struct {
    char pad00[0x60];
    Plane clip[5];
} VisibilityPlanes;

typedef struct DrawRecord {
    char bytes[0x90];
} DrawRecord;

typedef struct {
    char pad00[0x1A9C];
    DrawRecord *nextRecord;
} DrawBuffer;

extern const unsigned int *D_0015B710;
extern const VisibilityPlanes *D_0014ADC0;
extern DrawBuffer D_0017B278;

extern float sqrtf(float lengthSquared);
extern void func_02ACC8(struct DrawContext *context, DrawParameters *parameters);
extern int func_060200(const Vec3 *center, float radius);
extern void func_029CF8(DrawRecord *out, void *context, void *transform,
                        void *modelMatrix, int color, int visibility, float invLength);
extern void func_02AF10(DrawRecord *out, int count, struct DrawContext *context,
                        DrawParameters *parameters, struct ModelRenderData *data,
                        int first);
extern void func_02AEC8(void);

void func_106420(DrawOwner *owner)
{
    unsigned int color = *D_0015B710;
    float red = (float)((int)(color & 0xFF) - 255);
    float green = (float)((color >> 8) & 0xFF);
    float blue = (float)((color >> 16) & 0xFF);
    struct DrawContext *context = &owner->context;
    DrawParameters *parameters = &owner->parameters;
    DrawGroup *group;

    func_02ACC8(context, parameters);
    for (group = owner->groups; group; group = group->next) {
        Part *part;
        for (part = group->parts->first; part; part = part->next) {
            const Plane *plane;
            const Plane *end;
            float radius;
            float outer;
            unsigned int visible;
            if (part->disabled)
                continue;
            radius = part->scale * 3.5f;
            outer = part->scale * 7.0f;
            visible = 3;
            plane = D_0014ADC0->clip;
            end = plane + 5;
            do {
                float distance = part->center.x * plane->x + part->center.y * plane->y
                               + part->center.z * plane->z + plane->w;

                if (distance < -outer) {
                    visible = 0;
                    break;
                }
                if (distance < -radius)
                    visible &= ~1u;
                ++plane;
            } while (plane != end);
            part->visibility = visible;
            if (visible & 1) {
                DrawRecord *record = D_0017B278.nextRecord++;
                float tint = part->tint;
                unsigned int packedColor = (unsigned int)(int)(255.0f + red * tint)
                                   | ((unsigned int)(int)(green * tint) << 8)
                                   | ((unsigned int)(int)(blue * tint) << 16)
                                   | 0xFF000000u;
                Vec3 *axis = &part->axis;
                float invLength = 1.0f / sqrtf(axis->x * axis->x + axis->y * axis->y
                                             + axis->z * axis->z);
                int flags = func_060200(&part->center, radius);

                func_029CF8(record, context, part->transform, part->modelMatrix,
                            packedColor, flags, invLength);
                func_02AF10(record, 1, context, parameters, part->renderData, 0);
            }
        }
    }
    func_02AEC8();
}
