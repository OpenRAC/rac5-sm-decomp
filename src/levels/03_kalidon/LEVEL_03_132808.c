/* RAC5 role
 * Symbol: func_132808
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_131DD8 starts a read into the buffer D_003A2C80,
 *   func_131EB0 tells whether it is finished and func_131EC8 whether it
 *   failed. func_12FE08 and func_12FEC0 return the size and the file position
 *   of an entry, and func_0A3A38 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x132808; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x132808 */
typedef struct {
    int pad00[2];
    int key;
    char pad0c[0x80c - 0xc];
    const unsigned char *texture_data;
    int field810;
    int field814;
    int state;
    int field81c;
    int field820;
} Record;

extern Record D_003A9498[];
extern int D_0021F704;
extern unsigned int D_0021F6F4;
extern int D_0021F6F8;
extern int D_0021F6FC;
extern char D_003A2C80[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_132768(unsigned int);
extern int func_132730(unsigned int);
extern int func_131EC8(void);
extern int func_131E60(int);
extern int func_131EE0(int);
extern int func_131EB0(void);
extern int func_131DD8(int, int, char *, unsigned int, int);
extern int func_12FE08(void *, int);
extern int func_12FEC0(void *, int);
extern int func_0A3A38(const unsigned char *, unsigned int, int, int, int, int *);

void func_132808(void)
{
    unsigned int i;

    if (D_0021F704 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_003A9498[i].field810 == 0)
                continue;
            if (func_132768(i) == 0)
                continue;
            if (func_132730(i) != 0)
                continue;
            D_0021F704 = i;
            break;
        }
    }
    if (D_0021F704 < 0)
        return;

    switch (D_003A9498[D_0021F704].state) {
    case 6:
        if (func_131EC8()) {
            D_003A9498[D_0021F704].state = 7;
            func_131E60(1);
            func_131EE0(1);
            D_0021F704 = -1;
        } else if (D_003A9498[D_0021F704].field810) {
            D_003A9498[D_0021F704].state = D_003A9498[D_0021F704].field814 == 0 ? 3 : 4;
            func_131E60(1);
        } else if (func_131EB0()) {
            if (D_0021F6F4 > 0x6000) {

                memcpy((void *)D_0021F6F8, D_003A2C80, 0x6000);
                D_0021F6F4 -= 0x6000;
                D_0021F6F8 += 0x6000;
                D_0021F6FC += 0x6000;
                if (!func_131DD8(1, D_003A9498[D_0021F704].key, D_003A2C80,
                                 D_0021F6F4 > 0x6000 ? 0x6000 : D_0021F6F4, D_0021F6FC)) {
                    D_003A9498[D_0021F704].state = 7;
                    D_0021F704 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_0021F6F8, D_003A2C80, D_0021F6F4);
                D_003A9498[D_0021F704].state = 5;
                D_0021F6F4 = 0;
                D_0021F6F8 = 0;
                D_0021F6FC = 0;
                v = func_12FE08(&D_003A9498[D_0021F704], D_003A9498[D_0021F704].field814);
                func_0A3A38(D_003A9498[D_0021F704].texture_data, v, 0, 1, 1,
                            &D_003A9498[D_0021F704].field820);
                D_0021F704 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_12FE08(&D_003A9498[D_0021F704], D_003A9498[D_0021F704].field810);
        int b = func_12FEC0(&D_003A9498[D_0021F704], D_003A9498[D_0021F704].field810);
        D_0021F6F4 = a;
        D_0021F6FC = b;
        }
        D_0021F6F8 = (int)D_003A9498[D_0021F704].texture_data;
        if (func_131EB0()) {
            if (func_131DD8(1, D_003A9498[D_0021F704].key, D_003A2C80, 0x6000, D_0021F6FC)) {
                D_003A9498[D_0021F704].state = 6;
                D_003A9498[D_0021F704].field814 = D_003A9498[D_0021F704].field810;
                D_003A9498[D_0021F704].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_003A9498[D_0021F704].field810)
            D_003A9498[D_0021F704].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_003A9498[D_0021F704].field810)
            D_003A9498[D_0021F704].state = 3;
        break;
    }
}
