/* USA boot SND_FadeAllATRAC__Fff at 0x01E927A8.
 * Based on Linkinito's retained reconstruction. The arguments are duration
 * then target volume, as shown by the receiving instance fade fields.
 * GNU trial -O2 -G0 with the pinned assembler and SN linker reproduces the
 * 116-byte body. A separate four-byte alignment word follows the body.
 */
typedef struct { unsigned char bytes[0x7C]; } ATRACInstance;
extern ATRACInstance g_AtracInstances[];
extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInstance *instance);
extern void SND_FadeATRACInstance__FP13ATRACInstanceff(ATRACInstance *instance,
                                                     float duration, float target);
void SND_FadeAllATRAC__Fff(float duration, float target)
{
    unsigned int i;
    for (i = 0; i < 2; i++) {
        if (SND_IsATRACPlaying__FP13ATRACInstance(&g_AtracInstances[i]))
            SND_FadeATRACInstance__FP13ATRACInstanceff(&g_AtracInstances[i], duration, target);
    }
}
