/* Prepare a positional record from a sound asset, then forward the playback result. */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char _pad00[0x0C];
    int field_0C;
    char _pad10[0x04];
    float field_14;
    char _pad18[0x08];
    float field_20;
} GDE_Sound;

typedef struct SND_Positional {
    char _pad00[0x04];
    GDE_Sound *sound;
    char _pad08[0x0C];
    float field_14;
    float field_18;
    char _pad1C[0x04];
    unsigned char has_position;
    char _pad21[0x03];
    VEC3 position;
    char _pad30[0x28];
} SND_Positional;

extern void *SND_CreatePositionalSound__FPP14SND_Positional(void *link);
extern int SND_PlayPositionalSound__FP14SND_PositionalUi(SND_Positional *p, unsigned int flags);

int SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    void *sound_data, const void *position_data, float unused, void *link, unsigned int flags) {
    GDE_Sound *sound = sound_data;
    const VEC3 *position = position_data;
    SND_Positional *p;

    if (sound == 0) {
        return 0;
    }
    if (sound->field_0C == 0) {
        return 0;
    }
    p = SND_CreatePositionalSound__FPP14SND_Positional(link);
    if (p == 0) {
        return 0;
    }
    p->sound = sound;
    p->field_14 = sound->field_14;
    p->field_18 = sound->field_20;
    if (position != 0) {
        p->has_position = 1;
        p->position.x = position->x;
        p->position.y = position->y;
        p->position.z = position->z;
    } else {
        p->has_position = 0;
    }
    return SND_PlayPositionalSound__FP14SND_PositionalUi(p, flags);
}
