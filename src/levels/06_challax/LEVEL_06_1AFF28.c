/* Update the scaled effect vector and complete the appropriate teardown. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0x10];
    float scale;
} Scale;

typedef struct {
    unsigned char reserved_00[0x1C];
    Scale *settings;
} ModelPart;

typedef struct {
    unsigned char reserved_00[4];
    ModelPart *part;
    unsigned char reserved_08[0x2C];
} ModelEntry;

typedef struct {
    unsigned char reserved_00[4];
    ModelEntry *entries;
} Model;

typedef struct {
    unsigned char reserved_00[0x30];
    void *effect;
} Settings;

typedef struct {
    unsigned char reserved_00[0x28];
    Vec3 vector;
    unsigned char reserved_34[0x2C];
    unsigned char effect_kind;
} Work;

typedef struct {
    unsigned char reserved_00[0x40];
    Model *model;
    unsigned char entry;
    unsigned char state;
    unsigned char reserved_46[0xE];
    Settings *settings;
    Work *work;
    unsigned char reserved_5C[8];
    unsigned int flags;
} Actor;

struct TableEnt1ACAE0 {
    unsigned char pad00[0x10];
    void (*fn10)(void *);
    unsigned char pad14[0x8];
};

struct O07C670;
extern struct TableEnt1ACAE0 D_00216498[];
extern char *func_084BA8(unsigned int index, int enabled);
extern int func_0766B0(char *actor, int mode);
extern void func_16B818(float *matrix);
extern void func_076268(struct O07C670 *actor, int notify);

static __inline__ void scale_vector(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void func_1AFF28(void *object)
{
    Actor *actor = object;
    Work *work = actor->work;
    Settings *settings = actor->settings;
    float scale = actor->model->entries[actor->entry].part->settings->scale;
    const Vec3 *preset = (const Vec3 *)func_084BA8(0x24, 1);

    scale_vector(&work->vector, preset, scale);

    if (actor->state == 0x15 && func_0766B0((char *)actor, 0)) {
        if (settings->effect != 0) {
            struct TableEnt1ACAE0 *entry;

            entry = (struct TableEnt1ACAE0 *)((char *)D_00216498
                + work->effect_kind * 0x1C);
            entry->fn10(settings->effect);
            settings->effect = 0;
        }
        func_16B818((float *)actor);
        func_076268((struct O07C670 *)actor, 1);
    } else if (actor->state == 0x20) {
        func_16B818((float *)actor);
        actor->flags |= 0x20000;
        func_076268((struct O07C670 *)actor, 1);
    }
}

/*
 * The GNU EE trial compiler and SN link reproduce the 312-byte USA body with
 * zero differing words. The default compiler differs in four words, first at
 * byte 0x10. Integrate with the typed callback field in both initializers at
 * 0x1B02A8 and 0x1B0520.
 */
