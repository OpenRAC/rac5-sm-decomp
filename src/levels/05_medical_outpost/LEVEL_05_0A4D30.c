/* RAC5 role
 * Symbol: func_0A4D30
 * Name: LoadMapImages
 * Kind: descriptive
 * Subsystem: Map / Loading
 * Confidence: medium
 * Behavior: Loads two map images for a level slot and a map type. It returns
 *   0 when the slot is out of range or the flag D_001E5C6A is clear. Otherwise
 *   it pauses all music streams, waits until they are paused and the drive is
 *   idle, reads the entries 1 and 0 of the table range from the archive
 *   D_00309420 into two buffers of D_0029FBF0, creates a texture from each and
 *   stores the texture handles and their data pointers. It then runs
 *   func_0A4C90 for the third image. When every step succeeds, the flag
 *   D_001E5C68 is cleared and 1 is returned.
 * Evidence: The named imports pause the ATRAC streams and check the drive.
 *   func_0A5218 gives the archive index of a slot, type and image, func_12D610
 *   reads an archive entry into memory and func_0A2278 is the memory texture
 *   loader. Accepted map code reads the same buffers as packed 4-bit images.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0A4D30; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0A4D30 */
typedef struct {
    char images[3][0x20800];
    int textures[3];
    int infos[3];
} MapImages;

extern MapImages D_0029FBF0;
extern char D_00309420[];
extern unsigned char D_001E5C68;
extern unsigned char D_001E5C6A;

extern void SND_PauseAtrac__Fbi(int pause, int stream);
extern void SND_UpdateATRAC__Fv(void);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle(int block);
extern int func_0A4F60(unsigned int value);
extern int func_0A51B8(unsigned int slot, unsigned int type);
extern int func_0A5218(int index, unsigned int slot, unsigned int type);
extern void *func_12D610(void *file, int id, void *dst, unsigned int limit);
extern int func_0A2278(char *data, int size, int a, int b, int c, int d);
extern int func_0A1860(int texture);
extern int func_0A4C90(unsigned int slot, unsigned int type);

static __inline__ int LoadImage(char *file, int index, char *data, int id, int ok)
{
    int texture;
    int result;

    if (func_12D610(file, id, data, 0x20800)) {
        texture = func_0A2278(data, 0x2031C, 0, 0, 1, 0);
        D_0029FBF0.textures[index] = texture;
        if (texture)
            D_0029FBF0.infos[index] = func_0A1860(texture);
        result = ok != 0;
    } else {
        result = 0;
    }
    return result;
}

int func_0A4D30(unsigned int slot, unsigned int type)
{
    int ok;
    int last;

    if (!func_0A4F60(slot) || !D_001E5C6A)
        return 0;
    func_0A51B8(slot, type);
    ok = 1;
    SND_PauseAtrac__Fbi(1, -1);
    while (!SND_IsAllAtracPaused__Fv())
        SND_UpdateATRAC__Fv();
    snd_StreamSafeCheckCDIdle(1);
    ok = LoadImage(D_00309420, 0, D_0029FBF0.images[0], func_0A5218(1, slot, type), ok);
    ok = LoadImage(D_00309420, 1, D_0029FBF0.images[1], func_0A5218(0, slot, type), ok);
    last = func_0A4C90(slot, type) != 0;
    ok &= last;
    if (ok)
        D_001E5C68 = 0;
    return ok;
}
