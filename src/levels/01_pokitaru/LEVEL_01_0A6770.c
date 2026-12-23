/* RAC5 role
 * Symbol: func_0A6770
 * Name: LoadMapImages
 * Kind: descriptive
 * Subsystem: Map / Loading
 * Confidence: medium
 * Behavior: Loads two map images for a level slot and a map type. It returns
 *   0 when the slot is out of range or the flag D_001F68EA is clear. Otherwise
 *   it pauses all music streams, waits until they are paused and the drive is
 *   idle, reads the entries 1 and 0 of the table range from the archive
 *   D_0031D560 into two buffers of D_002B3D30, creates a texture from each and
 *   stores the texture handles and their data pointers. It then runs
 *   func_0A66D0 for the third image. When every step succeeds, the flag
 *   D_001F68E8 is cleared and 1 is returned.
 * Evidence: The named imports pause the ATRAC streams and check the drive.
 *   func_0A6C58 gives the archive index of a slot, type and image, func_131C98
 *   reads an archive entry into memory and func_0A3CB8 is the memory texture
 *   loader. Accepted map code reads the same buffers as packed 4-bit images.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A6770; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0A6770 */
typedef struct {
    char images[3][0x20800];
    int textures[3];
    int infos[3];
} MapImages;

extern MapImages D_002B3D30;
extern char D_0031D560[];
extern unsigned char D_001F68E8;
extern unsigned char D_001F68EA;

extern void SND_PauseAtrac__Fbi(int pause, int stream);
extern void SND_UpdateATRAC__Fv(void);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle(int block);
extern int func_0A69A0(unsigned int value);
extern int func_0A6BF8(unsigned int slot, unsigned int type);
extern int func_0A6C58(int index, unsigned int slot, unsigned int type);
extern void *func_131C98(void *file, int id, void *dst, unsigned int limit);
extern int func_0A3CB8(char *data, int size, int a, int b, int c, int d);
extern int func_0A32A0(int texture);
extern int func_0A66D0(unsigned int slot, unsigned int type);

static __inline__ int LoadImage(char *file, int index, char *data, int id, int ok)
{
    int texture;
    int result;

    if (func_131C98(file, id, data, 0x20800)) {
        texture = func_0A3CB8(data, 0x2031C, 0, 0, 1, 0);
        D_002B3D30.textures[index] = texture;
        if (texture)
            D_002B3D30.infos[index] = func_0A32A0(texture);
        result = ok != 0;
    } else {
        result = 0;
    }
    return result;
}

int func_0A6770(unsigned int slot, unsigned int type)
{
    int ok;
    int last;

    if (!func_0A69A0(slot) || !D_001F68EA)
        return 0;
    func_0A6BF8(slot, type);
    ok = 1;
    SND_PauseAtrac__Fbi(1, -1);
    while (!SND_IsAllAtracPaused__Fv())
        SND_UpdateATRAC__Fv();
    snd_StreamSafeCheckCDIdle(1);
    ok = LoadImage(D_0031D560, 0, D_002B3D30.images[0], func_0A6C58(1, slot, type), ok);
    ok = LoadImage(D_0031D560, 1, D_002B3D30.images[1], func_0A6C58(0, slot, type), ok);
    last = func_0A66D0(slot, type) != 0;
    ok &= last;
    if (ok)
        D_001F68E8 = 0;
    return ok;
}
