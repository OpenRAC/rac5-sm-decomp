/* USA boot 01E73DB8. The caller consumes the registered system index.
 * ProDG 2.95.3 with pinned GNU as links 112 bytes with two differing words.
 * The stride and mode arguments reach their registers in the opposite order
 * starting at +0x40. Reopen with a calibrated C++ scheduling control.
 */
typedef struct {
    unsigned int flags;
    void *fn;
    short s08;
    char b0A;
    char b0B;
    int w0C;
} PAR_System;

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

extern int func_1E72D48(void *, int, const struct PAR_Group *,
                      const struct PAR_UpdateAndTesselateContext *);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *, unsigned int, void *, int, int, int, int);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *);

int SkyboardTransExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int count, int layer, int color_key, int alpha_key, int bloom, int blend)
{
    PAR_System system;
    unsigned int bloom_flags = ((unsigned int)bloom << 10) | 0x1000u;
    unsigned int flags = ((unsigned int)layer << 27) | ((unsigned int)count << 16) |
                         ((unsigned int)color_key << 14) | ((unsigned int)alpha_key << 13) |
                         bloom_flags | ((unsigned int)blend << 6) | 5u;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, flags, (void *)func_1E72D48, 0x40, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
