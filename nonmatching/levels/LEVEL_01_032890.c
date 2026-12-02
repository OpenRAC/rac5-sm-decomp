/* USA LEVEL_01.REL 0x032890, 556-byte retail body.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 488 bytes with 130 differing words,
 * first difference +0x0 in LEVEL_01.
 * Recover the planar temporary layout and reload order before repeating the
 * shared-store trial. Keep 032ABC–032AD0 as a baseline interval.
 */
typedef struct {
    float x, y, z, w;
} Position;

typedef struct {
    char pad0[4];
    Position *points;
} Track;

typedef struct {
    float sides[4];
    float x, z;
} Edge;

typedef struct {
    char pad0[0x18];
    Track *left;
    Track *right;
    char pad20[8];
    Edge *edges;
} TrackState;

extern int func_033008(TrackState *, Position *, unsigned char);

void func_032890(TrackState *state, Position *position, unsigned char segment)
{
    Edge *edge = &state->edges[segment + 1];
    Track *track = state->left;
    Position *point = &track->points[segment + 1];
    float inverse = 1.0f / __builtin_sqrtf(edge->x * edge->x + edge->z * edge->z);
    float nx = inverse * edge->x;
    float nz = inverse * edge->z;
    float dx = position->x - point->x;
    float dz = position->z - point->z;
    float cross = dz * nx - dx * nz;

    if (cross < 0.0f) {
        position->z -= nx * cross;
        position->x += nz * cross;
    } else {
        edge = &state->edges[segment];
        inverse = 1.0f / __builtin_sqrtf(edge->x * edge->x + edge->z * edge->z);
        nx = inverse * edge->x;
        nz = inverse * edge->z;
        point = &track->points[segment];
        dx = position->x - point->x;
        dz = position->z - point->z;
        cross = dz * edge->x - dx * edge->z;
        if (0.0f < cross) {
            position->z -= nx * cross;
            position->x += nz * cross;
        }
    }
    func_033008(state, position, segment);
}
