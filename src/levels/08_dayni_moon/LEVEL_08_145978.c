/* RAC5 role
 * Symbol: func_145978
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_144F48 starts a read into the buffer D_003D7080,
 *   func_145020 tells whether it is finished and func_145038 whether it
 *   failed. func_142F78 and func_143030 return the size and the file position
 *   of an entry, and func_0AE5B0 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x145978; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x145978 */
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

extern Record D_003DD898[];
extern int D_0024FF44;
extern unsigned int D_0024FF34;
extern int D_0024FF38;
extern int D_0024FF3C;
extern char D_003D7080[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_1458D8(unsigned int);
extern int func_1458A0(unsigned int);
extern int func_145038(void);
extern int func_144FD0(int);
extern int func_145050(int);
extern int func_145020(void);
extern int func_144F48(int, int, char *, unsigned int, int);
extern int func_142F78(void *, int);
extern int func_143030(void *, int);
extern int func_0AE5B0(const unsigned char *, unsigned int, int, int, int, int *);

void func_145978(void)
{
    unsigned int i;

    if (D_0024FF44 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_003DD898[i].field810 == 0)
                continue;
            if (func_1458D8(i) == 0)
                continue;
            if (func_1458A0(i) != 0)
                continue;
            D_0024FF44 = i;
            break;
        }
    }
    if (D_0024FF44 < 0)
        return;

    switch (D_003DD898[D_0024FF44].state) {
    case 6:
        if (func_145038()) {
            D_003DD898[D_0024FF44].state = 7;
            func_144FD0(1);
            func_145050(1);
            D_0024FF44 = -1;
        } else if (D_003DD898[D_0024FF44].field810) {
            D_003DD898[D_0024FF44].state = D_003DD898[D_0024FF44].field814 == 0 ? 3 : 4;
            func_144FD0(1);
        } else if (func_145020()) {
            if (D_0024FF34 > 0x6000) {

                memcpy((void *)D_0024FF38, D_003D7080, 0x6000);
                D_0024FF34 -= 0x6000;
                D_0024FF38 += 0x6000;
                D_0024FF3C += 0x6000;
                if (!func_144F48(1, D_003DD898[D_0024FF44].key, D_003D7080,
                                 D_0024FF34 > 0x6000 ? 0x6000 : D_0024FF34, D_0024FF3C)) {
                    D_003DD898[D_0024FF44].state = 7;
                    D_0024FF44 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_0024FF38, D_003D7080, D_0024FF34);
                D_003DD898[D_0024FF44].state = 5;
                D_0024FF34 = 0;
                D_0024FF38 = 0;
                D_0024FF3C = 0;
                v = func_142F78(&D_003DD898[D_0024FF44], D_003DD898[D_0024FF44].field814);
                func_0AE5B0(D_003DD898[D_0024FF44].texture_data, v, 0, 1, 1,
                            &D_003DD898[D_0024FF44].field820);
                D_0024FF44 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_142F78(&D_003DD898[D_0024FF44], D_003DD898[D_0024FF44].field810);
        int b = func_143030(&D_003DD898[D_0024FF44], D_003DD898[D_0024FF44].field810);
        D_0024FF34 = a;
        D_0024FF3C = b;
        }
        D_0024FF38 = (int)D_003DD898[D_0024FF44].texture_data;
        if (func_145020()) {
            if (func_144F48(1, D_003DD898[D_0024FF44].key, D_003D7080, 0x6000, D_0024FF3C)) {
                D_003DD898[D_0024FF44].state = 6;
                D_003DD898[D_0024FF44].field814 = D_003DD898[D_0024FF44].field810;
                D_003DD898[D_0024FF44].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_003DD898[D_0024FF44].field810)
            D_003DD898[D_0024FF44].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_003DD898[D_0024FF44].field810)
            D_003DD898[D_0024FF44].state = 3;
        break;
    }
}
