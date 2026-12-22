/* RAC5 role
 * Symbol: func_10B910
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_10AEE0 starts a read into the buffer D_002DD8E0,
 *   func_10AFB8 tells whether it is finished and func_10AFD0 whether it
 *   failed. func_108F10 and func_108FC8 return the size and the file position
 *   of an entry, and func_0922C8 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10B910; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x10B910 */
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

extern Record D_002E40F8[];
extern int D_00166064;
extern unsigned int D_00166054;
extern int D_00166058;
extern int D_0016605C;
extern char D_002DD8E0[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_10B870(unsigned int);
extern int func_10B838(unsigned int);
extern int func_10AFD0(void);
extern int func_10AF68(int);
extern int func_10AFE8(int);
extern int func_10AFB8(void);
extern int func_10AEE0(int, int, char *, unsigned int, int);
extern int func_108F10(void *, int);
extern int func_108FC8(void *, int);
extern int func_0922C8(const unsigned char *, unsigned int, int, int, int, int *);

void func_10B910(void)
{
    unsigned int i;

    if (D_00166064 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_002E40F8[i].field810 == 0)
                continue;
            if (func_10B870(i) == 0)
                continue;
            if (func_10B838(i) != 0)
                continue;
            D_00166064 = i;
            break;
        }
    }
    if (D_00166064 < 0)
        return;

    switch (D_002E40F8[D_00166064].state) {
    case 6:
        if (func_10AFD0()) {
            D_002E40F8[D_00166064].state = 7;
            func_10AF68(1);
            func_10AFE8(1);
            D_00166064 = -1;
        } else if (D_002E40F8[D_00166064].field810) {
            D_002E40F8[D_00166064].state = D_002E40F8[D_00166064].field814 == 0 ? 3 : 4;
            func_10AF68(1);
        } else if (func_10AFB8()) {
            if (D_00166054 > 0x6000) {

                memcpy((void *)D_00166058, D_002DD8E0, 0x6000);
                D_00166054 -= 0x6000;
                D_00166058 += 0x6000;
                D_0016605C += 0x6000;
                if (!func_10AEE0(1, D_002E40F8[D_00166064].key, D_002DD8E0,
                                 D_00166054 > 0x6000 ? 0x6000 : D_00166054, D_0016605C)) {
                    D_002E40F8[D_00166064].state = 7;
                    D_00166064 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_00166058, D_002DD8E0, D_00166054);
                D_002E40F8[D_00166064].state = 5;
                D_00166054 = 0;
                D_00166058 = 0;
                D_0016605C = 0;
                v = func_108F10(&D_002E40F8[D_00166064], D_002E40F8[D_00166064].field814);
                func_0922C8(D_002E40F8[D_00166064].texture_data, v, 0, 1, 1,
                            &D_002E40F8[D_00166064].field820);
                D_00166064 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_108F10(&D_002E40F8[D_00166064], D_002E40F8[D_00166064].field810);
        int b = func_108FC8(&D_002E40F8[D_00166064], D_002E40F8[D_00166064].field810);
        D_00166054 = a;
        D_0016605C = b;
        }
        D_00166058 = (int)D_002E40F8[D_00166064].texture_data;
        if (func_10AFB8()) {
            if (func_10AEE0(1, D_002E40F8[D_00166064].key, D_002DD8E0, 0x6000, D_0016605C)) {
                D_002E40F8[D_00166064].state = 6;
                D_002E40F8[D_00166064].field814 = D_002E40F8[D_00166064].field810;
                D_002E40F8[D_00166064].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_002E40F8[D_00166064].field810)
            D_002E40F8[D_00166064].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_002E40F8[D_00166064].field810)
            D_002E40F8[D_00166064].state = 3;
        break;
    }
}
