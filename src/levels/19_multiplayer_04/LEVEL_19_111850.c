/* RAC5 role
 * Symbol: func_111850
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_110E20 starts a read into the buffer D_002D5E20,
 *   func_110EF8 tells whether it is finished and func_110F10 whether it
 *   failed. func_10EF60 and func_10F018 return the size and the file position
 *   of an entry, and func_0926B8 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x111850; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x111850 */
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

extern Record D_002DC638[];
extern int D_001B5D14;
extern unsigned int D_001B5D04;
extern int D_001B5D08;
extern int D_001B5D0C;
extern char D_002D5E20[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_1117B0(unsigned int);
extern int func_111778(unsigned int);
extern int func_110F10(void);
extern int func_110EA8(int);
extern int func_110F28(int);
extern int func_110EF8(void);
extern int func_110E20(int, int, char *, unsigned int, int);
extern int func_10EF60(void *, int);
extern int func_10F018(void *, int);
extern int func_0926B8(const unsigned char *, unsigned int, int, int, int, int *);

void func_111850(void)
{
    unsigned int i;

    if (D_001B5D14 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_002DC638[i].field810 == 0)
                continue;
            if (func_1117B0(i) == 0)
                continue;
            if (func_111778(i) != 0)
                continue;
            D_001B5D14 = i;
            break;
        }
    }
    if (D_001B5D14 < 0)
        return;

    switch (D_002DC638[D_001B5D14].state) {
    case 6:
        if (func_110F10()) {
            D_002DC638[D_001B5D14].state = 7;
            func_110EA8(1);
            func_110F28(1);
            D_001B5D14 = -1;
        } else if (D_002DC638[D_001B5D14].field810) {
            D_002DC638[D_001B5D14].state = D_002DC638[D_001B5D14].field814 == 0 ? 3 : 4;
            func_110EA8(1);
        } else if (func_110EF8()) {
            if (D_001B5D04 > 0x6000) {

                memcpy((void *)D_001B5D08, D_002D5E20, 0x6000);
                D_001B5D04 -= 0x6000;
                D_001B5D08 += 0x6000;
                D_001B5D0C += 0x6000;
                if (!func_110E20(1, D_002DC638[D_001B5D14].key, D_002D5E20,
                                 D_001B5D04 > 0x6000 ? 0x6000 : D_001B5D04, D_001B5D0C)) {
                    D_002DC638[D_001B5D14].state = 7;
                    D_001B5D14 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001B5D08, D_002D5E20, D_001B5D04);
                D_002DC638[D_001B5D14].state = 5;
                D_001B5D04 = 0;
                D_001B5D08 = 0;
                D_001B5D0C = 0;
                v = func_10EF60(&D_002DC638[D_001B5D14], D_002DC638[D_001B5D14].field814);
                func_0926B8(D_002DC638[D_001B5D14].texture_data, v, 0, 1, 1,
                            &D_002DC638[D_001B5D14].field820);
                D_001B5D14 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_10EF60(&D_002DC638[D_001B5D14], D_002DC638[D_001B5D14].field810);
        int b = func_10F018(&D_002DC638[D_001B5D14], D_002DC638[D_001B5D14].field810);
        D_001B5D04 = a;
        D_001B5D0C = b;
        }
        D_001B5D08 = (int)D_002DC638[D_001B5D14].texture_data;
        if (func_110EF8()) {
            if (func_110E20(1, D_002DC638[D_001B5D14].key, D_002D5E20, 0x6000, D_001B5D0C)) {
                D_002DC638[D_001B5D14].state = 6;
                D_002DC638[D_001B5D14].field814 = D_002DC638[D_001B5D14].field810;
                D_002DC638[D_001B5D14].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_002DC638[D_001B5D14].field810)
            D_002DC638[D_001B5D14].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_002DC638[D_001B5D14].field810)
            D_002DC638[D_001B5D14].state = 3;
        break;
    }
}
