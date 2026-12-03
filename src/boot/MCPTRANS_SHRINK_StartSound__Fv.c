/* Begin the transition's sound when its asset and positional record exist. */
typedef struct SND_Positional SND_Positional;
typedef struct GDE_Sound GDE_Sound;
typedef struct { float x, y, z; } VEC3;
extern SND_Positional *mcptrans_shrink_sound;
extern int g_mcpFrameCount;
extern int GLOBALWAD_FindSound__FUi(unsigned int);
extern SND_Positional *SND_CreatePositionalSound__FPP14SND_Positional(SND_Positional **);
extern void SND_ConstructPositionalSound__FP14SND_PositionalP9GDE_SoundPP14SND_PositionalPC4VEC3bT4ffffffUc(SND_Positional *, GDE_Sound *, SND_Positional **, const VEC3 *, int, int, float, float, float, float, float, float, unsigned char);
extern int SND_PlayPositionalSound__FP14SND_PositionalUi(SND_Positional *, unsigned int);

void MCPTRANS_SHRINK_StartSound__Fv(void) {
    GDE_Sound *s = (GDE_Sound *)GLOBALWAD_FindSound__FUi(0x30594EC7);
    if (s != 0) {
        SND_CreatePositionalSound__FPP14SND_Positional(&mcptrans_shrink_sound);
        if (mcptrans_shrink_sound != 0) {
            SND_ConstructPositionalSound__FP14SND_PositionalP9GDE_SoundPP14SND_PositionalPC4VEC3bT4ffffffUc(mcptrans_shrink_sound, s, &mcptrans_shrink_sound, 0, 1, 0, 2.0f, 0.75f, 0.01f, 22.0f, 1.0f, 1.0f, 0);
            SND_PlayPositionalSound__FP14SND_PositionalUi(mcptrans_shrink_sound, g_mcpFrameCount);
        }
    }
}
