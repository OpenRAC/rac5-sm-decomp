/* RAC5 role
 * Symbol: func_129F40
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_129510 starts a read into the buffer D_00353CC0,
 *   func_1295E8 tells whether it is finished and func_129600 whether it
 *   failed. func_127540 and func_1275F8 return the size and the file position
 *   of an entry, and func_09D530 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x129F40; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x129F40 */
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

extern Record D_0035A4D8[];
extern int D_001D7D04;
extern unsigned int D_001D7CF4;
extern int D_001D7CF8;
extern int D_001D7CFC;
extern char D_00353CC0[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_129EA0(unsigned int);
extern int func_129E68(unsigned int);
extern int func_129600(void);
extern int func_129598(int);
extern int func_129618(int);
extern int func_1295E8(void);
extern int func_129510(int, int, char *, unsigned int, int);
extern int func_127540(void *, int);
extern int func_1275F8(void *, int);
extern int func_09D530(const unsigned char *, unsigned int, int, int, int, int *);

void func_129F40(void)
{
    unsigned int i;

    if (D_001D7D04 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_0035A4D8[i].field810 == 0)
                continue;
            if (func_129EA0(i) == 0)
                continue;
            if (func_129E68(i) != 0)
                continue;
            D_001D7D04 = i;
            break;
        }
    }
    if (D_001D7D04 < 0)
        return;

    switch (D_0035A4D8[D_001D7D04].state) {
    case 6:
        if (func_129600()) {
            D_0035A4D8[D_001D7D04].state = 7;
            func_129598(1);
            func_129618(1);
            D_001D7D04 = -1;
        } else if (D_0035A4D8[D_001D7D04].field810) {
            D_0035A4D8[D_001D7D04].state = D_0035A4D8[D_001D7D04].field814 == 0 ? 3 : 4;
            func_129598(1);
        } else if (func_1295E8()) {
            if (D_001D7CF4 > 0x6000) {

                memcpy((void *)D_001D7CF8, D_00353CC0, 0x6000);
                D_001D7CF4 -= 0x6000;
                D_001D7CF8 += 0x6000;
                D_001D7CFC += 0x6000;
                if (!func_129510(1, D_0035A4D8[D_001D7D04].key, D_00353CC0,
                                 D_001D7CF4 > 0x6000 ? 0x6000 : D_001D7CF4, D_001D7CFC)) {
                    D_0035A4D8[D_001D7D04].state = 7;
                    D_001D7D04 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001D7CF8, D_00353CC0, D_001D7CF4);
                D_0035A4D8[D_001D7D04].state = 5;
                D_001D7CF4 = 0;
                D_001D7CF8 = 0;
                D_001D7CFC = 0;
                v = func_127540(&D_0035A4D8[D_001D7D04], D_0035A4D8[D_001D7D04].field814);
                func_09D530(D_0035A4D8[D_001D7D04].texture_data, v, 0, 1, 1,
                            &D_0035A4D8[D_001D7D04].field820);
                D_001D7D04 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_127540(&D_0035A4D8[D_001D7D04], D_0035A4D8[D_001D7D04].field810);
        int b = func_1275F8(&D_0035A4D8[D_001D7D04], D_0035A4D8[D_001D7D04].field810);
        D_001D7CF4 = a;
        D_001D7CFC = b;
        }
        D_001D7CF8 = (int)D_0035A4D8[D_001D7D04].texture_data;
        if (func_1295E8()) {
            if (func_129510(1, D_0035A4D8[D_001D7D04].key, D_00353CC0, 0x6000, D_001D7CFC)) {
                D_0035A4D8[D_001D7D04].state = 6;
                D_0035A4D8[D_001D7D04].field814 = D_0035A4D8[D_001D7D04].field810;
                D_0035A4D8[D_001D7D04].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_0035A4D8[D_001D7D04].field810)
            D_0035A4D8[D_001D7D04].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_0035A4D8[D_001D7D04].field810)
            D_0035A4D8[D_001D7D04].state = 3;
        break;
    }
}
