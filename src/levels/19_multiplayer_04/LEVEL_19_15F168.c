/* RAC5 role
 * Symbol: func_15F168
 * Name: UpdateRespawn
 * Kind: inferred
 * Subsystem: Moby / Respawn
 * Confidence: medium
 * Behavior: Runs the respawn sequence of a linked object: takes it out,
 *   waits, creates two effects in front of it and puts it back.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15F168; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x15F168 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Moby;

struct Model {
    char pad00[0x14];
    void (*start)(struct Moby *moby);
    void (*stop)(struct Moby *moby);
    char pad1C[0x24];
    unsigned short visible;
    unsigned short hidden;
};

struct Moby {
    char pad00[0x10];
    struct Vec direction;
    char pad1C[0x14];
    struct Vec position;
    char pad3C[4];
    struct Model *model;
    char pad44[1];
    unsigned char state;
    unsigned char phase;
    char pad47[0x1D];
    int flags;
};

struct Respawn {
    struct Moby *moby;
    int blocked;
    float delay;
    int step;
    void *marker;
    float wait;
};

struct Settings {
    char pad00[8];
    float delay;
};

extern struct Settings D_001BF060;
extern char D_001BF080[];
extern struct Vec D_001CDF48;
extern void *func_15F4A8(struct Moby *owner);
extern void func_15F4F0(struct Moby *owner, void *marker);
extern void func_066878(void *marker, void *settings, struct Vec *position, struct Moby *target, struct Moby *moby);
extern void func_066A80(void *settings, struct Moby *moby, int mode, struct Vec *color, struct Vec *position);

static inline void SetVisible(struct Moby *moby, int visible)
{
    if ((moby->flags & 1) != visible && moby->model != 0) {
        if (visible) {
            moby->model->visible++;
        } else {
            moby->model->visible--;
        }
    }
    if (visible) {
        moby->flags |= 1;
    } else {
        moby->flags &= ~1;
    }
}

static inline void ResetState(struct Moby *moby)
{
    moby->phase = 0;
    moby->state = 0;
}

static inline void Unlock(struct Moby *moby)
{
    if ((moby->flags & 6) != 0 && moby->model != 0) {
        moby->model->hidden--;
    }
    moby->flags &= ~6;
}

static inline void AddScaled(struct Vec *out, struct Vec *a, struct Vec *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void func_15F168(struct Moby *owner, struct Respawn *respawn, float step)
{
    struct Vec position;

    switch (respawn->step) {
    case 0:
        if ((respawn->moby->flags & 0x200000) != 0) {
            respawn->moby->flags |= 0x20;
            SetVisible(respawn->moby, 0);
            respawn->moby->flags &= ~0x200000;
            Unlock(owner);
            respawn->step = 1;
            respawn->moby->model->stop(respawn->moby);
        }
        break;
    case 1:
        if (respawn->blocked == 0) {
            respawn->step = 2;
            respawn->delay = respawn->wait;
        }
        break;
    case 2:
        respawn->delay -= step;
        if (respawn->delay <= 0.0f) {
            AddScaled(&position, &respawn->moby->position, &respawn->moby->direction, 4.0f);
            respawn->marker = func_15F4A8(owner);
            if (respawn->marker != 0) {
                func_066878(respawn->marker, D_001BF080, &position, respawn->moby, respawn->moby);
            }
            respawn->step = 4;
            respawn->delay = 1.0f;
        }
        break;
    case 4:
        respawn->delay -= step;
        if (respawn->delay <= 0.0f) {
            respawn->step = 3;
            respawn->delay = D_001BF060.delay;
            AddScaled(&position, &respawn->moby->position, &respawn->moby->direction, 10.0f);
            func_066A80(&D_001BF060, respawn->moby, 1, &D_001CDF48, &position);
        }
        break;
    case 3:
        respawn->delay -= step;
        if (respawn->delay <= 0.0f) {
            respawn->step = 5;
        }
        break;
    case 5:
        respawn->moby->flags &= ~0x20;
        SetVisible(respawn->moby, 1);
        ResetState(respawn->moby);
        respawn->moby->model->start(respawn->moby);
        respawn->step = 0;
        respawn->delay = 0.0f;
        respawn->blocked = 0;
        func_15F4F0(owner, respawn->marker);
        respawn->marker = 0;
        break;
    }
}
