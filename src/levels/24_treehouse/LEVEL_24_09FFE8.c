/* RAC5 role
 * Symbol: func_09FFE8
 * Name: LoadMapImages
 * Kind: descriptive
 * Subsystem: Map / Loading
 * Confidence: medium
 * Behavior: Loads two map images for a level slot and a map type. It returns
 *   0 when the slot is out of range or the flag D_001C756A is clear. Otherwise
 *   it pauses all music streams, waits until they are paused and the drive is
 *   idle, reads the entries 1 and 0 of the table range from the archive
 *   D_002E9420 into two buffers of D_0027FBF0, creates a texture from each and
 *   stores the texture handles and their data pointers. It then runs
 *   func_09FF48 for the third image. When every step succeeds, the flag
 *   D_001C7568 is cleared and 1 is returned.
 * Evidence: The named imports pause the ATRAC streams and check the drive.
 *   func_0A04D0 gives the archive index of a slot, type and image, func_127798
 *   reads an archive entry into memory and func_09D530 is the memory texture
 *   loader. Accepted map code reads the same buffers as packed 4-bit images.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x09FFE8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x09FFE8 */
typedef struct {
    char images[3][0x20800];
    int textures[3];
    int infos[3];
} MapImages;

extern MapImages D_0027FBF0;
extern char D_002E9420[];
extern unsigned char D_001C7568;
extern unsigned char D_001C756A;

extern void SND_PauseAtrac__Fbi(int pause, int stream);
extern void SND_UpdateATRAC__Fv(void);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle(int block);
extern int func_0A0218(unsigned int value);
extern int func_0A0470(unsigned int slot, unsigned int type);
extern int func_0A04D0(int index, unsigned int slot, unsigned int type);
extern void *func_127798(void *file, int id, void *dst, unsigned int limit);
extern int func_09D530(char *data, int size, int a, int b, int c, int d);
extern int func_09CB18(int texture);
extern int func_09FF48(unsigned int slot, unsigned int type);

static __inline__ int LoadImage(char *file, int index, char *data, int id, int ok)
{
    int texture;
    int result;

    if (func_127798(file, id, data, 0x20800)) {
        texture = func_09D530(data, 0x2031C, 0, 0, 1, 0);
        D_0027FBF0.textures[index] = texture;
        if (texture)
            D_0027FBF0.infos[index] = func_09CB18(texture);
        result = ok != 0;
    } else {
        result = 0;
    }
    return result;
}

int func_09FFE8(unsigned int slot, unsigned int type)
{
    int ok;
    int last;

    if (!func_0A0218(slot) || !D_001C756A)
        return 0;
    func_0A0470(slot, type);
    ok = 1;
    SND_PauseAtrac__Fbi(1, -1);
    while (!SND_IsAllAtracPaused__Fv())
        SND_UpdateATRAC__Fv();
    snd_StreamSafeCheckCDIdle(1);
    ok = LoadImage(D_002E9420, 0, D_0027FBF0.images[0], func_0A04D0(1, slot, type), ok);
    ok = LoadImage(D_002E9420, 1, D_0027FBF0.images[1], func_0A04D0(0, slot, type), ok);
    last = func_09FF48(slot, type) != 0;
    ok &= last;
    if (ok)
        D_001C7568 = 0;
    return ok;
}
