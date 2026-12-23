/* RAC5 role
 * Symbol: func_138478
 * Name: MarkVisibleRingOwners
 * Kind: descriptive
 * Subsystem: Skyboard race / Effects
 * Confidence: high
 * Behavior: Goes through the list of up to 64 objects that asked for rings
 *   in this frame. It stores their number in D_001DA5D0, tests each object as
 *   a sphere against five view planes, sets the visible byte of the state of
 *   each object inside them and counts those in D_001DA5D1. At the end the
 *   list is empty. The argument of the callback is not read.
 * Evidence: No direct call exists: LEVEL_22:0x110BD8 adds an object to the
 *   list in D_00362E90 and hands this address to LEVEL_22:0x073620 when it
 *   adds the first one. The planes lie at 0x60 of the view in D_001C9540, as
 *   in the accepted sphere tests, and the radius is the first value of the
 *   settings that the ring drawing LEVEL_22:0x1111C8 uses.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x138478; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x138478 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Plane;

typedef struct {
    char pad000[0x1FC];
    unsigned char visible;
} State;

typedef struct {
    float size;
} Settings;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x18];
    Settings *settings;
    State *state;
} Actor;

typedef struct {
    Actor *actors[64];
    char pad100[0x44];
    void *texture;
    char pad148[4];
    void *vertices;
    void *indices;
    int count;
} Assets;

typedef struct {
    char pad00[0x60];
    Plane planes[5];
} View;

extern Assets D_00362E90;
extern View *D_001C9540;
extern unsigned char D_001DA5D0;
extern unsigned char D_001DA5D1;

static __inline__ unsigned char IsVisible(const Vec3 *center, float radius)
{
    const Plane *plane = D_001C9540->planes;
    const Plane *end = plane + 5;

    do {
        if (center->x * plane->x + center->y * plane->y + center->z * plane->z + plane->w < -radius) {
            return 0;
        }
        plane++;
    } while (plane != end);
    return 1;
}

void func_138478(void *argument)
{
    int i;

    D_001DA5D0 = D_00362E90.count;
    D_001DA5D1 = 0;
    for (i = 0; i < D_00362E90.count; i++) {
        Actor *actor = D_00362E90.actors[i];

        if (actor != 0) {
            State *state = actor->state;

            if (IsVisible(&actor->position, actor->settings->size)) {
                state->visible = 1;
                D_001DA5D1++;
            }
        }
    }
    D_00362E90.count = 0;
}
