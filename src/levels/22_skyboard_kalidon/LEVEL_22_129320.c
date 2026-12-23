/* RAC5 role
 * Symbol: func_129320
 * Name: FlyingCarLightweightPathed_Update
 * Kind: descriptive
 * Subsystem: Objects / Flying cars
 * Confidence: high
 * Behavior: Frame update of a path with lightweight cars. It adds one to the
 *   timer of the object. In mode 1 it fills the path once: it creates cars
 *   from the start to the last point, spaced by speed times interval, or
 *   evenly by the stored number of cars when that is not zero. It stops at the
 *   first car that cannot be created and then sets mode 0, in which nothing
 *   more is done.
 * Evidence: The class callback table names this function
 *   FlyingCarLightweightPathed::update. func_128238 creates one item at the
 *   given path position and returns 0 when none is available; the activation
 *   function at LEVEL_01:0x1786A8 computes the speed at 0x08 of the state. The
 *   exact unit of the interval at 0x30 is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x129320; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x129320 */
typedef struct {
    int pad00;
    float *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    char pad04[0x2C];
    float interval;
    char pad34[4];
    unsigned int cars;
} Vars;

typedef struct {
    char pad00[8];
    float speed;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Vars *vars;
    State *state;
    char pad5C[0x14];
    float time;
} Moby;

extern int func_128238(Moby *moby, float life);

void func_129320(Moby *moby)
{
    Vars *vars = moby->vars;
    State *state = moby->state;
    float life;

    moby->time += 1.0f;
    switch (moby->mode) {
    case 0:
        break;
    case 1:
        if (vars->cars == 0) {
            for (life = 0.0f; life < vars->path->count; life += state->speed * vars->interval) {
                if (!func_128238(moby, life))
                    break;
            }
        } else {
            for (life = 0.0f; life < vars->path->count; life += (float)vars->path->count / vars->cars) {
                if (!func_128238(moby, life))
                    break;
            }
        }
        moby->mode = 0;
        break;
    }
}
