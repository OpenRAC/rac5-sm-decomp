/* RAC5 role
 * Symbol: func_116978
 * Name: MarkVisibleRaceRings
 * Kind: descriptive
 * Subsystem: Skyboard race / Track objects
 * Confidence: high
 * Behavior: Tests every queued ring against the five planes of the view
 *   volume, using its position and ten times its radius, and sets the visible
 *   flag in the state of each ring that is not completely outside. The queue
 *   is emptied at the end. The argument of the callback is not read.
 * Evidence: No direct call exists: LEVEL_22:0x1160A0 fills the queue
 *   D_002E7880 and registers this function when the first object is added. The
 *   planes come from the active view D_001554C0. The functions around it
 *   belong to the class AirRaceRings.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x116978; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x116978 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Plane;

typedef struct {
    char pad00[0x60];
    Plane planes[5];
} View;

typedef struct {
    char pad00[0x8C];
    float radius;
    char pad90[0x15];
    unsigned char visible;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x1C];
    State *state;
} Object;

typedef struct {
    Object *items[0x44];
    int count;
} Queue;

extern View *D_001554C0;
extern Queue D_002E7880;

static __inline__ unsigned char IsInView(const Vec3 *center, float radius)
{
    View *view = D_001554C0;
    Plane *plane = view->planes;
    Plane *end = view->planes + 5;
    float limit = -radius;

    do {
        if (center->x * plane->x + center->y * plane->y + center->z * plane->z + plane->w < limit) {
            return 0;
        }
        plane++;
    } while (plane != end);
    return 1;
}

void func_116978(void *argument)
{
    int index;

    for (index = 0; index < D_002E7880.count; index++) {
        Object *object = D_002E7880.items[index];

        if (object != 0) {
            State *state = object->state;

            if (IsInView(&object->position, state->radius * 10.0f)) {
                state->visible = 1;
            }
        }
    }
    D_002E7880.count = 0;
}
