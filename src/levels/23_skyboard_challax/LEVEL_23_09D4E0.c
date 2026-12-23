/* RAC5 role
 * Symbol: func_09D4E0
 * Name: LoadMapImages
 * Kind: descriptive
 * Subsystem: Map / Loading
 * Confidence: medium
 * Behavior: Loads two map images for a level slot and a map type. It returns
 *   0 when the slot is out of range or the flag D_001C9CEA is clear. Otherwise
 *   it pauses all music streams, waits until they are paused and the drive is
 *   idle, reads the entries 1 and 0 of the table range from the archive
 *   D_002EE9A0 into two buffers of D_00285170, creates a texture from each and
 *   stores the texture handles and their data pointers. It then runs
 *   func_09D440 for the third image. When every step succeeds, the flag
 *   D_001C9CE8 is cleared and 1 is returned.
 * Evidence: The named imports pause the ATRAC streams and check the drive.
 *   func_09D9C8 gives the archive index of a slot, type and image, func_123410
 *   reads an archive entry into memory and func_09A9F8 is the memory texture
 *   loader. Accepted map code reads the same buffers as packed 4-bit images.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x09D4E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x09D4E0 */
typedef struct {
    char images[3][0x20800];
    int textures[3];
    int infos[3];
} MapImages;

extern MapImages D_00285170;
extern char D_002EE9A0[];
extern unsigned char D_001C9CE8;
extern unsigned char D_001C9CEA;

extern void SND_PauseAtrac__Fbi(int pause, int stream);
extern void SND_UpdateATRAC__Fv(void);
extern int SND_IsAllAtracPaused__Fv(void);
extern void snd_StreamSafeCheckCDIdle(int block);
extern int func_09D710(unsigned int value);
extern int func_09D968(unsigned int slot, unsigned int type);
extern int func_09D9C8(int index, unsigned int slot, unsigned int type);
extern void *func_123410(void *file, int id, void *dst, unsigned int limit);
extern int func_09A9F8(char *data, int size, int a, int b, int c, int d);
extern int func_099FE0(int texture);
extern int func_09D440(unsigned int slot, unsigned int type);

static __inline__ int LoadImage(char *file, int index, char *data, int id, int ok)
{
    int texture;
    int result;

    if (func_123410(file, id, data, 0x20800)) {
        texture = func_09A9F8(data, 0x2031C, 0, 0, 1, 0);
        D_00285170.textures[index] = texture;
        if (texture)
            D_00285170.infos[index] = func_099FE0(texture);
        result = ok != 0;
    } else {
        result = 0;
    }
    return result;
}

int func_09D4E0(unsigned int slot, unsigned int type)
{
    int ok;
    int last;

    if (!func_09D710(slot) || !D_001C9CEA)
        return 0;
    func_09D968(slot, type);
    ok = 1;
    SND_PauseAtrac__Fbi(1, -1);
    while (!SND_IsAllAtracPaused__Fv())
        SND_UpdateATRAC__Fv();
    snd_StreamSafeCheckCDIdle(1);
    ok = LoadImage(D_002EE9A0, 0, D_00285170.images[0], func_09D9C8(1, slot, type), ok);
    ok = LoadImage(D_002EE9A0, 1, D_00285170.images[1], func_09D9C8(0, slot, type), ok);
    last = func_09D440(slot, type) != 0;
    ok &= last;
    if (ok)
        D_001C9CE8 = 0;
    return ok;
}
