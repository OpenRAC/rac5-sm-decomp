/* USA LEVEL_22:0x10EC08. Updates the skyboard reference position, checks
 * the four regions, then dispatches the active mode. LEVEL_23 uses the
 * same layout with distinct module addresses.
 */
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

void func_10EC08(Obj *obj)
{
    Rider *rider = &D_00186D40;
    Regions *regions = obj->regions;
    State *state = obj->state;
    Rider *target;

    if (D_00153CFC < 0) {
        target = rider;
        state->reference.x = target->position.x;
        state->reference.y = target->position.y;
        state->reference.z = target->position.z;
    } else if (D_001668A4 != 0) {
        target = (Rider *)func_1311E0(D_001668A4, (unsigned char)D_00153CFC);
        if (target == 0)
            target = rider;
        state->reference.x = target->position.x;
        state->reference.y = target->position.y;
        state->reference.z = target->position.z;
    }

    if (obj->active == 1) {
        unsigned char i;
        int inside = 0;
        for (i = 0; i < 4; ++i)
            if (regions->region[i] && func_0764B0(regions->region[i], &state->reference.x))
                inside = 1;

        if (inside) {
            const float tick = 1.0f;
            int valid;
            func_0319C0(rider);
            func_003800(0.3f, 0.7f, 0.4f, 0.2f, -0.6f, 0.6f, 0.2f, 0.686f,
                        2.0f, tick, 0.400000035762786865234375f, 0.7f, 0.0f,
                        0.0f, tick, 0.2f, 1.2f, 0.1f, tick);
            if (rider->mode != 5) {
                state->ticks += tick;
                func_058A58(regions->invert == 0);
                func_10EE78((char *)obj);
                if (state->mode == 1)
                    valid = func_10F2C8(obj);
                else if (state->mode == 2)
                    valid = func_10F3D0(obj);
                else
                    valid = func_10F568(obj);
                if (valid)
                    func_10EED8(obj);
            }
        } else {
            state->ticks = 0.0f;
        }
    }
}

/* Local comparison with gnu-ee-trial.
 * LEVEL_22 624/624 bytes, 116 differing words, first at +0x40.
 * LEVEL_23 624/624 bytes, 121 differing words, first at +0x4.
 * Reopening condition
 * Trace the packed table through registration and indirect dispatch, then
 * test local binding and branch layout with the two modules.
 */
