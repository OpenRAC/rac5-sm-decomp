/* RAC5 role
 * Symbol: func_1D1740
 * Name: UpdateRatchetDecoyInner
 * Kind: descriptive
 * Subsystem: Moby classes / RatchetDecoyInner
 * Confidence: high
 * Behavior: Per-frame update of the inner part of the Ratchet decoy. While
 *   spawning it runs three slots: the first that reports status 1 shows the
 *   decoy and its shell and starts the first flash ring, and status 3 ends the
 *   spawning. It then follows the pose of its parent, or removes itself when
 *   the parent is gone. In mode 3 it fades by 20.4 per frame and is removed at
 *   zero; otherwise a timer leads to mode 3. The two flash rings widen, fade
 *   and are drawn, the second starting when the first drops below 1. Finally
 *   it sets or clears one flag bit of the target depending on whether the
 *   target is within 10 units.
 * Evidence: The class table names this slot RatchetDecoyInner::update.
 *   func_139898 and func_134E80 are the pose copies of the attachment code,
 *   func_233E00 converts the fade to an unsigned byte that becomes the top
 *   byte of the color, and func_117578 receives a texture handle, two axes and
 *   the ring record. The meaning of the target flag 0x40000000000 is not
 *   established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1D2C40
 */

/* LEVEL_08.REL:0x1D2C40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x30];
    signed char status;
    char pad31[0x3C - 0x31];
} Slot;

typedef struct {
    float width;
    float height;
    float fade;
    char pad0C[0x20 - 0xC];
    unsigned int color;
} Ring;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} ModelInfo;

typedef struct {
    char pad00[0x10];
    ModelInfo *info;
} Model;

typedef struct {
    float transform[16];
    Model *model;
    char pad44[0x64 - 0x44];
    int flags;
} Part;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x960 - 0x40];
    unsigned long flags;
} Target;

typedef struct {
    Target *target;
    char pad04[0x20 - 4];
    Part *shell;
    float fade;
    Part *parent;
    char local[0x30];
    char pose[0x30];
    Ring rings[2];
    Slot slots[3];
    unsigned char spawning;
    unsigned char first_active;
    unsigned char second_active;
} DecoyState;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char mode;
    char pad46[0x58 - 0x46];
    DecoyState *state;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
} Decoy;

extern float D_002521F0;
extern struct {
    int handle;
} D_00252210;
extern void func_0737D0(Slot *slot);
extern void func_139898(Decoy *decoy, char *pose, Part *parent);
extern void func_134E80(char *local, Part *parent);
extern void func_0845F8(Decoy *decoy, int notify);
extern unsigned int func_233E00(float value);
extern void func_117578(int texture, Vec4 *position, Vec4 *up, Ring *ring, Vec4 *forward);
extern void func_1D1C58(Decoy *decoy);

static __inline__ void CopyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static __inline__ float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ unsigned char IsFinished(const Slot *slot)
{
    return slot->status == 3;
}

void func_1D1740(Decoy *decoy)
{
    DecoyState *state;
    Target *target;
    Slot *slot;
    unsigned int i;

    state = decoy->state;
    target = state->target;
    if (state->spawning) {
        for (i = 0; i < 3; i++) {
            slot = &state->slots[i];
            func_0737D0(slot);
            if (slot->status == 1 && decoy->mode == 0) {
                decoy->flags &= ~0x20;
                state->shell->flags &= ~0x20;
                decoy->mode = 1;
                state->first_active = 1;
            } else if (IsFinished(slot)) {
                state->spawning = 0;
            }
        }
    }

    if (state->parent != 0) {
        if ((state->parent->flags & 0xF) == 1) {
            if (state->parent->model->info->flags & 8) {
                func_139898(decoy, state->pose, state->parent);
                func_134E80(state->local, state->parent);
                if (state->shell != 0)
                    CopyTransform(state->shell->transform, (const float *)decoy);
            }
        } else {
            func_0845F8(decoy, 1);
            return;
        }
    }

    if (decoy->mode == 3) {
        if (state->fade != 0.0f) {
            state->fade -= (17.0f * STEP);
            if (state->fade < 0.0f)
                state->fade = 0.0f;
            decoy->color = (func_233E00(state->fade) << 24) | (decoy->color & 0xFFFFFF);
        } else {
            func_0845F8(decoy, 1);
            return;
        }
    } else {
        decoy->timer -= 1.0f;
        if (decoy->timer <= 0.0f) {
            decoy->mode = 3;
            decoy->timer = 0.0f;
            return;
        }
    }

    if (state->first_active) {
        state->rings[0].fade += -0.1f;
        state->rings[0].width += 0.1f;
        state->rings[0].height += 0.2f;
        if (state->rings[0].fade < 1.0f)
            state->second_active = 1;
        if (state->rings[0].fade > 0.0f) {
            float ratio = state->rings[0].fade / D_002521F0;

            state->rings[0].color = ((int)(ratio * 255.0f) << 24) | 0xFFFFFF;
            func_117578(D_00252210.handle, &decoy->position, &decoy->up, &state->rings[0], &decoy->forward);
        } else {
            state->first_active = 0;
        }
    }
    if (state->second_active) {
        state->rings[1].fade += -0.1f;
        state->rings[1].width += 0.1f;
        state->rings[1].height += 0.2f;
        if (state->rings[1].fade > 0.0f) {
            float ratio = state->rings[1].fade / D_002521F0;

            state->rings[1].color = ((int)(ratio * 255.0f) << 24) | 0xFFFFFF;
            func_117578(D_00252210.handle, &decoy->position, &decoy->up, &state->rings[1], &decoy->forward);
        } else {
            state->second_active = 0;
        }
    }

    if (DistanceSquared(&state->target->position, &decoy->position) < 100.0f) {
        func_1D1C58(decoy);
        target->flags &= ~0x40000000000UL;
    } else {
        target->flags |= 0x40000000000UL;
    }
}
