/* USA LEVEL_01.REL:0x0318A8, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 328/328 bytes, 14 differing words, first difference +0x24.
 * Isolated links reproduced the complete body at 0/13 placements.
 * Reopen: Recover the initial segment load, store and temporary lifetime order. The representative already agrees from +0x80 to the end. Resolve the three local helpers per placement.
 * No matching credit.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Segment;

typedef struct {
    unsigned char pad00[0x18];
    void *items;
} Actor;

typedef struct {
    Vec3 data;
    float normalY;
    unsigned char pad10[0x3c];
} Surface;

typedef struct {
    unsigned char pad00[0xc];
    Surface *surfaces;
} SurfaceTable;

extern int func_1118C8(Segment *, float *);
extern unsigned int func_110D08(void);
extern void *func_1C4940(void *, Vec3 *);

int func_0318A8(Actor *actor, const Vec3 *start, const Vec3 *end,
                unsigned int flags)
{
    Segment segment;
    Vec3 point;
    float fraction;
    int index;
    SurfaceTable *table;

    segment.start.x = start->x;
    segment.start.y = start->y + 0.25f;
    segment.start.z = start->z;
    segment.end.x = end->x;
    segment.end.y = end->y + 0.25f;
    segment.end.z = end->z;
    segment.delta.x = segment.end.x - segment.start.x;
    segment.delta.y = segment.end.y - segment.start.y;
    segment.delta.z = segment.end.z - segment.start.z;
    index = func_1118C8(&segment, &fraction);
    if (index == -1)
        return 0;

    table = (SurfaceTable *)func_110D08();
    if (table->surfaces[index].normalY < 0.70710677f) {
        if (actor->items != 0 && (flags & 2) == 0) {
            point.x = segment.start.x + segment.delta.x * fraction;
            point.y = segment.start.y + segment.delta.y * fraction;
            point.z = segment.start.z + segment.delta.z * fraction;
            return func_1C4940(actor->items, &point) == 0;
        }
        return 1;
    }
    return 0;
}
