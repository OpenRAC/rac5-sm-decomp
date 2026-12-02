/* 428 of 424 bytes at two USA placements, first differences +0x8 and +0x4.
 * Test the existing no-zero-division option and verify the named import sites.
 */
typedef struct {
    unsigned int count;
    unsigned int first_index;
    const char **names;
} VoiceSet;

typedef struct {
    int cooldown;
    int interval;
    unsigned int voice_index[16];
    unsigned int played;
} VoiceState;

typedef struct {
    char pad_00[0x45];
    unsigned char count;
    char pad_46[0x0E];
    void **items;
} SC;

typedef struct {
    SC *conditions;
} Config;

typedef struct {
    char pad_00[0x45];
    unsigned char active;
    char pad_46[0x0E];
    Config *config;
    VoiceState *voice;
} Object;

extern char D_0024FFC0[];
extern int D_002336F0;
extern int D_00220FE0;
extern int D_00220FDC;
extern VoiceSet D_00221048[];
extern int D_00221174;
extern float g_vo_vol_range;

extern void *func_1D68A8(SC *conditions, void *key);
extern int rand(void);
typedef struct ATRACInstance ATRACInstance;
extern ATRACInstance *SND_PlayATRAC(const char *name, unsigned int id, float volume, int loop)
    __asm__("SND_PlayATRAC__FPCcPifb");

void func_189858(Object *object)
{
    VoiceState *voice = object->voice;
    int interval;
    int cooldown;
    VoiceSet *set;
    unsigned int voice_slot;

    if (func_1D68A8(object->config->conditions, D_0024FFC0 + 0x30) != 0) {
        if (object->active == 0) {
            int mode = D_002336F0;

            if (mode == 3)
                voice->interval = D_00220FE0;
            else if (mode == 6)
                voice->interval = D_00220FDC;
            object->active = 1;
        }
    } else if (object->active == 1) {
        voice->interval = 0;
        object->active = 0;
    }

    interval = voice->interval;
    cooldown = voice->cooldown;
    if (interval != 0 && cooldown == 0) {
        set = &D_00221048[D_002336F0];
        if (set->count != 0) {
            if (voice->played != 0) {
                int sample = rand();
                if (sample % interval != 0)
                    return;
            }

            voice_slot = voice->played % set->count;
            if (voice_slot == 0 && voice->played != 0) {
                voice_slot = 1;
                voice->played++;
            }

            SND_PlayATRAC(set->names[voice->voice_index[voice_slot]], 0,
                          1024.0f / g_vo_vol_range, 1);
            voice->played++;
            voice->cooldown = D_00221174;
        }
    } else if (cooldown != 0) {
        voice->cooldown = cooldown - 1;
    }
}
