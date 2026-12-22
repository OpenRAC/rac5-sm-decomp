/* RAC5 role
 * Symbol: func_12D3D8
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_12C9A8 starts a read into the buffer D_0036F580,
 *   func_12CA80 tells whether it is finished and func_12CA98 whether it
 *   failed. func_12A9D8 and func_12AA90 return the size and the file position
 *   of an entry, and func_0A0F68 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x12D3D8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x12D3D8 */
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

extern Record D_00375D98[];
extern int D_001F0B84;
extern unsigned int D_001F0B74;
extern int D_001F0B78;
extern int D_001F0B7C;
extern char D_0036F580[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_12D338(unsigned int);
extern int func_12D300(unsigned int);
extern int func_12CA98(void);
extern int func_12CA30(int);
extern int func_12CAB0(int);
extern int func_12CA80(void);
extern int func_12C9A8(int, int, char *, unsigned int, int);
extern int func_12A9D8(void *, int);
extern int func_12AA90(void *, int);
extern int func_0A0F68(const unsigned char *, unsigned int, int, int, int, int *);

void func_12D3D8(void)
{
    unsigned int i;

    if (D_001F0B84 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_00375D98[i].field810 == 0)
                continue;
            if (func_12D338(i) == 0)
                continue;
            if (func_12D300(i) != 0)
                continue;
            D_001F0B84 = i;
            break;
        }
    }
    if (D_001F0B84 < 0)
        return;

    switch (D_00375D98[D_001F0B84].state) {
    case 6:
        if (func_12CA98()) {
            D_00375D98[D_001F0B84].state = 7;
            func_12CA30(1);
            func_12CAB0(1);
            D_001F0B84 = -1;
        } else if (D_00375D98[D_001F0B84].field810) {
            D_00375D98[D_001F0B84].state = D_00375D98[D_001F0B84].field814 == 0 ? 3 : 4;
            func_12CA30(1);
        } else if (func_12CA80()) {
            if (D_001F0B74 > 0x6000) {

                memcpy((void *)D_001F0B78, D_0036F580, 0x6000);
                D_001F0B74 -= 0x6000;
                D_001F0B78 += 0x6000;
                D_001F0B7C += 0x6000;
                if (!func_12C9A8(1, D_00375D98[D_001F0B84].key, D_0036F580,
                                 D_001F0B74 > 0x6000 ? 0x6000 : D_001F0B74, D_001F0B7C)) {
                    D_00375D98[D_001F0B84].state = 7;
                    D_001F0B84 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001F0B78, D_0036F580, D_001F0B74);
                D_00375D98[D_001F0B84].state = 5;
                D_001F0B74 = 0;
                D_001F0B78 = 0;
                D_001F0B7C = 0;
                v = func_12A9D8(&D_00375D98[D_001F0B84], D_00375D98[D_001F0B84].field814);
                func_0A0F68(D_00375D98[D_001F0B84].texture_data, v, 0, 1, 1,
                            &D_00375D98[D_001F0B84].field820);
                D_001F0B84 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_12A9D8(&D_00375D98[D_001F0B84], D_00375D98[D_001F0B84].field810);
        int b = func_12AA90(&D_00375D98[D_001F0B84], D_00375D98[D_001F0B84].field810);
        D_001F0B74 = a;
        D_001F0B7C = b;
        }
        D_001F0B78 = (int)D_00375D98[D_001F0B84].texture_data;
        if (func_12CA80()) {
            if (func_12C9A8(1, D_00375D98[D_001F0B84].key, D_0036F580, 0x6000, D_001F0B7C)) {
                D_00375D98[D_001F0B84].state = 6;
                D_00375D98[D_001F0B84].field814 = D_00375D98[D_001F0B84].field810;
                D_00375D98[D_001F0B84].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_00375D98[D_001F0B84].field810)
            D_00375D98[D_001F0B84].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_00375D98[D_001F0B84].field810)
            D_00375D98[D_001F0B84].state = 3;
        break;
    }
}
