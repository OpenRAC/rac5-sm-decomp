/* USA LEVEL_01:0x074188. Add a damage entry to the sixteen-entry pool. */
typedef struct DamageObject DamageObject;
typedef struct SoundHandle SoundHandle;
typedef void (*DamageCallback)(void);

typedef struct {
    char pad00[0xDC];
    DamageCallback callback;
} DamageOps;

struct DamageObject {
    char pad00[0x48];
    DamageOps *ops;
};

typedef struct {
    DamageObject *object;
    DamageCallback old_callback;
    unsigned int duration;
    unsigned int ticks;
    float damage;
    int hit_class;
    int cause;
    int extra;
    SoundHandle *voice;
} DamageEntry;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} DamageSound;

extern int D_001F60B4;
extern DamageSound *D_001F60B8;
extern DamageEntry D_00239E20[16];
extern unsigned int func_1EB278(float value);
extern void func_074AA8(void);
extern void func_080B38(char *record);
extern void func_0809D0(DamageObject *object, int sound, SoundHandle **handle,
                        int loop, int mode, int spatial, unsigned char priority,
                        int flags, float a, float b, float c, float d);

void func_074188(DamageObject *object, int cause, int extra, int hit_class,
                 float damage, float duration)
{
    DamageEntry *entry;
    DamageSound *sound;

    if (D_001F60B4 == 16)
        return;
    entry = &D_00239E20[D_001F60B4];
    if (duration == 0.0f)
        entry->duration = 45;
    else
        entry->duration = func_1EB278(duration);

    entry = &D_00239E20[D_001F60B4];
    entry->object = object;
    entry->damage = damage;
    entry->hit_class = hit_class;
    entry->ticks = 0;
    entry->old_callback = object->ops->callback;
    entry->cause = cause;
    entry->extra = extra;
    if (entry->voice) {
        func_080B38((char *)entry->voice);
        D_00239E20[D_001F60B4].voice = 0;
    }
    sound = D_001F60B8;
    if (sound)
        func_0809D0(object, (int)sound, &D_00239E20[D_001F60B4].voice, 0, 0, 0, 0, 1,
                    sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);

    object->ops->callback = func_074AA8;
    D_001F60B4++;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 380 of 436 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Compare the original branch-local address calculations for default and converted duration while keeping the pre-conversion slot stable.
 */
