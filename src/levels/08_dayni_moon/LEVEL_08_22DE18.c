/* RAC5 role
 * Symbol: func_22DE18
 * Name: EmitGroundQuad
 * Kind: descriptive
 * Subsystem: Particles / Quad
 * Confidence: high
 * Behavior: Emits one particle into a group and fills it as a flat quad. The
 *   four corners are the center plus and minus the half length along the first
 *   axis and the half width along the second axis, both on the ground plane.
 *   The height is the height of the center and the life is set to 1. When no
 *   particle is available nothing is written.
 * Evidence: func_09F6E8 is the named particle routine PAR_Emit that returns
 *   a record and writes the number of records obtained. The four corner pairs
 *   and the height are read by the strip writer that follows in the module.
 *   Which effect owns the group is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x22DE18; one complete USA placement
 */

/* LEVEL_08.REL:0x22DE18 */
struct Group;

typedef struct {
    float x, y, z;
    char pad0C[0x24];
    float half_width;
    float half_length;
} Emitter;

typedef struct {
    float x, z;
} Point;

typedef struct {
    float y;
    Point corners[4];
    float life;
} Quad;

extern Quad *func_09F6E8(int *count, struct Group *group, int requested);

void func_22DE18(struct Group *group, const Emitter *emitter, const Point *length_axis, const Point *width_axis)
{
    int count;
    Quad *quad = func_09F6E8(&count, group, 1);

    if (count != 0) {
        float lx = length_axis->x * emitter->half_length;
        float lz = length_axis->z * emitter->half_length;
        float wx = width_axis->x * emitter->half_width;
        float wz = width_axis->z * emitter->half_width;
        float back_x = emitter->x - lx;
        float back_z = emitter->z - lz;
        float front_x = emitter->x + lx;
        float front_z = emitter->z + lz;

        quad->corners[0].x = back_x - wx;
        quad->corners[0].z = back_z - wz;
        quad->corners[1].x = back_x + wx;
        quad->corners[1].z = back_z + wz;
        quad->corners[2].x = front_x - wx;
        quad->corners[2].z = front_z - wz;
        quad->corners[3].x = front_x + wx;
        quad->corners[3].z = front_z + wz;
        quad->y = emitter->y;
        quad->life = 1.0f;
    }
}
