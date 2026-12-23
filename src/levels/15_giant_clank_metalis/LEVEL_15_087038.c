/* RAC5 role
 * Symbol: func_087038
 * Name: LoadMapImages
 * Kind: descriptive
 * Subsystem: Map / Loading
 * Confidence: medium
 * Behavior: Loads two map images for a level slot and a map type. It returns
 *   0 when the slot is out of range or the flag D_0014B56A is clear. Otherwise
 *   it pauses all music streams, waits until they are paused and the drive is
 *   idle, reads the entries 1 and 0 of the table range from the archive
 *   D_002355A0 into two buffers of D_001CBD70, creates a texture from each and
 *   stores the texture handles and their data pointers. It then runs
 *   func_086F98 for the third image. When every step succeeds, the flag
 *   D_0014B568 is cleared and 1 is returned.
 * Evidence: The named imports pause the ATRAC streams and check the drive.
 *   func_087520 gives the archive index of a slot, type and image, func_0F0B60
 *   reads an archive entry into memory and func_0845B0 is the memory texture
 *   loader. Accepted map code reads the same buffers as packed 4-bit images.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x087038, LEVEL_21.REL + 0x087038; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x087038 */
typedef struct {
    char images[3][0x20800];
    int textures[3];
    int infos[3];
} MapImages;

extern MapImages D_001CBD70;
extern char D_002355A0[];
extern unsigned char D_0014B568;
extern unsigned char D_0014B56A;

extern void SND_PauseAtrac__Fbi(int pause, int stream);
extern void SND_UpdateATRAC__Fv(void);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle(int block);
extern int func_087268(unsigned int value);
extern int func_0874C0(unsigned int slot, unsigned int type);
extern int func_087520(int index, unsigned int slot, unsigned int type);
extern void *func_0F0B60(void *file, int id, void *dst, unsigned int limit);
extern int func_0845B0(char *data, int size, int a, int b, int c, int d);
extern int func_083B98(int texture);
extern int func_086F98(unsigned int slot, unsigned int type);

static __inline__ int LoadImage(char *file, int index, char *data, int id, int ok)
{
    int texture;
    int result;

    if (func_0F0B60(file, id, data, 0x20800)) {
        texture = func_0845B0(data, 0x2031C, 0, 0, 1, 0);
        D_001CBD70.textures[index] = texture;
        if (texture)
            D_001CBD70.infos[index] = func_083B98(texture);
        result = ok != 0;
    } else {
        result = 0;
    }
    return result;
}

int func_087038(unsigned int slot, unsigned int type)
{
    int ok;
    int last;

    if (!func_087268(slot) || !D_0014B56A)
        return 0;
    func_0874C0(slot, type);
    ok = 1;
    SND_PauseAtrac__Fbi(1, -1);
    while (!SND_IsAllAtracPaused__Fv())
        SND_UpdateATRAC__Fv();
    snd_StreamSafeCheckCDIdle(1);
    ok = LoadImage(D_002355A0, 0, D_001CBD70.images[0], func_087520(1, slot, type), ok);
    ok = LoadImage(D_002355A0, 1, D_001CBD70.images[1], func_087520(0, slot, type), ok);
    last = func_086F98(slot, type) != 0;
    ok &= last;
    if (ok)
        D_0014B568 = 0;
    return ok;
}
