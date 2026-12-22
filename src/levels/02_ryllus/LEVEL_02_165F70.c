/* RAC5 role
 * Symbol: func_165F70
 * Name: UpdateCarrier
 * Kind: inferred
 * Subsystem: Cutscene / Carrier
 * Confidence: medium
 * Behavior: Per-frame update of the object that enters the scene. State 0
 *   waits until one of eight slot objects in state 0x16 enters its area and
 *   takes it as partner; state 1 moves the partner toward the follow point,
 *   turns it and makes it fall while it is above the source object; state 2
 *   moves it until it arrives and then hands it back; state 3 sends every
 *   waiting slot object away. At the end it advances its own path while the
 *   moving flag is set.
 * Evidence: The class callback table names this function
 *   CBEnterCutscene::update. func_166428 changes the state, func_0306C0 and
 *   func_013A90 move and turn the partner, and func_166620 with func_166B00
 *   step the stored path. The meaning of partner states 0x12 and 0x16 is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x165F70; one complete USA placement
 */

/* LEVEL_02.REL:0x165F70 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float f[9];
} Basis;

typedef struct {
    Obj *owner;
    char pad04[0x18];
} Slot;

typedef struct {
    Slot slots[8];
} SlotTable;

typedef struct {
    char pad00[0x1C];
    void (*update)(Obj *self, float elapsed);
} Class;

typedef struct {
    char pad00[8];
    unsigned char ready;
} SourceData;

typedef struct {
    float x;
    float z;
    float turn;
    char pad0C[0x1C];
} Follow;

typedef struct {
    const void *area;
    Obj *partner;
    Obj *source;
    Obj *holder;
    char pad10[0x10];
    Follow follow;
    char pad48[0x0C];
    float fall_speed;
    char pad58[4];
    unsigned char falling;
} State;

struct Obj {
    char pad00[0x30];
    Vec4 pos;
    Class *class;
    char pad44;
    unsigned char state;
    unsigned char moving;
    char pad47[0x0D];
    void *data;
};

extern float D_002227C0;
extern float D_00222B44;
extern float D_00233F70[];
extern float D_00233FA0[];

extern float sqrtf(float x);
extern int func_08B060(const void *area, const Vec4 *point);
extern void func_166428(Obj *o, unsigned char old_state, unsigned char new_state);
extern void func_129E28(Basis *out, Obj *o);
extern void func_129E78(Obj *o, Basis *in);
extern int func_0306C0(float amount, Follow *follow, Obj *actor, float *settings, unsigned int flags);
extern void func_013A90(Obj *o, float *turn_x, float *turn_z, Vec4 *target, float *spring);
extern int func_014C20(Vec4 *pos, void *out, int hit, float radius);
extern void func_1698B8(Obj *o, int state, int action);
extern int func_166620(Obj *o);
extern int func_166B00(Obj *o);

static inline Obj *SlotOwner(Obj *holder, unsigned char slot)
{
    return ((SlotTable *)holder->data)->slots[slot].owner;
}

static inline void SetLength(float *x, float *z, float wanted)
{
    float square = *x * *x + *z * *z;
    float length;

    if (square < 2.384185791015625e-07f)
        return;
    length = sqrtf(square);
    square = wanted / length;
    *x = square * *x;
    *z = square * *z;
}

void func_165F70(Obj *o, float elapsed)
{
    State *state = (State *)o->data;
    Basis basis;
    Vec4 pull;
    Vec4 dir;

    if (o->state == 0) {
        unsigned int i;

        for (i = 0; i < 8; i++) {
            Obj *partner = SlotOwner(state->holder, i);

            if (partner != 0 && partner->state == 0x16 && func_08B060(state->area, &partner->pos)) {
                state->partner = partner;
                func_166428(o, o->state, 1);
            }
        }
    } else if (o->state == 1) {
        Obj *partner = state->partner;
        int moved;

        func_129E28(&basis, partner);
        if (!state->falling)
            moved = func_0306C0(D_002227C0, &state->follow, partner, D_00233F70, 0);
        else
            moved = func_0306C0(D_002227C0, &state->follow, partner, D_00233FA0, 0);
        if (moved == 0) {
            func_166428(o, o->state, 2);
        } else {
            func_129E78(partner, &basis);
            {
                Follow *to = &state->follow;
                Vec4 *from = &partner->pos;

                pull.x = to->x - from->x;
                pull.z = to->z - from->z;
                pull.w = pull.y = 0.0f;
            }
            SetLength(&pull.x, &pull.z, 1.0f);
            func_013A90(partner, &state->follow.turn, &state->follow.turn, &pull, D_00233F70 + 3);
        }
        if (!func_014C20(&partner->pos, 0, 0, 0.2f) && state->source->pos.y < partner->pos.y) {
            state->fall_speed -= D_00222B44;
            state->falling = 1;
            state->partner->pos.y += state->fall_speed;
        } else {
            state->falling = 0;
            state->fall_speed = 0.0f;
        }
    } else if (o->state == 2) {
        Obj *partner = state->partner;

        func_129E28(&basis, partner);
        if (func_0306C0(D_002227C0, &state->follow, partner, D_00233F70, 0) == 0) {
            state->partner->state = 0x12;
            state->partner->class->update(partner, elapsed);
            if (((SourceData *)state->source->data)->ready)
                func_166428(o, o->state, 0);
            else
                func_166428(o, o->state, 3);
        } else {
            func_129E78(partner, &basis);
            {
                Follow *to = &state->follow;
                Vec4 *from = &partner->pos;

                dir.x = to->x - from->x;
                dir.z = to->z - from->z;
                dir.w = dir.y = 0.0f;
            }
            SetLength(&dir.x, &dir.z, 1.0f);
            func_013A90(partner, &state->follow.turn, &state->follow.turn, &dir, D_00233F70 + 3);
        }
    } else if (o->state == 3) {
        unsigned int i;

        for (i = 0; i < 8; i++) {
            Obj *partner = SlotOwner(state->holder, i);

            if (partner != 0 && partner->state == 0x16 && func_08B060(state->area, &partner->pos))
                func_1698B8(partner, partner->state, 6);
        }
    }
    if (o->moving == 1 && func_166620(o) && !func_166B00(o))
        o->moving = 0;
}
