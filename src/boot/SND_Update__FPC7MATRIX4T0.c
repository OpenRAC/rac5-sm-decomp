/* RAC5 role
 * Symbol: SND_Update__FPC7MATRIX4T0
 * Name: SND_Update
 * Kind: recovered
 * Subsystem: Sound / Update
 * Confidence: high
 * Behavior: Sends the two master volumes to the sound driver, keeps the
 *   listener position and the inverse of the view matrix, updates the 64
 *   positional sounds and the ATRAC streams and sends the queued commands.
 *   Returns 1.
 * Evidence: The boot symbol table names this address. D_01FD1920 receives
 *   the translation of the first matrix and D_01FD18E0 the result of
 *   VEC_InverseMat4__FP7MATRIX4PC7MATRIX4. func_1E92B40 updates one entry of
 *   gSounds. D_01FD1980 is set to 1; its use is not established here.
 * Scope: SCUS_976.15, BOOT 0x01E913E0, one placement
 */

/* USA boot 0x01E913E0, 240 bytes. */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float m[12];
    VEC3 translation;
    float w;
} MATRIX4;

typedef struct {
    char _bytes[0x58];
} SND_Positional;

extern float g_music_volume;
extern float g_vo_volume;
extern float g_vo_vol_range;
extern VEC3 D_01FD1920;
extern MATRIX4 D_01FD18E0;
extern int D_01FD1980;
extern SND_Positional gSounds[];

extern void snd_SetMasterVolume(int id, int volume);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *dst, const MATRIX4 *src);
extern void func_1E92B40(SND_Positional *sound);
extern void SND_UpdateATRAC__Fv(void);
extern int snd_FlushSoundCommands(void);

int SND_Update__FPC7MATRIX4T0(const MATRIX4 *listener, const MATRIX4 *view) {
    int i;

    snd_SetMasterVolume(1, (int)(g_music_volume * 1024.0f));
    snd_SetMasterVolume(2, (int)(g_vo_vol_range * g_vo_volume));
    if (listener != 0) {
        D_01FD1920 = listener->translation;
    }
    if (view != 0) {
        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&D_01FD18E0, view);
    }
    D_01FD1980 = 1;
    for (i = 0; i < 64; i++)
        func_1E92B40(&gSounds[i]);
    SND_UpdateATRAC__Fv();
    snd_FlushSoundCommands();
    return 1;
}
