/* RAC5 role
 * Symbol: func_16AF78
 * Name: DrawTintedPointEffects
 * Kind: descriptive
 * Subsystem: Effects / Point sprites
 * Confidence: high
 * Behavior: For each of the 59 points of the object's point table, picks a
 *   random tint and an alpha equal to the remaining time divided by the
 *   table's duration, scaled to 0-255. Draws the point as a sprite of size 0.3
 *   by 0.3 in every enabled view; it changes no state of the object.
 * Evidence: func_0A13C8 returns the render context of a view and func_0A2860
 *   receives that context, the point, the flags D_0025063C, both sizes and the
 *   packed color; D_0023F334 is tested as a mask of enabled views. The
 *   object's class is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16AF78; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16AF78 */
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

extern unsigned int D_0023F334;
extern unsigned int D_0025063C;

extern int rand(void);
extern RenderContext *func_0A13C8(unsigned int slot, int alternate);
extern void func_0A2860(RenderContext *context, const float *position,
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
        if (D_0023F334 & mask) {
            func_0A2860(func_0A13C8(slot, 0), &point->x, flags, 0.3f, 0.3f, color, 0);
        }
    }
}

void func_16AF78(PointEffect *effect)
{
    PointTable *table = effect->table;
    unsigned int i;
    unsigned int color;

    for (i = 0; i < 59; i++) {
        color = (RandomRange(0x99FF7788, 0x99CC5599) & 0xFFFFFF) |
                ((int)(effect->remaining / table->duration * 255.0f) << 24);
        DrawPoint(&table->points[i], D_0025063C, color);
    }
}
