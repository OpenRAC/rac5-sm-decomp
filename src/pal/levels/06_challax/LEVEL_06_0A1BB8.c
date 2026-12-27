/* RAC5 role
 * Symbol: func_0A1BB8
 * Name: LoadMapWithAudioPaused
 * Kind: inferred
 * Subsystem: Map / Saved exploration
 * Confidence: medium
 * Behavior: Fade the screen, pause positional sound and streams and wait for disc
 *   activity to stop. Process the map request and resume sound once all streams pause.
 *   Signal a timeout after 27 failed pause checks.
 * Evidence: snd_StreamSafeCheckCDIdle_CB records disc readiness. func_0A1D40 reaches
 *   SavePackedGridBits and UnpackMapBits. The exact resource is uncertain.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0A2280
 */
extern int D_001E6068;
extern int D_001E606C;
extern unsigned int D_001E6070;
extern unsigned char D_001E6078;
extern int D_001E607C;
extern char D_00200018[];

extern long long func_0A1B00(void);
extern void func_0A07D0(int a, unsigned int b, int c, int d, int e, int f);
extern int func_0A0808(int a);
extern int func_0AF5C0(unsigned char value);
extern int func_0A05A8(int index);
extern void func_0AF5F0(unsigned int value);
extern void func_0A1B78(int value);
extern void func_0A1BA0(int value);
extern void func_0A1D40(int a, int b);
extern void SND_PausePositionalSounds__Fb(int a);
extern int SND_PauseAtrac__Fbi(int a, int b);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle_CB(int a, void (*cb)(int), int b);
extern int printf(const char *fmt, ...);

void func_0A1BB8(void)
{
    if (func_0A1B00() != 0) {
        func_0A07D0(6, 0xE0000000, 0x13, 0x13, 2, 1);
        func_0AF5C0(2);
        func_0AF5F0((unsigned char)func_0A05A8(6));
        if (func_0A0808(6) != 0) {
            switch (D_001E6070) {
            case 0:
                SND_PausePositionalSounds__Fb(1);
                if (SND_PauseAtrac__Fbi(1, 0) != 0) {
                    D_001E6070 = 1;
                    D_001E6078 = 0;
                    D_001E607C = 0x1B;
                }
                break;
            case 1:
                func_0AF5C0(2);
                snd_StreamSafeCheckCDIdle_CB(0, func_0A1BA0, 0);
                if (D_001E6078 != 0) {
                    D_001E6070 = 2;
                    snd_StreamSafeCheckCDIdle_CB(0, 0, 0);
                }
                break;
            case 2:
                if (SND_IsAllAtracPaused__Fv() != 0) {
                    func_0A1D40(D_001E606C, D_001E6068);
                    SND_PausePositionalSounds__Fb(0);
                    SND_PauseAtrac__Fbi(0, 0);
                    func_0A1B78(0);
                    D_001E6078 = 0;
                } else {
                    D_001E607C = D_001E607C - 1;
                    if (D_001E607C == 0) {
                        func_0A1B78(1);
                        printf(D_00200018);
                    }
                }
                break;
            }
        }
    }
}
