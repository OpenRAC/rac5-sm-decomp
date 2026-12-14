/* RAC5 role
 * Symbol: func_030ED0
 * Name: AdvanceActionPathPoint
 * Kind: inferred
 * Subsystem: Actor movement / Paths
 * Confidence: medium
 * Behavior: When func_02FE48 returns zero, advances the point index and
 *   copies the next X and Z coordinates into the motion state. Returns
 *   one when the incremented index reaches the end and zero otherwise.
 * Evidence: The count check precedes both coordinate reads. The action
 *   comparison in func_02FE48 suggests path following. The actor is unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x030ED0, five nonmatching placements
 */

/* USA LEVEL_03.REL:0x030ED0, 180 bytes. Pinned GNU EE with
 * -O1 -fschedule-insns -fschedule-insns2 -malign-functions=2 and ps2eeas.
 * The common zero return recovers the body size. Four words still differ
 * from +0x38: the packed argument and its mask get opposite registers.
 * Reopen with evidence for the local allocator's preference when both
 * operands die at the argument setup. The incoming flags are 0, 1 or 0x40
 * at the reviewed callers.
 * Provisional witness only. No matching credit.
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
    const Point *point;

    if (!func_02FE48(motion, actor, other, current, (unsigned long)(flags | 3))) {
        (*index)++;
        if (*index >= path->count)
            return 1;
        point = &path->points[*index];
        motion->result_x = point->x;
        motion->result_z = point->z;
    }
    return 0;
}
