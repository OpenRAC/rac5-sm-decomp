/* RAC5 role
 * Symbol: func_114918
 * Name: TraceSegmentThroughGrid
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: high
 * Behavior: Finds the nearest face of the static collision grid that a
 *   segment hits. It clips both ends of the segment to the grid box, turns
 *   them into cell numbers and walks from cell to cell along the direction,
 *   always over the nearest cell border, testing every face listed for a cell.
 *   It stops at the last cell or as soon as the best hit lies before the next
 *   border, writes the hit distance when a place for it is given and returns
 *   the face number, or -1 without a hit.
 * Evidence: D_0021B0A8 points to the grid: faces of 0x4C bytes at 0x0C, face
 *   counts and face lists per cell at 0x10 and 0x14, cell counts at 0x1C, cell
 *   size at 0x28 and the box corners at 0x34 and 0x40. func_115AE0 returns the
 *   six bit outcode of a point against that box and func_1143D8 is the segment
 *   and face test that returns a distance. D_0022C3F4 is used as the largest
 *   float.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x114918; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x114918 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 direction;
} Segment;

typedef struct {
    char pad00[0x4C];
} Face;

typedef struct {
    char pad00[0xC];
    Face *faces;
    unsigned short *counts;
    unsigned short **cells;
    char pad18[4];
    int count_x;
    int count_y;
    int count_z;
    Vec3 size;
    Vec3 low;
    Vec3 high;
} Grid;

extern Grid *D_0021B0A8;
extern float D_0022C3F4;

extern int func_1143D8(Face *face, const Segment *segment, float *distance);
extern unsigned int func_115AE0(const Vec3 *point);

/* One component of a vector, by axis number. */
static __inline__ float *At(const Vec3 *v, int axis)
{
    return (float *)v + axis;
}

static __inline__ float Invert(float x)
{
    return x != 0.0f ? 1.0f / x : 0.0f;
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int CellOf(float position, const float *low, const float *size, const int *count)
{
    int cell = (int)((position - *low) / *size);
    int last = *count - 1;

    return *Min(&cell, &last);
}

int func_114918(const Segment *segment, float *distance)
{
    Vec3 inverse;
    Vec3 first = segment->start;
    Vec3 last = segment->end;
    Vec3 corner;
    Vec3 next;
    Vec3 advance;
    unsigned int first_code;
    unsigned int last_code;
    float t;
    float best;
    int x, y, z;
    int last_x, last_y, last_z;
    int step_x, step_y, step_z;
    unsigned int done;
    int hit;

    first_code = func_115AE0(&segment->start);
    last_code = func_115AE0(&segment->end);
    inverse.x = Invert(segment->direction.x);
    inverse.y = Invert(segment->direction.y);
    inverse.z = Invert(segment->direction.z);
    while (first_code | last_code) {
        Vec3 *point;
        unsigned int *code;

        if (first_code & last_code)
            return -1;
        if (first_code != 0) {
            point = &first;
            code = &first_code;
        } else {
            point = &last;
            code = &last_code;
        }
        if (*code & 1) {
            t = (*At(&D_0021B0A8->low, 0) - *At(&segment->start, 0)) * *At(&inverse, 0);
            *At(point, 0) = *At(&D_0021B0A8->low, 0);
            *At(point, 1) = *At(&segment->start, 1) + *At(&segment->direction, 1) * t;
            *At(point, 2) = *At(&segment->start, 2) + *At(&segment->direction, 2) * t;
        } else if (*code & 2) {
            t = (*At(&D_0021B0A8->low, 1) - *At(&segment->start, 1)) * *At(&inverse, 1);
            *At(point, 0) = *At(&segment->start, 0) + *At(&segment->direction, 0) * t;
            *At(point, 1) = *At(&D_0021B0A8->low, 1);
            *At(point, 2) = *At(&segment->start, 2) + *At(&segment->direction, 2) * t;
        } else if (*code & 4) {
            t = (*At(&D_0021B0A8->low, 2) - *At(&segment->start, 2)) * *At(&inverse, 2);
            *At(point, 0) = *At(&segment->start, 0) + *At(&segment->direction, 0) * t;
            *At(point, 1) = *At(&segment->start, 1) + *At(&segment->direction, 1) * t;
            *At(point, 2) = *At(&D_0021B0A8->low, 2);
        } else if (*code & 8) {
            t = (*At(&D_0021B0A8->high, 0) - *At(&segment->start, 0)) * *At(&inverse, 0);
            *At(point, 0) = *At(&D_0021B0A8->high, 0);
            *At(point, 1) = *At(&segment->start, 1) + *At(&segment->direction, 1) * t;
            *At(point, 2) = *At(&segment->start, 2) + *At(&segment->direction, 2) * t;
        } else if (*code & 16) {
            t = (*At(&D_0021B0A8->high, 1) - *At(&segment->start, 1)) * *At(&inverse, 1);
            *At(point, 0) = *At(&segment->start, 0) + *At(&segment->direction, 0) * t;
            *At(point, 1) = *At(&D_0021B0A8->high, 1);
            *At(point, 2) = *At(&segment->start, 2) + *At(&segment->direction, 2) * t;
        } else {
            t = (*At(&D_0021B0A8->high, 2) - *At(&segment->start, 2)) * *At(&inverse, 2);
            *At(point, 0) = *At(&segment->start, 0) + *At(&segment->direction, 0) * t;
            *At(point, 1) = *At(&segment->start, 1) + *At(&segment->direction, 1) * t;
            *At(point, 2) = *At(&D_0021B0A8->high, 2);
        }
        *code = func_115AE0(point);
    }
    x = CellOf(first.x, &D_0021B0A8->low.x, &D_0021B0A8->size.x, &D_0021B0A8->count_x);
    y = CellOf(first.y, &D_0021B0A8->low.y, &D_0021B0A8->size.y, &D_0021B0A8->count_y);
    z = CellOf(first.z, &D_0021B0A8->low.z, &D_0021B0A8->size.z, &D_0021B0A8->count_z);
    last_x = CellOf(last.x, &D_0021B0A8->low.x, &D_0021B0A8->size.x, &D_0021B0A8->count_x);
    last_y = CellOf(last.y, &D_0021B0A8->low.y, &D_0021B0A8->size.y, &D_0021B0A8->count_y);
    last_z = CellOf(last.z, &D_0021B0A8->low.z, &D_0021B0A8->size.z, &D_0021B0A8->count_z);
    step_x = 0;
    step_y = 0;
    step_z = 0;
    if (x == last_x && y == last_y && z == last_z) {
        done = 7;
    } else {
        done = 0;
        corner.x = D_0021B0A8->low.x + D_0021B0A8->size.x * (float)x;
        corner.y = D_0021B0A8->low.y + D_0021B0A8->size.y * (float)y;
        corner.z = D_0021B0A8->low.z + D_0021B0A8->size.z * (float)z;
        if (segment->direction.x < -0.00001f) {
            step_x = -1;
            next.x = (corner.x - segment->start.x) * inverse.x;
            advance.x = -D_0021B0A8->size.x * inverse.x;
            if (x <= last_x)
                done |= 1;
        } else if (segment->direction.x > 0.00001f) {
            step_x = 1;
            corner.x += D_0021B0A8->size.x;
            next.x = (corner.x - segment->start.x) * inverse.x;
            advance.x = D_0021B0A8->size.x * inverse.x;
            if (x >= last_x)
                done |= 1;
        } else {
            next.x = D_0022C3F4;
            done |= 1;
        }
        if (segment->direction.y < -0.00001f) {
            step_y = -1;
            next.y = (corner.y - segment->start.y) * inverse.y;
            advance.y = -D_0021B0A8->size.y * inverse.y;
            if (y <= last_y)
                done |= 2;
        } else if (segment->direction.y > 0.00001f) {
            step_y = 1;
            corner.y += D_0021B0A8->size.y;
            next.y = (corner.y - segment->start.y) * inverse.y;
            advance.y = D_0021B0A8->size.y * inverse.y;
            if (y >= last_y)
                done |= 2;
        } else {
            next.y = D_0022C3F4;
            done |= 2;
        }
        if (segment->direction.z < -0.00001f) {
            step_z = -1;
            next.z = (corner.z - segment->start.z) * inverse.z;
            advance.z = -D_0021B0A8->size.z * inverse.z;
            if (z <= last_z)
                done |= 4;
        } else if (segment->direction.z > 0.00001f) {
            step_z = 1;
            corner.z += D_0021B0A8->size.z;
            next.z = (corner.z - segment->start.z) * inverse.z;
            advance.z = D_0021B0A8->size.z * inverse.z;
            if (z >= last_z)
                done |= 4;
        } else {
            next.z = D_0022C3F4;
            done |= 4;
        }
    }
    best = D_0022C3F4;
    hit = -1;
    for (;;) {
        int cell = D_0021B0A8->count_x * D_0021B0A8->count_y * z + D_0021B0A8->count_x * y + x;
        unsigned short *face = D_0021B0A8->cells[cell];
        unsigned short *end = face + D_0021B0A8->counts[cell];

        for (; face < end; face++) {
            if (func_1143D8(&D_0021B0A8->faces[*face], segment, &t) && t < best) {
                best = t;
                hit = *face;
            }
        }
        if (done == 7)
            break;
        if (next.x <= next.y && next.x <= next.z) {
            if (best <= next.x)
                break;
            if (step_x < 0) {
                if (x > 0) {
                    x--;
                    if (x <= last_x)
                        done |= 1;
                }
            } else if (step_x > 0) {
                if (x < D_0021B0A8->count_x - 1) {
                    x++;
                    if (x >= last_x)
                        done |= 1;
                }
            }
            next.x += advance.x;
        } else if (next.y <= next.x && next.y <= next.z) {
            if (best <= next.y)
                break;
            if (step_y < 0) {
                if (y > 0) {
                    y--;
                    if (y <= last_y)
                        done |= 2;
                }
            } else if (step_y > 0) {
                if (y < D_0021B0A8->count_y - 1) {
                    y++;
                    if (y >= last_y)
                        done |= 2;
                }
            }
            next.y += advance.y;
        } else {
            if (best <= next.z)
                break;
            if (step_z < 0) {
                if (z > 0) {
                    z--;
                    if (z <= last_z)
                        done |= 4;
                }
            } else if (step_z > 0) {
                if (z < D_0021B0A8->count_z - 1) {
                    z++;
                    if (z >= last_z)
                        done |= 4;
                }
            }
            next.z += advance.z;
        }
    }
    if (hit >= 0 && distance != 0)
        *distance = best;
    return hit;
}
