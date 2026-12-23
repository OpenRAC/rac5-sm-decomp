/* RAC5 role
 * Symbol: func_0AD080
 * Name: LoadMapImages
 * Kind: descriptive
 * Subsystem: Map / Loading
 * Confidence: medium
 * Behavior: Loads two map images for a level slot and a map type. It returns
 *   0 when the slot is out of range or the flag D_0020B8AA is clear. Otherwise
 *   it pauses all music streams, waits until they are paused and the drive is
 *   idle, reads the entries 1 and 0 of the table range from the archive
 *   D_00334A60 into two buffers of D_002CB230, creates a texture from each and
 *   stores the texture handles and their data pointers. It then runs
 *   func_0ACFE0 for the third image. When every step succeeds, the flag
 *   D_0020B8A8 is cleared and 1 is returned.
 * Evidence: The named imports pause the ATRAC streams and check the drive.
 *   func_0AD568 gives the archive index of a slot, type and image, func_138048
 *   reads an archive entry into memory and func_0AA5C8 is the memory texture
 *   loader. Accepted map code reads the same buffers as packed 4-bit images.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0AD080; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0AD080 */
typedef struct {
    char images[3][0x20800];
    int textures[3];
    int infos[3];
} MapImages;

extern MapImages D_002CB230;
extern char D_00334A60[];
extern unsigned char D_0020B8A8;
extern unsigned char D_0020B8AA;

extern void SND_PauseAtrac__Fbi(int pause, int stream);
extern void SND_UpdateATRAC__Fv(void);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle(int block);
extern int func_0AD2B0(unsigned int value);
extern int func_0AD508(unsigned int slot, unsigned int type);
extern int func_0AD568(int index, unsigned int slot, unsigned int type);
extern void *func_138048(void *file, int id, void *dst, unsigned int limit);
extern int func_0AA5C8(char *data, int size, int a, int b, int c, int d);
extern int func_0A9BB0(int texture);
extern int func_0ACFE0(unsigned int slot, unsigned int type);

static __inline__ int LoadImage(char *file, int index, char *data, int id, int ok)
{
    int texture;
    int result;

    if (func_138048(file, id, data, 0x20800)) {
        texture = func_0AA5C8(data, 0x2031C, 0, 0, 1, 0);
        D_002CB230.textures[index] = texture;
        if (texture)
            D_002CB230.infos[index] = func_0A9BB0(texture);
        result = ok != 0;
    } else {
        result = 0;
    }
    return result;
}

int func_0AD080(unsigned int slot, unsigned int type)
{
    int ok;
    int last;

    if (!func_0AD2B0(slot) || !D_0020B8AA)
        return 0;
    func_0AD508(slot, type);
    ok = 1;
    SND_PauseAtrac__Fbi(1, -1);
    while (!SND_IsAllAtracPaused__Fv())
        SND_UpdateATRAC__Fv();
    snd_StreamSafeCheckCDIdle(1);
    ok = LoadImage(D_00334A60, 0, D_002CB230.images[0], func_0AD568(1, slot, type), ok);
    ok = LoadImage(D_00334A60, 1, D_002CB230.images[1], func_0AD568(0, slot, type), ok);
    last = func_0ACFE0(slot, type) != 0;
    ok &= last;
    if (ok)
        D_0020B8A8 = 0;
    return ok;
}
