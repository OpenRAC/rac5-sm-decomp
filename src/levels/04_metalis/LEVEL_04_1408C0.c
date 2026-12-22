/* RAC5 role
 * Symbol: func_1408C0
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_13FE90 starts a read into the buffer D_003A2600,
 *   func_13FF68 tells whether it is finished and func_13FF80 whether it
 *   failed. func_13DEC0 and func_13DF78 return the size and the file position
 *   of an entry, and func_0A8EC8 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1408C0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1408C0 */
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

extern Record D_003A8E18[];
extern int D_002204A4;
extern unsigned int D_00220494;
extern int D_00220498;
extern int D_0022049C;
extern char D_003A2600[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_140820(unsigned int);
extern int func_1407E8(unsigned int);
extern int func_13FF80(void);
extern int func_13FF18(int);
extern int func_13FF98(int);
extern int func_13FF68(void);
extern int func_13FE90(int, int, char *, unsigned int, int);
extern int func_13DEC0(void *, int);
extern int func_13DF78(void *, int);
extern int func_0A8EC8(const unsigned char *, unsigned int, int, int, int, int *);

void func_1408C0(void)
{
    unsigned int i;

    if (D_002204A4 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_003A8E18[i].field810 == 0)
                continue;
            if (func_140820(i) == 0)
                continue;
            if (func_1407E8(i) != 0)
                continue;
            D_002204A4 = i;
            break;
        }
    }
    if (D_002204A4 < 0)
        return;

    switch (D_003A8E18[D_002204A4].state) {
    case 6:
        if (func_13FF80()) {
            D_003A8E18[D_002204A4].state = 7;
            func_13FF18(1);
            func_13FF98(1);
            D_002204A4 = -1;
        } else if (D_003A8E18[D_002204A4].field810) {
            D_003A8E18[D_002204A4].state = D_003A8E18[D_002204A4].field814 == 0 ? 3 : 4;
            func_13FF18(1);
        } else if (func_13FF68()) {
            if (D_00220494 > 0x6000) {

                memcpy((void *)D_00220498, D_003A2600, 0x6000);
                D_00220494 -= 0x6000;
                D_00220498 += 0x6000;
                D_0022049C += 0x6000;
                if (!func_13FE90(1, D_003A8E18[D_002204A4].key, D_003A2600,
                                 D_00220494 > 0x6000 ? 0x6000 : D_00220494, D_0022049C)) {
                    D_003A8E18[D_002204A4].state = 7;
                    D_002204A4 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_00220498, D_003A2600, D_00220494);
                D_003A8E18[D_002204A4].state = 5;
                D_00220494 = 0;
                D_00220498 = 0;
                D_0022049C = 0;
                v = func_13DEC0(&D_003A8E18[D_002204A4], D_003A8E18[D_002204A4].field814);
                func_0A8EC8(D_003A8E18[D_002204A4].texture_data, v, 0, 1, 1,
                            &D_003A8E18[D_002204A4].field820);
                D_002204A4 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_13DEC0(&D_003A8E18[D_002204A4], D_003A8E18[D_002204A4].field810);
        int b = func_13DF78(&D_003A8E18[D_002204A4], D_003A8E18[D_002204A4].field810);
        D_00220494 = a;
        D_0022049C = b;
        }
        D_00220498 = (int)D_003A8E18[D_002204A4].texture_data;
        if (func_13FF68()) {
            if (func_13FE90(1, D_003A8E18[D_002204A4].key, D_003A2600, 0x6000, D_0022049C)) {
                D_003A8E18[D_002204A4].state = 6;
                D_003A8E18[D_002204A4].field814 = D_003A8E18[D_002204A4].field810;
                D_003A8E18[D_002204A4].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_003A8E18[D_002204A4].field810)
            D_003A8E18[D_002204A4].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_003A8E18[D_002204A4].field810)
            D_003A8E18[D_002204A4].state = 3;
        break;
    }
}
