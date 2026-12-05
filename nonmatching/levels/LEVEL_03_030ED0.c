/* USA LEVEL_03.REL:0x030ED0 (180 bytes).
 * Pinned compiler and GNU EE assembler: 188/180 linked bytes,
 * 34 differing words, first at +0x24.
 * The known callee takes four bytes by value and unsigned long flags. Reopen with
 * the packed action copy and zero-extension before the call, then the common return.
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
                unsigned char *index, Bytes action, unsigned long flags)
{
    Bytes current = action;


    if (func_02FE48(motion, actor, other, current, flags | 3) != 0)
        return 0;
    *index = *index + 1;
    if (*index >= path->count)
        return 1;
    {
        const Point *point = &path->points[*index];
        motion->result_x = point->x;
        motion->result_z = point->z;
    }
    return 0;
}
