/* RAC5 role
 * Symbol: func_135728
 * Name: UpdateAirRaceCameraCurve
 * Kind: descriptive
 * Subsystem: Air race / Camera
 * Confidence: high
 * Behavior: Per-frame update of an AirRaceCameraCurve. Copies the position
 *   of the watched rider (the one selected by D_001C7D7C, else the main rider)
 *   to the state. When the object is active and that position is inside one of
 *   its four regions, it applies a fixed camera setup through func_003A90,
 *   advances the tick counter, passes the inverted flag to func_05C608 and
 *   runs the step of the current mode, followed by func_1359F8 when the step
 *   succeeds. Outside all regions it only resets the tick counter.
 * Evidence: The class callback table names AirRaceCameraCurve::update.
 *   func_07AF58 is the accepted point in volume test and func_17DEC0 returns a
 *   record by index. The 19 float parameters of func_003A90 and the three
 *   modes are not identified further.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x135728; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x135728 */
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

extern Rider D_002025C0;
extern int D_001C7D7C;
extern int D_001DBE24;

extern int func_17DEC0(int, unsigned int);
extern int func_07AF58(void *, float *);
extern void func_0352A0(void *);
extern void func_003A90(float, float, float, float, float, float, float, float,
                       float, float, float, float, float, float, float, float,
                       float, float, float);
extern void func_05C608(int);
extern void func_135998(char *);
extern int func_135DE8(Obj *);
extern int func_135EF0(Obj *);
extern int func_136088(Obj *);
extern void func_1359F8(Obj *);

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline int Step(Obj *obj, State *state)
{
    if (state->mode == 1)
        return func_135DE8(obj);
    if (state->mode == 2)
        return func_135EF0(obj);
    return func_136088(obj);
}

void func_135728(Obj *obj)
{
    Rider *rider = &D_002025C0;
    Regions *regions = obj->regions;
    State *state = obj->state;
    Rider *watched;
    int inside;
    unsigned char i;

    if (D_001C7D7C < 0) {
        Copy(&state->reference, &rider->position);
    } else if (D_001DBE24 != 0) {
        watched = (Rider *)func_17DEC0(D_001DBE24, (unsigned char)D_001C7D7C);
        if (watched != 0)
            Copy(&state->reference, &watched->position);
        else
            Copy(&state->reference, &rider->position);
    }
    if (obj->active != 1)
        return;
    inside = 0;
    for (i = 0; i < 4; i++) {
        if (regions->region[i] != 0 && func_07AF58(regions->region[i], &state->reference.x))
            inside = 1;
    }
    if (!inside) {
        state->ticks = 0.0f;
        return;
    }
    func_0352A0(rider);
    func_003A90(0.3f, 0.7f, 0.4f, 0.2f, -0.6f, 0.6f, 0.2f, 0.686f, 2.0f, 1.0f, 0.400000035762786865234375f, 0.7f,
                0.0f, 0.0f, 1.0f, 0.2f, 1.2f, 0.1f, 1.0f);
    if (rider->mode == 5)
        return;
    state->ticks += 1.0f;
    func_05C608(regions->invert == 0);
    func_135998((char *)obj);
    if (Step(obj, state))
        func_1359F8(obj);
}
