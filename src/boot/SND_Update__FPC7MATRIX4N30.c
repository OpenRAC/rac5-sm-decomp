/* RAC5 role
 * Symbol: SND_Update__FPC7MATRIX4N30
 * Name: SND_Update
 * Kind: recovered
 * Subsystem: Sound / Update
 * Confidence: high
 * Behavior: Sends the two master volumes to the sound driver, keeps the
 *   position of up to two listener matrices and the inverse of up to two view
 *   matrices, updates the positional sounds and sends the queued commands.
 *   Returns 1.
 * Evidence: The boot symbol table names this address.
 *   VEC_InverseMat4__FP7MATRIX4PC7MATRIX4 writes the two inverse matrices and
 *   SND_UpdateStandard__Fv does the update. The second listener is guarded by
 *   the first listener pointer and the second view by the first view pointer.
 * Scope: SCUS_976.15, BOOT 0x01E91260, one placement
 */

/* USA boot 0x01E91260, 272 bytes. */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float m[12];
} MATRIX4N30;

extern float g_MasterVolume;   /* 0x01EF69A4 */
extern float g_SoundVolume;    /* 0x01EF69AC */
extern float g_SoundScale;     /* 0x01EF69A8 */
extern VEC3 g_CameraPos0;      /* 0x01FD1920 */
extern VEC3 g_CameraPos1;      /* 0x01FD1970 */
extern MATRIX4N30 g_CameraInv0; /* 0x01FD18E0 */
extern MATRIX4N30 g_CameraInv1; /* 0x01FD1930 */

extern void snd_SetMasterVolume(int bus, int volume);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4N30 *out,
                                                const MATRIX4N30 *in);
extern int SND_UpdateStandard__Fv(void);
extern int snd_FlushSoundCommands(void);

int SND_Update__FPC7MATRIX4N30(const MATRIX4N30 *camera,
                               const MATRIX4N30 *cameraInverse,
                               const MATRIX4N30 *secondCamera,
                               const MATRIX4N30 *secondCameraInverse) {
    snd_SetMasterVolume(1, (int)(g_MasterVolume * 1024.0f));
    snd_SetMasterVolume(2, (int)(g_SoundVolume * g_SoundScale));
    if (camera)
        g_CameraPos0 = *(const VEC3 *)((const char *)camera + 0x30);
    if (cameraInverse)
        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&g_CameraInv0, cameraInverse);
    if (camera)
        g_CameraPos1 = *(const VEC3 *)((const char *)secondCamera + 0x30);
    if (cameraInverse)
        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&g_CameraInv1, secondCameraInverse);
    SND_UpdateStandard__Fv();
    snd_FlushSoundCommands();
    return 1;
}
