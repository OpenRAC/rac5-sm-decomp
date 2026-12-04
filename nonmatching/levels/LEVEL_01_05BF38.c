/* Player transition and optional positional sound. The control flow follows
 * the accepted first body of LEVEL_16_0548D8.c.
 *
 * Pinned GCC and SN link: 88 bytes. Pokitaru is exact in isolation. Other
 * levels first differ at +0x24, where the sound pointer cell is addressed.
 * Retry after the sound pointer and frame counter bindings are reviewed.
 */

typedef struct GDE_Sound GDE_Sound;
typedef struct VEC3 VEC3;
typedef struct SND_Positional SND_Positional;

extern int SND_PlayPositionalSound(GDE_Sound *sound, const VEC3 *position, float volume,
                                   SND_Positional **link, unsigned int frame)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

extern GDE_Sound *D_001F48A4;
extern unsigned int D_001F3FB8;

void func_05BF38(char *obj)
{
    *(float *)(obj + 0x588) = 90.00179290771484f;
    *(unsigned char *)(obj + 0x594) = *(int *)(obj + 0x584) = 1;
    if (D_001F48A4 != 0) {
        SND_PlayPositionalSound(D_001F48A4, (const VEC3 *)(obj + 0x30), 0.0f, 0, D_001F3FB8);
    }
}
