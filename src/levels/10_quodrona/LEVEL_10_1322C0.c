/* RAC5 role
 * Symbol: func_1322C0
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_131890 starts a read into the buffer D_00391200,
 *   func_131968 tells whether it is finished and func_131980 whether it
 *   failed. func_12F8A0 and func_12F958 return the size and the file position
 *   of an entry, and func_0A4DD0 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1322C0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1322C0 */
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

extern Record D_00397A18[];
extern int D_0020FCE4;
extern unsigned int D_0020FCD4;
extern int D_0020FCD8;
extern int D_0020FCDC;
extern char D_00391200[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_132220(unsigned int);
extern int func_1321E8(unsigned int);
extern int func_131980(void);
extern int func_131918(int);
extern int func_131998(int);
extern int func_131968(void);
extern int func_131890(int, int, char *, unsigned int, int);
extern int func_12F8A0(void *, int);
extern int func_12F958(void *, int);
extern int func_0A4DD0(const unsigned char *, unsigned int, int, int, int, int *);

void func_1322C0(void)
{
    unsigned int i;

    if (D_0020FCE4 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_00397A18[i].field810 == 0)
                continue;
            if (func_132220(i) == 0)
                continue;
            if (func_1321E8(i) != 0)
                continue;
            D_0020FCE4 = i;
            break;
        }
    }
    if (D_0020FCE4 < 0)
        return;

    switch (D_00397A18[D_0020FCE4].state) {
    case 6:
        if (func_131980()) {
            D_00397A18[D_0020FCE4].state = 7;
            func_131918(1);
            func_131998(1);
            D_0020FCE4 = -1;
        } else if (D_00397A18[D_0020FCE4].field810) {
            D_00397A18[D_0020FCE4].state = D_00397A18[D_0020FCE4].field814 == 0 ? 3 : 4;
            func_131918(1);
        } else if (func_131968()) {
            if (D_0020FCD4 > 0x6000) {

                memcpy((void *)D_0020FCD8, D_00391200, 0x6000);
                D_0020FCD4 -= 0x6000;
                D_0020FCD8 += 0x6000;
                D_0020FCDC += 0x6000;
                if (!func_131890(1, D_00397A18[D_0020FCE4].key, D_00391200,
                                 D_0020FCD4 > 0x6000 ? 0x6000 : D_0020FCD4, D_0020FCDC)) {
                    D_00397A18[D_0020FCE4].state = 7;
                    D_0020FCE4 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_0020FCD8, D_00391200, D_0020FCD4);
                D_00397A18[D_0020FCE4].state = 5;
                D_0020FCD4 = 0;
                D_0020FCD8 = 0;
                D_0020FCDC = 0;
                v = func_12F8A0(&D_00397A18[D_0020FCE4], D_00397A18[D_0020FCE4].field814);
                func_0A4DD0(D_00397A18[D_0020FCE4].texture_data, v, 0, 1, 1,
                            &D_00397A18[D_0020FCE4].field820);
                D_0020FCE4 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_12F8A0(&D_00397A18[D_0020FCE4], D_00397A18[D_0020FCE4].field810);
        int b = func_12F958(&D_00397A18[D_0020FCE4], D_00397A18[D_0020FCE4].field810);
        D_0020FCD4 = a;
        D_0020FCDC = b;
        }
        D_0020FCD8 = (int)D_00397A18[D_0020FCE4].texture_data;
        if (func_131968()) {
            if (func_131890(1, D_00397A18[D_0020FCE4].key, D_00391200, 0x6000, D_0020FCDC)) {
                D_00397A18[D_0020FCE4].state = 6;
                D_00397A18[D_0020FCE4].field814 = D_00397A18[D_0020FCE4].field810;
                D_00397A18[D_0020FCE4].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_00397A18[D_0020FCE4].field810)
            D_00397A18[D_0020FCE4].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_00397A18[D_0020FCE4].field810)
            D_00397A18[D_0020FCE4].state = 3;
        break;
    }
}
