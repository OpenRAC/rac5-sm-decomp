/* RAC5 role
 * Symbol: func_1B22A0
 * Name: SetBossState
 * Kind: descriptive
 * Subsystem: Bosses / Level 08
 * Confidence: high
 * Behavior: Moves the boss of the level to another state. It first undoes
 *   what the old state set: a flag of the boss or the control flags of the
 *   player. The new state then plays a movie, places the boss at its anchor
 *   and locks the player, creates seven helper objects with a sound, moves the
 *   player to the arena, starts the last movie, sets a 22 second timer with an
 *   animation, or removes the helpers after a hit. The state number is stored
 *   at the end.
 * Evidence: func_027038 plays a movie with completion callbacks that call
 *   this function again with the next state, func_0844E0 creates the helpers
 *   by model hash as in LEVEL_08:0x1B2B20, func_051010 places the player
 *   object D_002843D0 with a matrix, and func_084C98 starts an animation. The
 *   original boss name is not in this code.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B22A0; one complete USA placement
 */

/* LEVEL_08.REL:0x1B22A0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int hash;
    char pad28[0x1C];
} Model;

typedef struct {
    char pad00[0x34];
    Model *models;
    unsigned int count;
} ModelTable;

typedef struct {
    char pad00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct Voice Voice;
typedef struct Actor Actor;

typedef struct {
    char pad00[0xFE];
    unsigned short hitCount;
    char pad100[2];
    unsigned char hit;
    char pad103[0xD];
    int countdown;
    char pad114[0x88];
    Voice *movieVoice;
    unsigned char b1A0;
    char pad1A1[0x3B];
    Actor *helpers[7];
    char pad1F8[0x1A0];
    void *shield;
    Voice *voice;
    Voice *helperVoice;
    char pad3A4[0x24];
    unsigned char phase;
    unsigned char b3C9;
    unsigned char hasHelpers;
} State;

typedef struct {
    Actor *anchor;
    char pad04[0xC];
    char *record;
    char pad14[4];
    Actor *partner;
} Params;

typedef struct {
    char pad00[8];
    float rate;
} Animator;

struct Actor {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    unsigned char visible;
    char pad47;
    Animator *animator;
    char pad4C[8];
    Params *params;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    Matrix matrix;
    char pad40[0xC0];
    unsigned short state;
    char pad102[0x85E];
    unsigned long flags[2];
    char pad970[0x5A0];
    unsigned long moreFlags;
    char padF18[0xD0];
    void (*moved)(Vec3 *position);
} Player;

typedef void (*MovieCompletion)(void *context);

extern unsigned char D_0023CB40;
extern ModelTable *D_0024FC50;
extern int D_00251BD0;
extern int D_00251BD4;
extern int D_00251BD8;
extern const Matrix D_00261A40;
extern const Vec3 D_0026F558;
extern Player D_002843D0;
extern Sound *D_003E7BA0[7];

extern void func_003C08(int value);
extern void func_026EE0(void);
extern void func_027038(int slot, int index, MovieCompletion completion, MovieCompletion secondary, void *context, int a, int b);
extern void func_051010(Player *player, const Matrix *matrix);
extern void func_070288(Player *player, int flag);
extern int func_0703C8(Player *player);
extern Actor *func_0844E0(Model *model, unsigned int variant, Matrix *matrix, int alpha);
extern void func_084AC8(Actor *actor, float time, unsigned int index);
extern void func_084C98(Actor *actor, unsigned int index, float blend, int a, int b, float start);
extern void func_088940(Actor *actor, int sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_088AA8(Voice *voice);
extern void func_16F3F0(Actor *actor);
extern void func_16F600(Actor *actor, Vec3 *out);
extern void func_178428(char *record, unsigned char value);
extern void func_178460(char *record, unsigned char value);
extern void func_1897A0(Actor *actor);
extern void func_1B3528(Vec3 *position);
extern void func_1B36E8(Vec3 *position);
extern void func_1B4208(void *context);
extern void func_1B4228(void *context);
extern void func_1B4230(void *context);
extern void func_1B4250(void *context);
extern void func_1B4270(void *context);
extern void func_1B51A0(void *shield, int value);

static __inline__ void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void PlaceMatrix(Matrix *out, const Matrix *in, const Vec3 *position)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.w = in->position.w;
    out->position.x = position->x;
    out->position.y = position->y;
    out->position.z = position->z;
}

static __inline__ void SetMoved(void (*moved)(Vec3 *position))
{
    D_002843D0.moved = moved;
}

static __inline__ Model *FindModel(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->models[i].hash == hash)
            return &D_0024FC50->models[i];
    }
    return 0;
}

static __inline__ Actor *Create(unsigned int hash, Matrix *matrix, int alpha)
{
    Model *model = FindModel(hash);

    if (model == 0)
        return 0;
    return func_0844E0(model, hash, matrix, alpha);
}

static __inline__ void Play(Actor *actor, Sound *sound, Voice **handle)
{
    if (sound != 0)
        func_088940(actor, (int)sound, handle, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

static __inline__ void CreateHelpers(Actor *actor)
{
    State *state = actor->state;
    unsigned int i;

    if (!state->hasHelpers) {
        for (i = 0; i < 7; i++)
            state->helpers[i] = Create(0x75CAA72C, 0, 0xFF);
        state->hasHelpers = 1;
        Play(actor, D_003E7BA0[6], &state->helperVoice);
    }
}

static __inline__ void RemoveHelpers(Actor *actor)
{
    State *state = actor->state;
    unsigned int i;

    if (state->hasHelpers) {
        for (i = 0; i < 7; i++) {
            func_1897A0(state->helpers[i]);
            state->helpers[i] = 0;
        }
        state->hasHelpers = 0;
        if (state->helperVoice) {
            func_088AA8(state->helperVoice);
            state->helperVoice = 0;
        }
    }
}

static __inline__ void Animate(Actor *actor, unsigned int animation)
{
    func_084C98(actor, animation, 0.15f, 0, 1, 0.0f);
    actor->animator->rate = 2.0f;
}

static __inline__ int IsAway(void)
{
    return D_002843D0.state >= 0x28 && D_002843D0.state < 0x34;
}

void func_1B22A0(Actor *actor, unsigned int mode, int next)
{
    Params *params = actor->params;
    State *state = actor->state;
    Vec3 position;

    switch (mode) {
    case 6:
        actor->flags &= ~0x20;
        break;
    case 2:
        D_002843D0.flags[0] &= ~(1UL << 57);
        D_002843D0.flags[0] &= ~(1UL << 56);
        break;
    case 4:
        D_002843D0.flags[1] &= ~0x20UL;
        D_002843D0.flags[0] &= ~(1UL << 58);
        D_002843D0.moreFlags &= ~0x20UL;
        D_0023CB40 = 0;
        break;
    }
    switch (next) {
    case 1:
        func_027038(3, 0, func_1B4230, func_1B4208, actor, D_00251BD0, 1);
        func_178428(params->record, 1);
        params->partner->flags |= 0x10;
        break;
    case 2: {
        Actor *anchor;

        D_0023CB40 = 1;
        params->partner->flags |= 0x10;
        actor->flags &= ~0x20;
        anchor = params->anchor;
        func_16F3F0(anchor);
        func_16F600(anchor, &position);
        Copy(&actor->matrix.position, &position);
        actor->matrix.position.x += 5.0f;
        actor->matrix.position.y += 10.0f;
        actor->matrix.position.z += -20.0f;
        actor->visible = 0;
        state->b1A0 = 0xF;
        D_002843D0.flags[0] |= 1UL << 57;
        D_002843D0.flags[0] |= 1UL << 56;
        D_002843D0.flags[0] |= 1UL << 58;
        D_002843D0.flags[1] |= 0x20;
        D_002843D0.moreFlags |= 0x20;
        if (func_0703C8(&D_002843D0))
            func_070288(&D_002843D0, 1);
        position.z += 27.0f;
        func_1B36E8(&position);
        Play(actor, D_003E7BA0[0], &state->voice);
        Play(actor, D_003E7BA0[1], &state->movieVoice);
        break;
    }
    case 3:
        actor->flags &= ~0x20;
        func_178460(params->record, 1);
        func_16F600(params->anchor, &position);
        Copy(&actor->matrix.position, &position);
        actor->matrix.position.y += 10.0f;
        actor->matrix.position.z = D_002843D0.matrix.position.z + -60.0f;
        state->phase = 6;
        func_084AC8(actor, 0.0f, 6);
        position.z += 27.0f;
        actor->timer = 45.0f;
        func_1B36E8(&position);
        break;
    case 4:
        func_027038(4, 0, func_1B4250, func_1B4228, actor, D_00251BD4, 1);
        func_178460(params->record, 1);
        CreateHelpers(actor);
        SetMoved(func_1B3528);
        break;
    case 6:
        if (!IsAway()) {
            Matrix start;

            func_027038(1, 0, func_1B4270, func_1B4228, actor, D_00251BD8, 1);
            func_178428(params->record, 1);
            PlaceMatrix(&start, &D_00261A40, &D_0026F558);
            func_051010(&D_002843D0, &start);
            state->countdown = 0;
            actor->timer = 900.0f;
            actor->flags |= 0x20;
            func_003C08(1);
        }
        break;
    case 5:
    case 7:
        if (!IsAway())
            func_026EE0();
        break;
    case 8:
        actor->timer = 22.0f;
        func_1B51A0(state->shield, 2);
        actor->visible = 0;
        if (state->phase == 4) {
            state->phase = 3;
            Animate(actor, 3);
        }
        break;
    case 9:
        state->hitCount = 0x16;
        state->hit = 0;
        if (state->phase == 2) {
            state->phase = 5;
            Play(actor, D_003E7BA0[3], 0);
            Animate(actor, state->phase);
            RemoveHelpers(actor);
        }
        break;
    case 10:
        func_1B51A0(state->shield, 1);
        actor->timer = 22.0f;
        if (state->phase == 4) {
            actor->visible = 0;
            state->phase = 3;
            Animate(actor, 3);
        } else {
            actor->visible = 1;
        }
        break;
    }
    actor->mode = next;
}
