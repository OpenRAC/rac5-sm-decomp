/* LEVEL_10.REL [0x1C80F8, 0x1C8250), USA.
 * The pinned GNU EE route links all 344 bytes exactly in isolation.
 * The target query and strength selector have conflicting declarations
 * in other callers. Review their corrected object replays before integration.
 */
typedef struct Moby Moby;

typedef struct {
    char reserved[0x20];
    int (*hit)(Moby *target, int kind, int count, float *position,
                float *direction, Moby *source, float strength);
} TargetHandlers;

struct Moby {
    char reserved[0x20];
    float direction[4];
    float position[4];
    TargetHandlers *handlers;
    char reserved_44[2];
    unsigned char state;
};

extern float D_00222DB0[][4][4];
extern int D_00223780;

extern void func_07D6C8(void *object, float *position, int joint);
extern unsigned int func_01BA68(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);
extern int func_027B98(void);

void func_1C80F8(Moby *moby)
{
    float position[4];
    Moby *targets[32];
    unsigned int count;
    unsigned int i;

    if (moby->state == 0)
        return;

    position[3] = 1.0f;
    if (moby->state == 1)
        func_07D6C8(moby, position, 13);
    else
        func_07D6C8(moby, position, 7);

    count = func_01BA68(targets, 32, position, 0x129, 0x101, 0.5f, 10, 1);
    for (i = 0; i < count; ++i) {
        Moby *target = targets[i];
        TargetHandlers *handlers;
        if (target == 0 || target == moby)
            continue;

        handlers = target->handlers;
        if (handlers->hit != 0) {
            int index = func_027B98();
            float strength = D_00222DB0[D_00223780 - 1][index][0];
            handlers->hit(target, 2, 1, position, moby->direction, moby, strength);
        }
    }
}
