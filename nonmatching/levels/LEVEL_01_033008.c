/* USA LEVEL_01.REL 0x033008, 808-byte retail body.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 700 bytes with 198 differing words,
 * first difference +0x0 in LEVEL_01.
 * Identify the stack-backed planar temporary from 031F80 and 0321B8 and check
 * its live extent before repeating the last-edge path.
 */
typedef struct {
    float x, y, z, w;
} Position;

typedef struct {
    char pad0[4];
    Position *points;
    char pad8[0xC];
    unsigned short count;
} Track;

typedef struct {
    float left_x, left_z, right_x, right_z, end_x, end_z;
} Edge;

typedef struct {
    char pad0[0x18];
    Track *left;
    Track *right;
    char pad20[8];
    Edge *edges;
} TrackState;


int func_033008(TrackState *state, Position *position, unsigned char segment)
{
    Track *left = state->left;
    Track *right = state->right;
    Edge *edge = &state->edges[segment];
    float x = position->x;
    float z = position->z;
    float dx = x - left->points[segment].x;
    float dz = z - left->points[segment].z;
    float cross = dz * edge->left_x - dx * edge->left_z;
    float inverse, nx, nz;
    int changed = 0;

    if (cross < 0.0f) {
        changed = 1;
        position->x = x + edge->left_z * cross;
        position->z = z - edge->left_x * cross;
    } else {
        dx = x - right->points[segment].x;
        dz = z - right->points[segment].z;
        cross = dz * edge->right_x - dx * edge->right_z;
        if (0.0f < cross) {
            changed = 1;
            position->x = x + edge->right_z * cross;
            position->z = z - edge->right_x * cross;
        }
    }

    if (segment == 0) {
        inverse = 1.0f / __builtin_sqrtf(edge->end_x * edge->end_x + edge->end_z * edge->end_z);
        nx = inverse * edge->end_x;
        nz = inverse * edge->end_z;
        cross = dz * nx - dx * nz;
        if (0.0f < cross) {
            changed = 1;
            position->x += nz * cross;
            position->z -= nx * cross;
        }
    }
    if (segment == left->count - 2) {
        Position *last_right = &right->points[segment + 1];
        dx = position->x - last_right->x;
        dz = position->z - last_right->z;
        inverse = 1.0f / __builtin_sqrtf(edge->end_x * edge->end_x + edge->end_z * edge->end_z);
        nx = inverse * edge->end_x;
        nz = inverse * edge->end_z;
        cross = dz * nx - dx * nz;
        if (cross < 0.0f) {
            changed = 1;
            position->x += nz * cross;
            position->z -= nx * cross;
        }
    }
    return changed;
}
