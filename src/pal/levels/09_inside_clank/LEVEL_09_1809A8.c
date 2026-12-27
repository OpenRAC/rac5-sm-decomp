/* RAC5 role
 * Symbol: func_1809A8
 * Name: RotateOnVolumeEntry
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: high
 * Behavior: Clears the target flag on entering the volume and turns the object in 0.24
 *   radian steps. Signals the target once the accumulated angle exceeds pi.
 * Evidence: VEC_MultiplyMatrix4By3 applies each step in place. Both target ID branches
 *   call the same routine before state two.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x181E08
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float f[12];
} Rec;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} Info;

typedef struct {
    char pad00[0x40];
    Info *info;
    char pad44[0x20];
    int flags;
} Target;

typedef struct {
    Target *target;
    int f04;
} Holder;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    Holder *holder;
    char pad58[0x18];
    float f70;
} Obj;

extern char *func_019740(void);
struct TriggerVolume;
extern int func_0810E8(const struct TriggerVolume *volume, const float *point);
extern void func_11D500(Rec *a0, float a1);
extern void func_11EAB8(float *o, float *a, float *b);
extern void func_15F7C8(char *object);
extern void func_1A0700(char *object);

void func_1809A8(Obj *o)
{
    Holder *h = o->holder;
    Rec buf;
    Target *t;

    if (o->state == 0) {
        if (func_0810E8((const struct TriggerVolume *)h->f04, (const float *)(func_019740())) != 0) {
            h->target->flags = h->target->flags & ~0x20;
            o->state = 1;
            o->f70 = 0.0f;
        }
    } else if (o->state == 1) {
        o->f70 = o->f70 + (0.20000002f * STEP);
        if (o->f70 <= 3.1415927f) {
            func_11D500(&buf, (0.20000002f * STEP));
            func_11EAB8((float *)o, (float *)o, buf.f);
        } else {
            t = h->target;
            if (t->info->id == 0x36582BC7u) {
                func_15F7C8((char *)t);
            } else {
                func_1A0700((char *)t);
            }
            o->state = 2;
        }
    }
}
