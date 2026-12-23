/* RAC5 role
 * Symbol: func_15D6A8
 * Name: MP04UFO::level_setup
 * Kind: recovered
 * Subsystem: Multiplayer 4 / UFO
 * Confidence: high
 * Behavior: Prepares the UFO at the start of the level. It looks up the
 *   particle groups of its beam and of its glow, fills a settings record with
 *   a texture, a count and flags, and resolves four sounds.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of MP04UFO. func_0EC308 returns the number of a group
 *   for a texture and render bits, func_0EBBD0 builds the vertex strip of a
 *   beam, func_0EC2D0 moves its texture, func_0E8B20 returns a second group
 *   and func_107538 finds a sound by its key.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15D6A8; one complete USA placement
 */

/* LEVEL_19.REL:0x15D6A8 */
typedef struct {
    char pad_00[0x68];
    unsigned int flags;
    int w6C;
    short h70;
    short h72;
    unsigned short h74;
    char pad_76[0x2E];
    unsigned char b_A4;
    unsigned char b_A5;
} Settings;

extern unsigned int D_0024E3C0[];
extern unsigned int D_001BF02C;
extern int D_001BF040;
extern int D_001BF044;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF048;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF04C;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF050;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF054;
extern Settings D_002E57F0;

extern int func_0EC308(int a, int b, int c, int d, int e, int f, int (*cb1)(void *vertices, int capacity, void *list, void *context), void (*cb2)(void *group));
extern int func_0E8B20(unsigned int v);
extern struct GDE_Sound *func_107538(unsigned int signature);
extern void *memset(void *p, int v, unsigned int n);
extern int func_0EBBD0(void *vertices, int capacity, void *list, void *context);
extern void func_0EC2D0(void *group);

void func_15D6A8(void)
{
    D_001BF040 = func_0EC308(0xB, D_0024E3C0[0x34 / 4], 0, 0, 1, 1, func_0EBBD0, func_0EC2D0);
    D_001BF02C = (D_001BF02C & 0xF800FFFFU) | (D_0024E3C0[(D_001BF02C >> 16) & 0x7FF] << 16);
    D_001BF044 = func_0E8B20(D_001BF02C);
    memset(&D_002E57F0, 0, 0xF8);
    D_002E57F0.h74 = *(unsigned short *)((char *)D_0024E3C0 + 0x68);
    D_002E57F0.b_A5 = 0x12;
    D_002E57F0.flags |= 6;
    D_002E57F0.h70 = D_002E57F0.b_A4 = D_002E57F0.w6C = 1;
    {
        struct GDE_Sound *resolved_sound = func_107538(0x18D9A7CEU);
        D_001BF04C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0x11CD981DU);
        D_001BF048 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0x58B227F9U);
        D_001BF054 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0xA64A563AU);
        D_001BF050 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
