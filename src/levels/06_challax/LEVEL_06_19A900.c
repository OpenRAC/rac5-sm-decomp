/* RAC5 role
 * Symbol: func_19A900
 * Name: ActivateSentryTurretTrigger
 * Kind: descriptive
 * Subsystem: Objects / SentryTurret01Trigger
 * Confidence: high
 * Behavior: Activation of a sentry turret trigger. It relocates the link to
 *   its head record, which must be of kind 1 when present, or requires a mode
 *   other than 0 when absent; it turns up to three object links into pointers
 *   or clears them, relocates the link to its box and stores the lengths of
 *   the three box axes. It then remembers the starting mode, enters it with
 *   func_19AF20 and starts one sound, and a second one in mode 0. It returns
 *   1, or 0 when a needed link is missing.
 * Evidence: The class table names this callback
 *   SentryTurret01Trigger::activate. func_07A5B0 receives the object, a sound
 *   record, the voice handle at 0x34 or 0x38 of the state and four floats of
 *   the record. What the head record describes is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x19A900; one complete USA placement
 */

/* LEVEL_06.REL:0x19A900 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x16];
    unsigned char kind;
} Head;

typedef struct {
    int f00;
    Vec4 axes[3];
} Box;

typedef struct Obj Obj;
typedef struct Voice Voice;

typedef struct {
    Head *head;
    Box *box;
    char pad08[0xC];
    Obj *turrets[3];
    float extent[3];
    char pad2C[8];
    Voice *idleVoice;
    Voice *alertVoice;
    unsigned char startMode;
} State;

struct Obj {
    char pad00[0x40];
    void *class;
    unsigned char pad44;
    unsigned char mode;
    unsigned char fired;
    char pad47[0xD];
    State *state;
};

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

extern char *D_001F5994;
extern Sound *D_001F7BD4;
extern Sound *D_001F7BD8;

extern float sqrtf(float x);
extern void func_19AF20(Obj *obj, int mode);
extern void func_07A5B0(Obj *obj, int sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);

static inline int Relocate(void **link)
{
    if (*link == 0)
        return 0;
    *link = D_001F5994 + (int)*link;
    return 1;
}

static inline int Resolve(Obj **link)
{
    Obj *obj;

    if (*link == 0)
        return 0;
    obj = (Obj *)(D_001F5994 + (int)*link);
    if (obj->class == 0) {
        *link = 0;
        return 0;
    }
    *link = obj;
    return 1;
}

static inline float Length(const Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void PlaySound(Obj *obj, Sound *sound, Voice **voice)
{
    if (sound)
        func_07A5B0(obj, (int)sound, voice, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

int func_19A900(Obj *obj)
{
    State *state = obj->state;
    Box *box;
    unsigned int i;

    if (Relocate((void **)&state->head)) {
        if (state->head->kind != 1)
            return 0;
    } else if (obj->mode == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++)
        Resolve(&state->turrets[i]);
    if (!Relocate((void **)&state->box))
        return 0;
    box = state->box;
    state->extent[0] = Length(&box->axes[0]);
    state->extent[1] = Length(&box->axes[1]);
    state->extent[2] = Length(&box->axes[2]);
    state->startMode = obj->mode;
    func_19AF20(obj, obj->mode);
    obj->fired = 0;
    PlaySound(obj, D_001F7BD4, &state->idleVoice);
    if (obj->mode == 0)
        PlaySound(obj, D_001F7BD8, &state->alertVoice);
    return 1;
}
