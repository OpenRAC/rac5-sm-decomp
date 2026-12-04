/* USA LEVEL_01.REL:0x09B310. Draw callback for the queued 32-byte record.
 * Pinned GNU EE at -O2 -G0 links 64 bytes with eight differing words,
 * first at +0x0C. With -fno-schedule-insns, five differ from +0x14.
 * Retry when the float argument loads stay after the draw-mask store
 * and an accepted caller establishes the local draw target in multiplayer.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char prefix[0xE0];
    unsigned int slot;
} DrawContext;

typedef struct {
    Vec3 position;
    unsigned int flags;
    float width;
    float height;
    unsigned int color;
    int mode;
} DrawRecord;

extern unsigned int D_001F6474;
extern void func_09A7C0(DrawContext *context, const Vec3 *position,
                        unsigned int flags, float width, float height,
                        unsigned int color, int mode);

void func_09B310(DrawContext *context, const DrawRecord *record)
{
    /* The draw context supplies the configured render slot. */
    D_001F6474 = 1u << context->slot;
    func_09A7C0(context, &record->position, record->flags, record->width,
                record->height, record->color, record->mode);
}
