/* RAC5 role
 * Symbol: func_1B2F40
 * Name: UpdateVolumeOverrides
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Applies up to four settings while the tracked point is inside the volume.
 *   When the override test clears outside it, counts down from 1/50 second in steps of
 *   1/25 second.
 * Evidence: The volume test starts the timer. Three calls check value limits and the
 *   fourth uses an angular step of about 3.6 degrees. The individual controls are
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1B4478
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int w0;
    float f4;
    float f8;
    float fC;
    float f10;
    float timer;
} Owner;

typedef struct {
    char pad_00[0x45];
    unsigned char b45;
    char pad_46[0x54 - 0x46];
    Owner *owner;
} Obj;

extern char D_00221EC0[];
static __inline__ char *Cues(void)
{
    return D_00221EC0;
}

struct TriggerVolume;
extern int func_07D818(const struct TriggerVolume *volume, const float *point);
extern void func_0485E0(void);
extern void func_0036E8(float x, float y, int a, int b);
extern void func_003718(float x, float y, int a, int b);
extern void func_003888(float x, float y, int a, int b);
extern void func_003748(float x, float y, int a, int b);
extern void func_003BA0(int v);

void func_1B2F40(Obj *o)
{
    Owner *ow;
    float t;

    ow = o->owner;
    if (o->b45 == 0 && func_07D818((const struct TriggerVolume *)((const void *)ow->w0), (const float *)(Cues() + 0x30)) != 0) {
        o->b45 = 1;
        ow->timer = (1.0f / 50.0f);
    }
    if (o->b45 == 1) {
        if (((int (*)(void))func_0485E0)() == 0 && func_07D818((const struct TriggerVolume *)((const void *)ow->w0), (const float *)(Cues() + 0x30)) == 0) {
            t = ow->timer;
            ow->timer = t - (1.0f / 25.0f);
            if (t - (1.0f / 25.0f) < 0.0f)
                o->b45 = 0;
        } else {
            ow->timer = (1.0f / 50.0f);
        }
        if (o->b45 == 1) {
            if (0.0f < ow->f4)
                func_0036E8(ow->f4, 1.0f, 100, 2);
            if (-10.0f < ow->f8)
                func_003718(ow->f8, 1.0f, 100, 2);
            if (-10.0f < ow->fC)
                func_003888(ow->fC, 1.0f, 100, 2);
            func_003748(ow->f10, (0.05235988274216652f * STEP), 100, 0);
            func_003BA0(0);
        }
    }
}
