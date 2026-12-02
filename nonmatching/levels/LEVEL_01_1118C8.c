/* USA LEVEL_01.REL 0x1118C8, retained for matching review.
 * The pinned profile links 1900 of 2804 bytes and first differs at +0x0.
 * Split the clipping and tracing paths by axis once the temporary lifetimes are known.
 */
typedef struct {
    float v[3];
} Position;

typedef struct {
    Position origin;
    Position end;
    Position direction;
} Ray;

typedef struct {
    unsigned short vertices[3];
    unsigned short flags;
    float planes[16];
    unsigned int attributes;
} Face;

typedef struct {
    char reserved_00[0x0C];
    Face *faces;
    unsigned short *counts;
    unsigned short **faces_by_cell;
    char reserved_18[4];
    int dimensions[3];
    float step[3];
    float low[3];
    float high[3];
} CollisionGrid;

extern CollisionGrid *D_00206DA8;
extern float D_002176F4;
extern int func_112A90(Position *point);
extern int func_111388(Face *face, const Ray *ray, float *distance);

static __inline__ void clip_endpoint(Position *point, const Ray *ray,
                                      const float *inverse, unsigned int outcode)
{
    CollisionGrid *grid = D_00206DA8;
    float edge, distance;
    int axis;

    if (outcode & 1) {
        axis = 0;
        edge = grid->low[0];
    } else if (outcode & 2) {
        axis = 1;
        edge = grid->low[1];
    } else if (outcode & 4) {
        axis = 2;
        edge = grid->low[2];
    } else if (outcode & 8) {
        axis = 0;
        edge = grid->high[0];
    } else if (outcode & 16) {
        axis = 1;
        edge = grid->high[1];
    } else {
        axis = 2;
        edge = grid->high[2];
    }

    distance = (edge - ray->origin.v[axis]) * inverse[axis];
    point->v[0] = axis == 0 ? edge : ray->origin.v[0] + ray->direction.v[0] * distance;
    point->v[1] = axis == 1 ? edge : ray->origin.v[1] + ray->direction.v[1] * distance;
    point->v[2] = axis == 2 ? edge : ray->origin.v[2] + ray->direction.v[2] * distance;
}

int func_1118C8(const Ray *ray, float *out_distance)
{
    Position first = ray->origin;
    Position last = ray->end;
    unsigned int first_code = func_112A90((Position *)&ray->origin);
    unsigned int last_code = func_112A90((Position *)&ray->end);
    float inverse[3];
    int cell[3], end_cell[3], step[3];
    float next[3], advance[3];
    unsigned int done = 0;
    float best;
    int hit = -1;
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        float direction = ray->direction.v[axis];
        inverse[axis] = direction != 0.0f ? 1.0f / direction : 0.0f;
    }

    while (first_code != 0 || last_code != 0) {
        if ((first_code & last_code) != 0) {
            return -1;
        }
        if (first_code != 0) {
            clip_endpoint(&first, ray, inverse, first_code);
            first_code = func_112A90(&first);
        } else {
            clip_endpoint(&last, ray, inverse, last_code);
            last_code = func_112A90(&last);
        }
    }

    for (axis = 0; axis < 3; ++axis) {
        CollisionGrid *grid = D_00206DA8;
        int limit = grid->dimensions[axis] - 1;
        int from = (int)((first.v[axis] - grid->low[axis]) / grid->step[axis]);
        int to = (int)((last.v[axis] - grid->low[axis]) / grid->step[axis]);

        cell[axis] = from < limit ? from : limit;
        end_cell[axis] = to < limit ? to : limit;
    }
    if (cell[0] == end_cell[0] && cell[1] == end_cell[1] && cell[2] == end_cell[2]) {
        done = 7;
    } else {
        for (axis = 0; axis < 3; ++axis) {
            CollisionGrid *grid = D_00206DA8;
            float direction = ray->direction.v[axis];
            float plane = grid->low[axis] + grid->step[axis] * (float)cell[axis];

            if (direction < -0.00001f) {
                step[axis] = -1;
                next[axis] = (plane - ray->origin.v[axis]) * inverse[axis];
                advance[axis] = -grid->step[axis] * inverse[axis];
                if (cell[axis] <= end_cell[axis]) {
                    done |= 1u << axis;
                }
            } else if (0.00001f < direction) {
                step[axis] = 1;
                next[axis] = ((plane + grid->step[axis]) - ray->origin.v[axis]) * inverse[axis];
                advance[axis] = grid->step[axis] * inverse[axis];
                if (end_cell[axis] <= cell[axis]) {
                    done |= 1u << axis;
                }
            } else {
                step[axis] = 0;
                done |= 1u << axis;
                next[axis] = D_002176F4;
            }
        }
    }

    best = D_002176F4;
    for (;;) {
        CollisionGrid *grid = D_00206DA8;
        int index = grid->dimensions[0] * grid->dimensions[1] * cell[2] +
                    grid->dimensions[0] * cell[1] + cell[0];
        const unsigned short *face = grid->faces_by_cell[index];
        const unsigned short *end = face + grid->counts[index];

        for (; face < end; ++face) {
            float distance;
            if (func_111388(&D_00206DA8->faces[*face], ray, &distance) && distance < best) {
                best = distance;
                hit = *face;
            }
        }
        if (done == 7) {
            break;
        }
        if (!(next[1] < next[0] || next[2] < next[0])) {
            axis = 0;
        } else if (!(next[0] < next[1] || next[2] < next[1])) {
            axis = 1;
        } else {
            axis = 2;
        }
        if (best <= next[axis]) {
            break;
        }
        if (step[axis] < 0 && 0 < cell[axis]) {
            if (--cell[axis] <= end_cell[axis]) {
                done |= 1u << axis;
            }
        } else if (step[axis] > 0 && cell[axis] < D_00206DA8->dimensions[axis] - 1) {
            if (++cell[axis] >= end_cell[axis]) {
                done |= 1u << axis;
            }
        }
        next[axis] += advance[axis];
    }
    if (hit >= 0 && out_distance != 0) {
        *out_distance = best;
    }
    return hit;
}
