/* RAC5 role
 * Symbol: func_187F98
 * Name: Lvl05MiniBossLevelSetup
 * Kind: descriptive
 * Subsystem: Bosses / Level set-up
 * Confidence: high
 * Behavior: Level set-up of the level 5 mini boss. It writes one texture
 *   index into bits 16 to 26 of a shared word, creates two effect handles from
 *   texture indexes and fixed mode bits, reserves 0x80000 bytes of draw
 *   memory, copies the identity matrix D_00206CC0 into D_0038E370 and looks up
 *   two sounds by signature. Returns nothing.
 * Evidence: The class table lists this body as the level_setup slot of
 *   Lvl05MiniBoss. func_1259E0 finds a sound by its signature, func_095AE0 is
 *   the draw memory reservation, func_1014B0 and func_0F5BF8 build an effect
 *   handle from a packed mode.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x187F98; one complete USA placement
 */

/* LEVEL_05.REL:0x187F98 */
typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_00283C80[];
extern unsigned int D_001F77F4;
extern int D_001F77B0;
extern int D_001F77F0;
extern GDE_Sound *D_001F775C;
extern GDE_Sound *D_001F7760;
extern float D_00206CC0[16];
extern float D_0038E370[16];

extern int func_1014B0(unsigned int value);
extern int func_0F5BF8(unsigned int value);
extern void func_095AE0(int a, int b, int c);
extern GDE_Sound *func_1259E0(unsigned int signature);

static __inline__ void Copy16(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

void func_187F98(void)
{
    D_001F77F4 = (D_001F77F4 & 0xF800FFFF) | (D_00283C80[7] << 16);
    D_001F77B0 = func_1014B0((D_00283C80[95] << 16) | 0x580070D9);
    D_001F77F0 = func_0F5BF8((D_00283C80[50] << 16) | 0xA0003201);
    func_095AE0(0, 0x80000, 0);
    Copy16(D_0038E370, D_00206CC0);
    D_001F775C = func_1259E0(0xD147682B);
    D_001F7760 = func_1259E0(0x184F0ED6);
}
