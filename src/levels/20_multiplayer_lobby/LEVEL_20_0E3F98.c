/* RAC5 role
 * Symbol: func_0E3F98
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_0E3568 starts a read into the buffer D_001F9200,
 *   func_0E3640 tells whether it is finished and func_0E3658 whether it
 *   failed. func_0E16A8 and func_0E1760 return the size and the file position
 *   of an entry, and func_07D520 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E3F98; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E3F98 */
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

extern Record D_001FFA18[];
extern int D_00117254;
extern unsigned int D_00117244;
extern int D_00117248;
extern int D_0011724C;
extern char D_001F9200[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_0E3EF8(unsigned int);
extern int func_0E3EC0(unsigned int);
extern int func_0E3658(void);
extern int func_0E35F0(int);
extern int func_0E3670(int);
extern int func_0E3640(void);
extern int func_0E3568(int, int, char *, unsigned int, int);
extern int func_0E16A8(void *, int);
extern int func_0E1760(void *, int);
extern int func_07D520(const unsigned char *, unsigned int, int, int, int, int *);

void func_0E3F98(void)
{
    unsigned int i;

    if (D_00117254 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_001FFA18[i].field810 == 0)
                continue;
            if (func_0E3EF8(i) == 0)
                continue;
            if (func_0E3EC0(i) != 0)
                continue;
            D_00117254 = i;
            break;
        }
    }
    if (D_00117254 < 0)
        return;

    switch (D_001FFA18[D_00117254].state) {
    case 6:
        if (func_0E3658()) {
            D_001FFA18[D_00117254].state = 7;
            func_0E35F0(1);
            func_0E3670(1);
            D_00117254 = -1;
        } else if (D_001FFA18[D_00117254].field810) {
            D_001FFA18[D_00117254].state = D_001FFA18[D_00117254].field814 == 0 ? 3 : 4;
            func_0E35F0(1);
        } else if (func_0E3640()) {
            if (D_00117244 > 0x6000) {

                memcpy((void *)D_00117248, D_001F9200, 0x6000);
                D_00117244 -= 0x6000;
                D_00117248 += 0x6000;
                D_0011724C += 0x6000;
                if (!func_0E3568(1, D_001FFA18[D_00117254].key, D_001F9200,
                                 D_00117244 > 0x6000 ? 0x6000 : D_00117244, D_0011724C)) {
                    D_001FFA18[D_00117254].state = 7;
                    D_00117254 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_00117248, D_001F9200, D_00117244);
                D_001FFA18[D_00117254].state = 5;
                D_00117244 = 0;
                D_00117248 = 0;
                D_0011724C = 0;
                v = func_0E16A8(&D_001FFA18[D_00117254], D_001FFA18[D_00117254].field814);
                func_07D520(D_001FFA18[D_00117254].texture_data, v, 0, 1, 1,
                            &D_001FFA18[D_00117254].field820);
                D_00117254 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_0E16A8(&D_001FFA18[D_00117254], D_001FFA18[D_00117254].field810);
        int b = func_0E1760(&D_001FFA18[D_00117254], D_001FFA18[D_00117254].field810);
        D_00117244 = a;
        D_0011724C = b;
        }
        D_00117248 = (int)D_001FFA18[D_00117254].texture_data;
        if (func_0E3640()) {
            if (func_0E3568(1, D_001FFA18[D_00117254].key, D_001F9200, 0x6000, D_0011724C)) {
                D_001FFA18[D_00117254].state = 6;
                D_001FFA18[D_00117254].field814 = D_001FFA18[D_00117254].field810;
                D_001FFA18[D_00117254].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_001FFA18[D_00117254].field810)
            D_001FFA18[D_00117254].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_001FFA18[D_00117254].field810)
            D_001FFA18[D_00117254].state = 3;
        break;
    }
}
