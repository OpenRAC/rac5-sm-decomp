/* RAC5 role
 * Symbol: func_0F3308
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_0F28D8 starts a read into the buffer D_0029F180,
 *   func_0F29B0 tells whether it is finished and func_0F29C8 whether it
 *   failed. func_0F0908 and func_0F09C0 return the size and the file position
 *   of an entry, and func_0845B0 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F3308, LEVEL_21.REL + 0x0F3308; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F3308 */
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

extern Record D_002A5998[];
extern int D_0015B9E4;
extern unsigned int D_0015B9D4;
extern int D_0015B9D8;
extern int D_0015B9DC;
extern char D_0029F180[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_0F3268(unsigned int);
extern int func_0F3230(unsigned int);
extern int func_0F29C8(void);
extern int func_0F2960(int);
extern int func_0F29E0(int);
extern int func_0F29B0(void);
extern int func_0F28D8(int, int, char *, unsigned int, int);
extern int func_0F0908(void *, int);
extern int func_0F09C0(void *, int);
extern int func_0845B0(const unsigned char *, unsigned int, int, int, int, int *);

void func_0F3308(void)
{
    unsigned int i;

    if (D_0015B9E4 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_002A5998[i].field810 == 0)
                continue;
            if (func_0F3268(i) == 0)
                continue;
            if (func_0F3230(i) != 0)
                continue;
            D_0015B9E4 = i;
            break;
        }
    }
    if (D_0015B9E4 < 0)
        return;

    switch (D_002A5998[D_0015B9E4].state) {
    case 6:
        if (func_0F29C8()) {
            D_002A5998[D_0015B9E4].state = 7;
            func_0F2960(1);
            func_0F29E0(1);
            D_0015B9E4 = -1;
        } else if (D_002A5998[D_0015B9E4].field810) {
            D_002A5998[D_0015B9E4].state = D_002A5998[D_0015B9E4].field814 == 0 ? 3 : 4;
            func_0F2960(1);
        } else if (func_0F29B0()) {
            if (D_0015B9D4 > 0x6000) {

                memcpy((void *)D_0015B9D8, D_0029F180, 0x6000);
                D_0015B9D4 -= 0x6000;
                D_0015B9D8 += 0x6000;
                D_0015B9DC += 0x6000;
                if (!func_0F28D8(1, D_002A5998[D_0015B9E4].key, D_0029F180,
                                 D_0015B9D4 > 0x6000 ? 0x6000 : D_0015B9D4, D_0015B9DC)) {
                    D_002A5998[D_0015B9E4].state = 7;
                    D_0015B9E4 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_0015B9D8, D_0029F180, D_0015B9D4);
                D_002A5998[D_0015B9E4].state = 5;
                D_0015B9D4 = 0;
                D_0015B9D8 = 0;
                D_0015B9DC = 0;
                v = func_0F0908(&D_002A5998[D_0015B9E4], D_002A5998[D_0015B9E4].field814);
                func_0845B0(D_002A5998[D_0015B9E4].texture_data, v, 0, 1, 1,
                            &D_002A5998[D_0015B9E4].field820);
                D_0015B9E4 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_0F0908(&D_002A5998[D_0015B9E4], D_002A5998[D_0015B9E4].field810);
        int b = func_0F09C0(&D_002A5998[D_0015B9E4], D_002A5998[D_0015B9E4].field810);
        D_0015B9D4 = a;
        D_0015B9DC = b;
        }
        D_0015B9D8 = (int)D_002A5998[D_0015B9E4].texture_data;
        if (func_0F29B0()) {
            if (func_0F28D8(1, D_002A5998[D_0015B9E4].key, D_0029F180, 0x6000, D_0015B9DC)) {
                D_002A5998[D_0015B9E4].state = 6;
                D_002A5998[D_0015B9E4].field814 = D_002A5998[D_0015B9E4].field810;
                D_002A5998[D_0015B9E4].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_002A5998[D_0015B9E4].field810)
            D_002A5998[D_0015B9E4].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_002A5998[D_0015B9E4].field810)
            D_002A5998[D_0015B9E4].state = 3;
        break;
    }
}
