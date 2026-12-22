/* RAC5 role
 * Symbol: func_110728
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_10FCF8 starts a read into the buffer D_002C6FA0,
 *   func_10FDD0 tells whether it is finished and func_10FDE8 whether it
 *   failed. func_10DE38 and func_10DEF0 return the size and the file position
 *   of an entry, and func_092320 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x110728; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x110728 */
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

extern Record D_002CD7B8[];
extern int D_001A8194;
extern unsigned int D_001A8184;
extern int D_001A8188;
extern int D_001A818C;
extern char D_002C6FA0[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_110688(unsigned int);
extern int func_110650(unsigned int);
extern int func_10FDE8(void);
extern int func_10FD80(int);
extern int func_10FE00(int);
extern int func_10FDD0(void);
extern int func_10FCF8(int, int, char *, unsigned int, int);
extern int func_10DE38(void *, int);
extern int func_10DEF0(void *, int);
extern int func_092320(const unsigned char *, unsigned int, int, int, int, int *);

void func_110728(void)
{
    unsigned int i;

    if (D_001A8194 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_002CD7B8[i].field810 == 0)
                continue;
            if (func_110688(i) == 0)
                continue;
            if (func_110650(i) != 0)
                continue;
            D_001A8194 = i;
            break;
        }
    }
    if (D_001A8194 < 0)
        return;

    switch (D_002CD7B8[D_001A8194].state) {
    case 6:
        if (func_10FDE8()) {
            D_002CD7B8[D_001A8194].state = 7;
            func_10FD80(1);
            func_10FE00(1);
            D_001A8194 = -1;
        } else if (D_002CD7B8[D_001A8194].field810) {
            D_002CD7B8[D_001A8194].state = D_002CD7B8[D_001A8194].field814 == 0 ? 3 : 4;
            func_10FD80(1);
        } else if (func_10FDD0()) {
            if (D_001A8184 > 0x6000) {

                memcpy((void *)D_001A8188, D_002C6FA0, 0x6000);
                D_001A8184 -= 0x6000;
                D_001A8188 += 0x6000;
                D_001A818C += 0x6000;
                if (!func_10FCF8(1, D_002CD7B8[D_001A8194].key, D_002C6FA0,
                                 D_001A8184 > 0x6000 ? 0x6000 : D_001A8184, D_001A818C)) {
                    D_002CD7B8[D_001A8194].state = 7;
                    D_001A8194 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001A8188, D_002C6FA0, D_001A8184);
                D_002CD7B8[D_001A8194].state = 5;
                D_001A8184 = 0;
                D_001A8188 = 0;
                D_001A818C = 0;
                v = func_10DE38(&D_002CD7B8[D_001A8194], D_002CD7B8[D_001A8194].field814);
                func_092320(D_002CD7B8[D_001A8194].texture_data, v, 0, 1, 1,
                            &D_002CD7B8[D_001A8194].field820);
                D_001A8194 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_10DE38(&D_002CD7B8[D_001A8194], D_002CD7B8[D_001A8194].field810);
        int b = func_10DEF0(&D_002CD7B8[D_001A8194], D_002CD7B8[D_001A8194].field810);
        D_001A8184 = a;
        D_001A818C = b;
        }
        D_001A8188 = (int)D_002CD7B8[D_001A8194].texture_data;
        if (func_10FDD0()) {
            if (func_10FCF8(1, D_002CD7B8[D_001A8194].key, D_002C6FA0, 0x6000, D_001A818C)) {
                D_002CD7B8[D_001A8194].state = 6;
                D_002CD7B8[D_001A8194].field814 = D_002CD7B8[D_001A8194].field810;
                D_002CD7B8[D_001A8194].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_002CD7B8[D_001A8194].field810)
            D_002CD7B8[D_001A8194].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_002CD7B8[D_001A8194].field810)
            D_002CD7B8[D_001A8194].state = 3;
        break;
    }
}
