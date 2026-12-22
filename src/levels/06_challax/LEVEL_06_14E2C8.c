/* RAC5 role
 * Symbol: func_14E2C8
 * Name: DrawTintedPointEffects
 * Kind: descriptive
 * Subsystem: Effects / Point sprites
 * Confidence: high
 * Behavior: For each of the 59 points of the object's point table, picks a
 *   random tint and an alpha equal to the remaining time divided by the
 *   table's duration, scaled to 0-255. Draws the point as a sprite of size 0.3
 *   by 0.3 in every enabled view; it changes no state of the object.
 * Evidence: func_092038 returns the render context of a view and func_0934D0
 *   receives that context, the point, the flags D_001F6034, both sizes and the
 *   packed color; D_001E5374 is tested as a mask of enabled views. The
 *   object's class is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x14E2C8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x14E2C8 */
typedef struct RenderContext RenderContext;

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    int unk_00;
    float duration;
    Point points[59];
} PointTable;

typedef struct {
    char pad_00[0x58];
    PointTable *table;
    char pad_5C[0x14];
    float remaining;
} PointEffect;

extern unsigned int D_001E5374;
extern unsigned int D_001F6034;

extern int rand(void);
extern RenderContext *func_092038(unsigned int slot, int alternate);
extern void func_0934D0(RenderContext *context, const float *position,
                        unsigned int effect_flags, float width, float height,
                        unsigned int color, int depth_offset);

static __inline__ int RandomRange(int low, int high)
{
    return low + rand() % (high - low);
}

static __inline__ void DrawPoint(const Point *point, unsigned int flags, unsigned int color)
{
    unsigned int slot;
    unsigned int mask;

    for (slot = 0; slot < 1; slot++) {
        mask = 1 << slot;
        if (D_001E5374 & mask) {
            func_0934D0(func_092038(slot, 0), &point->x, flags, 0.3f, 0.3f, color, 0);
        }
    }
}

void func_14E2C8(PointEffect *effect)
{
    PointTable *table = effect->table;
    unsigned int i;
    unsigned int color;

    for (i = 0; i < 59; i++) {
        color = (RandomRange(0x99FF7788, 0x99CC5599) & 0xFFFFFF) |
                ((int)(effect->remaining / table->duration * 255.0f) << 24);
        DrawPoint(&table->points[i], D_001F6034, color);
    }
}
