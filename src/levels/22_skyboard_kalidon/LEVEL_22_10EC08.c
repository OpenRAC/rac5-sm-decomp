/* RAC5 role
 * Symbol: func_10EC08
 * Name: UpdateAirRaceCameraCurve
 * Kind: descriptive
 * Subsystem: Air race / Camera
 * Confidence: high
 * Behavior: Per-frame update of an AirRaceCameraCurve. Copies the position
 *   of the watched rider (the one selected by D_00153CFC, else the main rider)
 *   to the state. When the object is active and that position is inside one of
 *   its four regions, it applies a fixed camera setup through func_003800,
 *   advances the tick counter, passes the inverted flag to func_058A58 and
 *   runs the step of the current mode, followed by func_10EED8 when the step
 *   succeeds. Outside all regions it only resets the tick counter.
 * Evidence: The class callback table names AirRaceCameraCurve::update.
 *   func_0764B0 is the accepted point in volume test and func_1311E0 returns a
 *   record by index. The 19 float parameters of func_003800 and the three
 *   modes are not identified further.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10EC08; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x10EC08 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3c[0x108 - 0x3c];
    unsigned short mode;
} Rider;

typedef struct {
    void *region[4];
    char pad10[0x2a];
    unsigned char invert;
} Regions;

typedef struct {
    char pad00[0x54];
    Vec3 reference;
    char pad60[0x20];
    float ticks;
    char pad84[6];
    unsigned char mode;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char active;
    char pad46[0xe];
    Regions *regions;
    State *state;
} Obj;

extern Rider D_00186D40;
extern int D_00153CFC;
extern int D_001668A4;

extern int func_1311E0(int, unsigned int);
extern int func_0764B0(void *, float *);
extern void func_0319C0(void *);
extern void func_003800(float, float, float, float, float, float, float, float,
                       float, float, float, float, float, float, float, float,
                       float, float, float);
extern void func_058A58(int);
extern void func_10EE78(char *);
extern int func_10F2C8(Obj *);
extern int func_10F3D0(Obj *);
extern int func_10F568(Obj *);
extern void func_10EED8(Obj *);

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline int Step(Obj *obj, State *state)
{
    if (state->mode == 1)
        return func_10F2C8(obj);
    if (state->mode == 2)
        return func_10F3D0(obj);
    return func_10F568(obj);
}

void func_10EC08(Obj *obj)
{
    Rider *rider = &D_00186D40;
    Regions *regions = obj->regions;
    State *state = obj->state;
    Rider *watched;
    int inside;
    unsigned char i;

    if (D_00153CFC < 0) {
        Copy(&state->reference, &rider->position);
    } else if (D_001668A4 != 0) {
        watched = (Rider *)func_1311E0(D_001668A4, (unsigned char)D_00153CFC);
        if (watched != 0)
            Copy(&state->reference, &watched->position);
        else
            Copy(&state->reference, &rider->position);
    }
    if (obj->active != 1)
        return;
    inside = 0;
    for (i = 0; i < 4; i++) {
        if (regions->region[i] != 0 && func_0764B0(regions->region[i], &state->reference.x))
            inside = 1;
    }
    if (!inside) {
        state->ticks = 0.0f;
        return;
    }
    func_0319C0(rider);
    func_003800(0.3f, 0.7f, 0.4f, 0.2f, -0.6f, 0.6f, 0.2f, 0.686f, 2.0f, 1.0f, 0.400000035762786865234375f, 0.7f,
                0.0f, 0.0f, 1.0f, 0.2f, 1.2f, 0.1f, 1.0f);
    if (rider->mode == 5)
        return;
    state->ticks += 1.0f;
    func_058A58(regions->invert == 0);
    func_10EE78((char *)obj);
    if (Step(obj, state))
        func_10EED8(obj);
}
