/* RAC5 role
 * Symbol: func_0A19E0
 * Name: DrawQueuedPointSprite
 * Kind: descriptive
 * Subsystem: Rendering / Draw callbacks
 * Confidence: high
 * Behavior: Draw callback of a queued point sprite. It stores the bit of the
 *   context's slot in the global view mask and draws a screen quad at the
 *   record's position with the flags, width, height, color and mode kept in
 *   the record. Returns nothing.
 * Evidence: The record is read field by field into the arguments of
 *   func_0A0E90, which projects a point and queues a textured quad. D_0020B434
 *   is tested bit by bit as the view mask by other draw code. The meaning of
 *   the last record word is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0A19E0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0A19E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0xE0];
    int slot;
} DrawContext;

typedef struct {
    Vec3 position;
    unsigned int flags;
    float width;
    float height;
    unsigned int color;
    int mode;
} DrawRecord;

extern struct {
    unsigned int value;
} D_0020B434;
extern void func_0A0E90(DrawContext *context, const Vec3 *position, unsigned int flags, float width, float height,
                        unsigned int color, int mode);

void func_0A19E0(DrawContext *context, const DrawRecord *record)
{
    D_0020B434.value = 1 << context->slot;
    func_0A0E90(context, &record->position, record->flags, record->width, record->height, record->color, record->mode);
}
