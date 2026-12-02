/* LEVEL_16.REL USA 0x06E7A8.
 * Isolated pinned route, GNU EE assembler. 332/356 linked bytes, 86 unequal words, first +0x4.
 * Corroborate the scratch-vertex lifetime and resolve the tail through an independent entry or linker-alignment record.
 */
typedef struct {
    float normal[3];
    float offset;
} Plane;

typedef struct {
    char pad00[0x60];
    Plane planes[4];
} PlaneSet;

typedef struct {
    float min[3];
    float max[3];
} Bounds;

extern PlaneSet *D_001A4178;
extern Bounds D_001ECF00;

int func_06E7A8(const Bounds *box)
{
    const Plane *plane = D_001A4178->planes;
    unsigned int i;
    int result = 2;

    for (i = 0; i < 4; i++, plane++) {
        float x, y, z, offset;

        if (0.0f <= plane->normal[0]) {
            D_001ECF00.min[0] = box->max[0];
            D_001ECF00.max[0] = box->min[0];
        } else {
            D_001ECF00.min[0] = box->min[0];
            D_001ECF00.max[0] = box->max[0];
        }
        if (0.0f <= plane->normal[1]) {
            D_001ECF00.min[1] = box->max[1];
            D_001ECF00.max[1] = box->min[1];
        } else {
            D_001ECF00.min[1] = box->min[1];
            D_001ECF00.max[1] = box->max[1];
        }
        if (0.0f <= plane->normal[2]) {
            D_001ECF00.min[2] = box->max[2];
            D_001ECF00.max[2] = box->min[2];
        } else {
            D_001ECF00.min[2] = box->min[2];
            D_001ECF00.max[2] = box->max[2];
        }

        x = plane->normal[0];
        y = plane->normal[1];
        z = plane->normal[2];
        offset = plane->offset;
        if (!(x * D_001ECF00.min[0] + y * D_001ECF00.min[1] + z * D_001ECF00.min[2] + offset < 0.0f))
            return 0;
        if (x * D_001ECF00.max[0] + y * D_001ECF00.max[1] + z * D_001ECF00.max[2] + offset < 0.0f)
            result = 1;
    }
    return result;
}
