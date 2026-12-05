/* USA LEVEL_03.REL:0x030ED0 (180 bytes), representative placement.
 * Pinned compiler and GNU EE assembler: 184/180 linked bytes,
 * 21 differing words, first at +0x38. No matching credit.
 * All direct callers of this placement supply 0, 1 or 0x40 in the flags register.
 * The 32-bit incoming flag keeps the combined options in one immediate operation.
 * Reopen with the by-value argument copy and the shared bounds-check return.
 */

typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes;

typedef struct {
    float result_x;
    float result_z;
    char pad08[0x14];
    float f1c;
    int f20;
    int f24;
} Motion;

typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    char pad00[4];
    const Point *points;
    char pad08[0xC];
    unsigned short count;
} PointList;

extern int func_02FE48(Motion *, void *, float *, Bytes, unsigned long);

int func_030ED0(Motion *motion, void *actor, float *other, PointList *path,
                unsigned char *index, Bytes action, int flags)
{
    Bytes current = action;

    if (func_02FE48(motion, actor, other, current, (unsigned long)(flags | 3)) == 0) {
        *index = *index + 1;
        if (*index < path->count) {
            const Point *point = &path->points[*index];
            motion->result_x = point->x;
            motion->result_z = point->z;
            return 0;
        }
        return 1;
    }
    return 0;
}
