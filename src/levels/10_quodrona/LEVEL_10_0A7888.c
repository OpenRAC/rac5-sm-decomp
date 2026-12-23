/* RAC5 role
 * Symbol: func_0A7888
 * Name: LoadMapImages
 * Kind: descriptive
 * Subsystem: Map / Loading
 * Confidence: medium
 * Behavior: Loads two map images for a level slot and a map type. It returns
 *   0 when the slot is out of range or the flag D_001FF8EA is clear. Otherwise
 *   it pauses all music streams, waits until they are paused and the drive is
 *   idle, reads the entries 1 and 0 of the table range from the archive
 *   D_00326960 into two buffers of D_002BD130, creates a texture from each and
 *   stores the texture handles and their data pointers. It then runs
 *   func_0A77E8 for the third image. When every step succeeds, the flag
 *   D_001FF8E8 is cleared and 1 is returned.
 * Evidence: The named imports pause the ATRAC streams and check the drive.
 *   func_0A7D70 gives the archive index of a slot, type and image, func_12FAF8
 *   reads an archive entry into memory and func_0A4DD0 is the memory texture
 *   loader. Accepted map code reads the same buffers as packed 4-bit images.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0A7888; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0A7888 */
typedef struct {
    char images[3][0x20800];
    int textures[3];
    int infos[3];
} MapImages;

extern MapImages D_002BD130;
extern char D_00326960[];
extern unsigned char D_001FF8E8;
extern unsigned char D_001FF8EA;

extern void SND_PauseAtrac__Fbi(int pause, int stream);
extern void SND_UpdateATRAC__Fv(void);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle(int block);
extern int func_0A7AB8(unsigned int value);
extern int func_0A7D10(unsigned int slot, unsigned int type);
extern int func_0A7D70(int index, unsigned int slot, unsigned int type);
extern void *func_12FAF8(void *file, int id, void *dst, unsigned int limit);
extern int func_0A4DD0(char *data, int size, int a, int b, int c, int d);
extern int func_0A43B8(int texture);
extern int func_0A77E8(unsigned int slot, unsigned int type);

static __inline__ int LoadImage(char *file, int index, char *data, int id, int ok)
{
    int texture;
    int result;

    if (func_12FAF8(file, id, data, 0x20800)) {
        texture = func_0A4DD0(data, 0x2031C, 0, 0, 1, 0);
        D_002BD130.textures[index] = texture;
        if (texture)
            D_002BD130.infos[index] = func_0A43B8(texture);
        result = ok != 0;
    } else {
        result = 0;
    }
    return result;
}

int func_0A7888(unsigned int slot, unsigned int type)
{
    int ok;
    int last;

    if (!func_0A7AB8(slot) || !D_001FF8EA)
        return 0;
    func_0A7D10(slot, type);
    ok = 1;
    SND_PauseAtrac__Fbi(1, -1);
    while (!SND_IsAllAtracPaused__Fv())
        SND_UpdateATRAC__Fv();
    snd_StreamSafeCheckCDIdle(1);
    ok = LoadImage(D_00326960, 0, D_002BD130.images[0], func_0A7D70(1, slot, type), ok);
    ok = LoadImage(D_00326960, 1, D_002BD130.images[1], func_0A7D70(0, slot, type), ok);
    last = func_0A77E8(slot, type) != 0;
    ok &= last;
    if (ok)
        D_001FF8E8 = 0;
    return ok;
}
