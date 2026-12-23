/* RAC5 role
 * Symbol: func_11B770
 * Name: UpdateVentTexturesAndVisibility
 * Kind: descriptive
 * Subsystem: Skyboard race / Track objects
 * Confidence: high
 * Behavior: Stores the number of queued air vents, tests each one against
 *   the five planes of the view volume, sets the visible flag of those that
 *   are not completely outside and counts them. It then advances four timers
 *   that wrap at their own limit, computes from them the four texture offsets
 *   of the vent cones, two scrolling forwards and two backwards, and empties
 *   the queue. The argument of the callback is not read.
 * Evidence: No direct call exists: LEVEL_22:0x11B040, called for AirRaceVent
 *   objects, fills the queue D_002E7C08 and registers this function for the
 *   first one. LEVEL_22:0x11B448 uses the four offsets as texture coordinates
 *   of the cone passes. D_001664B8 and D_001664B9 receive the two counts; who
 *   reads them is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x11B770; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x11B770 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Plane;

typedef struct {
    float u;
    float v;
} TexCoord;

typedef struct {
    char pad00[0x60];
    Plane planes[5];
} View;

typedef struct {
    char pad00[0xC];
    float radius;
} Params;

typedef struct {
    char pad00[0x24];
    Vec3 center;
    char pad30[0x48];
    unsigned char visible;
} State;

typedef struct {
    char pad00[0x54];
    Params *params;
    State *state;
} Object;

typedef struct {
    Object *items[0x20];
    char pad80[0x54];
    int count;
    float timers[4];
    TexCoord offsets[4];
} Resources;

extern View *D_001554C0;
extern unsigned char D_001664B8;
extern unsigned char D_001664B9;
extern Resources D_002E7C08;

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

static __inline__ float Wrap(float *value, float low, float high)
{
    float result = *value;

    if (result < low) {
        result = *value = high - (low - result);
    } else if (result > high) {
        result = *value = result - high + low;
    }
    return result;
}

void func_11B770(void *argument)
{
    int index;
    float first;
    float second;
    float third;
    float fourth;

    D_001664B8 = D_002E7C08.count;
    D_001664B9 = 0;
    for (index = 0; index < D_002E7C08.count; index++) {
        Object *object = D_002E7C08.items[index];

        if (object != 0) {
            State *state = object->state;

            if (IsInView(&state->center, object->params->radius)) {
                state->visible = 1;
                D_001664B9++;
            }
        }
    }
    D_002E7C08.timers[0] += 1.0f;
    Wrap(&D_002E7C08.timers[0], 0.0f, 6.99f);
    D_002E7C08.timers[1] += 1.0f;
    Wrap(&D_002E7C08.timers[1], 0.0f, 199.79999f);
    D_002E7C08.timers[2] += 1.0f;
    Wrap(&D_002E7C08.timers[2], 0.0f, 24.999f);
    D_002E7C08.timers[3] += 1.0f;
    Wrap(&D_002E7C08.timers[3], 0.0f, 45.0f);
    second = D_002E7C08.timers[1] / 199.79999f;
    first = D_002E7C08.timers[0] / 6.99f;
    fourth = D_002E7C08.timers[3] / 45.0f;
    third = D_002E7C08.timers[2] / 24.999f;
    D_002E7C08.offsets[1].v = first;
    D_002E7C08.offsets[1].u = second;
    D_002E7C08.offsets[0].v = 1.0f - first;
    D_002E7C08.offsets[0].u = 1.0f - second;
    D_002E7C08.offsets[3].v = third;
    D_002E7C08.offsets[3].u = 1.0f - fourth;
    D_002E7C08.offsets[2].v = 1.0f - third;
    D_002E7C08.offsets[2].u = fourth;
    D_002E7C08.count = 0;
}
