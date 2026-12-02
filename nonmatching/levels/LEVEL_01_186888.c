/* USA LEVEL_01.REL:0x186888, 1028-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0. Linked 912 bytes,
 * 257 differing words, first at +0x0. No matching credit.
 * The list traversal, clipped draw and one enabled pass preserve the retail control flow.
 * Reopen with the original packed-color conversion and the measured render-command signature.
 */

typedef struct Vector3 {
    float x, y, z;
} Vector3;

typedef struct WordPair {
    unsigned int first;
    unsigned int second;
} WordPair;

typedef struct Transform {
    float values[12];
} Transform;

typedef struct DrawItem {
    float factor;
    unsigned int word_04;
    WordPair pair;
    Transform transform;
} DrawItem;

typedef struct ItemList {
    struct ItemList *next;
    char pad_04[8];
    DrawItem *items;
    int count;
} ItemList;

typedef struct Effect {
    char pad_00[0x14];
    Vector3 base;
    unsigned int color;
    WordPair pair;
    char pad_2C[4];
    Vector3 axis;
} Effect;

typedef struct DrawEntry {
    char pad_00[8];
    ItemList *lists;
    char pad_0C[0x10];
    Effect *effect;
    unsigned int mode;
    unsigned int resource;
    int material;
} DrawEntry;

typedef struct ClipPlane {
    float x, y, z, offset;
} ClipPlane;

typedef struct DrawCommand {
    unsigned int kind;
    Transform *transform;
    WordPair item;
    WordPair effect;
    unsigned int color;
} DrawCommand;

extern char *D_001F6140;
extern unsigned int D_001F6474;
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];

extern float sqrtf(float value);
extern void func_128EC8(Transform *out, void *unused, Transform *in,
                       float x, float y, float z);
extern unsigned int func_098970(unsigned int resource, int material,
                                unsigned int mode, int group, int flags,
                                const DrawCommand *command, int pass);

static __inline__ int in_view(const float *center, float radius)
{
    const ClipPlane *plane = (const ClipPlane *)(D_001F6140 + 0x60);
    const ClipPlane *end = plane + 5;

    do {
        float distance = ((center[0] * plane->x + center[1] * plane->y) +
                          center[2] * plane->z) + plane->offset;
        if (distance < -radius)
            return 0;
        ++plane;
    } while (plane != end);
    return 1;
}

void func_186888(DrawEntry *entry)
{
    unsigned int resource = entry->resource;
    int material = entry->material;
    unsigned int mode = entry->mode;
    Effect *effect = entry->effect;
    unsigned int color = effect->color;
    float red = (float)(color & 0xFFu);
    float green = (float)((color >> 8) & 0xFFu);
    float blue = (float)((color >> 16) & 0xFFu);
    float alpha = (float)(color >> 24);
    ItemList *list;

    for (list = entry->lists; list != 0; list = list->next) {
        DrawItem *item = list->items;
        DrawItem *end = item + list->count;

        for (; item != end; ++item) {
            float factor = item->factor;
            Vector3 scale;
            float radius;
            Transform transform;
            DrawCommand command;

            scale.x = effect->base.x + effect->axis.x * factor;
            scale.y = effect->base.y + effect->axis.y * factor;
            scale.z = effect->base.z + effect->axis.z * factor;
            radius = sqrtf((scale.x * scale.x + scale.y * scale.y) +
                           scale.z * scale.z);
            if (!in_view(&item->transform.values[9], radius))
                continue;

            func_128EC8(&transform, 0, &item->transform,
                        scale.x, scale.y, scale.z);
            command.kind = 15;
            command.transform = &transform;
            command.item = item->pair;
            command.effect = effect->pair;
            command.color = ((unsigned int)(int)(alpha * factor) << 24) |
                            ((unsigned int)(int)(blue * factor) << 16) |
                            ((unsigned int)(int)(green * factor) << 8) |
                            (unsigned int)(int)(red * factor);

            /* The retail pass counter starts at zero and stops after incrementing. */
            if ((D_001F6474 & 1u) != 0) {
                D_0029C628[0] = 0;
                D_0029C630[0] = 0;
                D_0029C638[0] = -1;
                func_098970(resource, material, mode, 0, 0, &command, 0);
            }
        }
    }
}
