/* RAC5 role
 * Symbol: func_1B1E38
 * Name: UpdateLunaBossClosingPhase
 * Kind: inferred
 * Subsystem: Moby / LunaBoss
 * Confidence: medium
 * Behavior: Runs one phase of the Luna boss: shakes the controller, moves
 *   the camera and steps through five closing states.
 * Evidence: It calls func_1B1C98 (ReplaceQueuedObjects). Its case table has
 *   5 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B1E38; one complete USA placement
 */

/* LEVEL_08.REL:0x1B1E38 */
struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

struct Data {
    char pad000[0x1DC];
    char *drops[7];
    char pad1F8[0x1A8];
    void *voice;
    char pad3A4[0x20];
    float shake;
    unsigned char step;
    char pad3C9[1];
    unsigned char dropped;
};

struct Moby {
    char pad00[0x30];
    float position[4];
    char pad40[5];
    unsigned char state;
    unsigned char phase;
    char pad47[0x11];
    struct Data *data;
    char pad5C[0x14];
    float timer;
};

struct Class {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
};

struct Level {
    char pad00[0x34];
    struct Class *classes;
    unsigned int count;
};

struct Bank {
    char pad00[0x18];
    struct Sound *sound;
};

extern struct Level *D_0024FC50;
extern struct Bank D_003E7BA0;
extern void func_0BCE20(int owner, unsigned char flag, float value, float amount);
extern int func_1B38D0(struct Moby *moby);
extern float func_0013D8(void);
extern void func_003A58(float *position, int flag, float a, float b);
extern void func_003400(float a, float b);
extern void func_003C58(void);
extern void func_003C08(int value);
extern int func_084A40(struct Moby *moby, int flag);
extern void func_084C98(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern char *func_0844E0(void *type, unsigned int id, int flags, int color);
extern void func_088940(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern int func_189818(char *drop);
extern void func_1B1D88(struct Moby *moby);
extern void func_1B1C98(struct Moby *moby);
extern int func_1B00D8(struct Moby *moby);
extern void func_1B22A0(struct Moby *moby, int previous, int next);

static inline struct Class *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->classes[i].id == id) {
            return &D_0024FC50->classes[i];
        }
    }
    return 0;
}

static inline char *Create(unsigned int id)
{
    void *type = FindClass(id);

    if (type == 0) {
        return 0;
    }
    return func_0844E0(type, id, 0, 255);
}

static inline void PlaySound(struct Moby *moby, struct Sound *sound, void **handle)
{
    if (sound != 0) {
        func_088940(moby, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline void DropAll(struct Moby *moby)
{
    struct Data *data = moby->data;
    unsigned int i;

    if (data->dropped == 0) {
        for (i = 0; i < 7; i++) {
            data->drops[i] = Create(0x75CAA72C);
        }
        data->dropped = 1;
        PlaySound(moby, D_003E7BA0.sound, &data->voice);
    }
}

void func_1B1E38(struct Moby *moby)
{
    struct Data *data = moby->data;
    int near;
    int next;

    func_0BCE20(0x662, 90, 1.0f, data->shake);
    near = func_1B38D0(moby);
    func_003A58(moby->position, 0, 1.0f, -func_0013D8());
    func_003400(0.0f, 0.0f);
    func_003C58();
    func_003C08(0);
    moby->timer -= 1.0f;
    switch (moby->phase) {
    case 0:
        if (func_084A40(moby, 0) != 0) {
            data->step = 2;
            func_084C98(moby, 2, 0.15f, 0, 1, 0.0f);
            DropAll(moby);
            if (moby->timer <= 0.0f && func_189818(data->drops[0]) != 0) {
                func_1B1D88(moby);
            } else {
                moby->phase = 1;
            }
        }
        break;
    case 1:
        if (moby->timer <= 0.0f && func_189818(data->drops[0]) != 0) {
            func_1B1D88(moby);
        }
        break;
    case 2:
        if (moby->timer <= 0.0f) {
            moby->phase = 3;
        }
        break;
    case 3:
        if (near != 0) {
            func_1B1C98(moby);
        }
        break;
    case 4:
        if (moby->timer <= 0.0f) {
            next = func_1B00D8(moby);
            func_1B22A0(moby, moby->state, next);
        }
        break;
    }
}
