/* RAC5 role
 * Symbol: func_1111B0
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_110780 starts a read into the buffer D_002D5CA0,
 *   func_110858 tells whether it is finished and func_110870 whether it
 *   failed. func_10E8C0 and func_10E978 return the size and the file position
 *   of an entry, and func_092E28 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1111B0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1111B0 */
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

extern Record D_002DC4B8[];
extern int D_001B4B94;
extern unsigned int D_001B4B84;
extern int D_001B4B88;
extern int D_001B4B8C;
extern char D_002D5CA0[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_111110(unsigned int);
extern int func_1110D8(unsigned int);
extern int func_110870(void);
extern int func_110808(int);
extern int func_110888(int);
extern int func_110858(void);
extern int func_110780(int, int, char *, unsigned int, int);
extern int func_10E8C0(void *, int);
extern int func_10E978(void *, int);
extern int func_092E28(const unsigned char *, unsigned int, int, int, int, int *);

void func_1111B0(void)
{
    unsigned int i;

    if (D_001B4B94 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_002DC4B8[i].field810 == 0)
                continue;
            if (func_111110(i) == 0)
                continue;
            if (func_1110D8(i) != 0)
                continue;
            D_001B4B94 = i;
            break;
        }
    }
    if (D_001B4B94 < 0)
        return;

    switch (D_002DC4B8[D_001B4B94].state) {
    case 6:
        if (func_110870()) {
            D_002DC4B8[D_001B4B94].state = 7;
            func_110808(1);
            func_110888(1);
            D_001B4B94 = -1;
        } else if (D_002DC4B8[D_001B4B94].field810) {
            D_002DC4B8[D_001B4B94].state = D_002DC4B8[D_001B4B94].field814 == 0 ? 3 : 4;
            func_110808(1);
        } else if (func_110858()) {
            if (D_001B4B84 > 0x6000) {

                memcpy((void *)D_001B4B88, D_002D5CA0, 0x6000);
                D_001B4B84 -= 0x6000;
                D_001B4B88 += 0x6000;
                D_001B4B8C += 0x6000;
                if (!func_110780(1, D_002DC4B8[D_001B4B94].key, D_002D5CA0,
                                 D_001B4B84 > 0x6000 ? 0x6000 : D_001B4B84, D_001B4B8C)) {
                    D_002DC4B8[D_001B4B94].state = 7;
                    D_001B4B94 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001B4B88, D_002D5CA0, D_001B4B84);
                D_002DC4B8[D_001B4B94].state = 5;
                D_001B4B84 = 0;
                D_001B4B88 = 0;
                D_001B4B8C = 0;
                v = func_10E8C0(&D_002DC4B8[D_001B4B94], D_002DC4B8[D_001B4B94].field814);
                func_092E28(D_002DC4B8[D_001B4B94].texture_data, v, 0, 1, 1,
                            &D_002DC4B8[D_001B4B94].field820);
                D_001B4B94 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_10E8C0(&D_002DC4B8[D_001B4B94], D_002DC4B8[D_001B4B94].field810);
        int b = func_10E978(&D_002DC4B8[D_001B4B94], D_002DC4B8[D_001B4B94].field810);
        D_001B4B84 = a;
        D_001B4B8C = b;
        }
        D_001B4B88 = (int)D_002DC4B8[D_001B4B94].texture_data;
        if (func_110858()) {
            if (func_110780(1, D_002DC4B8[D_001B4B94].key, D_002D5CA0, 0x6000, D_001B4B8C)) {
                D_002DC4B8[D_001B4B94].state = 6;
                D_002DC4B8[D_001B4B94].field814 = D_002DC4B8[D_001B4B94].field810;
                D_002DC4B8[D_001B4B94].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_002DC4B8[D_001B4B94].field810)
            D_002DC4B8[D_001B4B94].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_002DC4B8[D_001B4B94].field810)
            D_002DC4B8[D_001B4B94].state = 3;
        break;
    }
}
