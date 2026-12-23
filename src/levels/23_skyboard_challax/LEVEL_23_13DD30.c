/* RAC5 role
 * Symbol: func_13DD30
 * Name: MarkVisibleRaceRings
 * Kind: descriptive
 * Subsystem: Skyboard race / Track objects
 * Confidence: high
 * Behavior: Tests every queued ring against the five planes of the view
 *   volume, using its position and ten times its radius, and sets the visible
 *   flag in the state of each ring that is not completely outside. The queue
 *   is emptied at the end. The argument of the callback is not read.
 * Evidence: No direct call exists: LEVEL_22:0x1160A0 fills the queue
 *   D_00363498 and registers this function when the first object is added. The
 *   planes come from the active view D_001C9540. The functions around it
 *   belong to the class AirRaceRings.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x13DD30; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x13DD30 */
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

extern View *D_001C9540;
extern Queue D_00363498;

static __inline__ unsigned char IsInView(const Vec3 *center, float radius)
{
    View *view = D_001C9540;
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

void func_13DD30(void *argument)
{
    int index;

    for (index = 0; index < D_00363498.count; index++) {
        Object *object = D_00363498.items[index];

        if (object != 0) {
            State *state = object->state;

            if (IsInView(&object->position, state->radius * 10.0f)) {
                state->visible = 1;
            }
        }
    }
    D_00363498.count = 0;
}
