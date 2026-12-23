/* RAC5 role
 * Symbol: func_1EF070
 * Name: SurvivalBot_UpdateLights
 * Kind: inferred
 * Subsystem: Survival bots / Per-frame handler
 * Confidence: medium
 * Behavior: Handler of a spawned bot object. In mode 32 it calls func_16BF20
 *   with 0xCC once. In modes 8 to 12 it stores the difference between the
 *   object's position and joint 13; in mode 18 it stores the position of joint
 *   8 once. While the drawn byte is clear it draws a camera-facing sprite in
 *   the state's color at joints 8, 10 and 12, with sizes 0.22, 0.15 and 0.15,
 *   for the active view, and then sets the byte.
 * Evidence: The accepted spawn function at LEVEL_04:0x1C30D8 installs it as
 *   the update handler of the object that it creates, func_085008 returns the
 *   position of a joint and func_0A2860 draws a textured sprite. The class
 *   name comes from the neighbouring SurvivalBot slots and is an assumption.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1EF070; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1EF070 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x24];
    unsigned int color;
    Vec3 grip;
    char pad34[0x14];
    Vec3 offset;
    char pad54[0x68];
    unsigned char lights_drawn;
    unsigned char sound_played;
    char padBE;
    unsigned char grip_stored;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[9];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Actor;

extern unsigned int D_0023F334;
extern struct {
    int texture;
} D_00252660;

extern void func_085008(void *object, float *out, int joint);
extern int func_0A13C8(int view, int alternate);
extern void func_0A2860(int context, float *point, int texture, float half_width, float half_height, unsigned int color, int depth_bias);
extern void func_16BF20(Actor *actor, unsigned char kind);

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void DrawLight(Vec3 *position, int texture, float size, unsigned int color)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_0023F334 & (1 << view))
            func_0A2860(func_0A13C8(view, 0), &position->x, texture, size, size, color, 0);
    }
}

void func_1EF070(Actor *actor)
{
    State *state = actor->state;
    Vec3 joint;

    if (actor->mode == 32 && !state->sound_played) {
        func_16BF20(actor, 0xCC);
        state->sound_played = 1;
    }
    if (actor->mode >= 8 && actor->mode <= 12) {
        func_085008(actor, &joint.x, 13);
        Subtract(&state->offset, &actor->position, &joint);
    } else if (!state->grip_stored && actor->mode == 18) {
        func_085008(actor, &joint.x, 8);
        Copy(&state->grip, &joint);
        state->grip_stored = 1;
    }
    if (!state->lights_drawn) {
        func_085008(actor, &joint.x, 8);
        DrawLight(&joint, D_00252660.texture, 0.22f, state->color);
        func_085008(actor, &joint.x, 10);
        DrawLight(&joint, D_00252660.texture, 0.15f, state->color);
        func_085008(actor, &joint.x, 12);
        DrawLight(&joint, D_00252660.texture, 0.15f, state->color);
        state->lights_drawn = 1;
    }
}
