/* RAC5 role
 * Symbol: func_134440
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_133A10 starts a read into the buffer D_00387E00,
 *   func_133AE8 tells whether it is finished and func_133B00 whether it
 *   failed. func_131A40 and func_131AF8 return the size and the file position
 *   of an entry, and func_0A3CB8 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x134440; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x134440 */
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

extern Record D_0038E618[];
extern int D_00207084;
extern unsigned int D_00207074;
extern int D_00207078;
extern int D_0020707C;
extern char D_00387E00[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_1343A0(unsigned int);
extern int func_134368(unsigned int);
extern int func_133B00(void);
extern int func_133A98(int);
extern int func_133B18(int);
extern int func_133AE8(void);
extern int func_133A10(int, int, char *, unsigned int, int);
extern int func_131A40(void *, int);
extern int func_131AF8(void *, int);
extern int func_0A3CB8(const unsigned char *, unsigned int, int, int, int, int *);

void func_134440(void)
{
    unsigned int i;

    if (D_00207084 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_0038E618[i].field810 == 0)
                continue;
            if (func_1343A0(i) == 0)
                continue;
            if (func_134368(i) != 0)
                continue;
            D_00207084 = i;
            break;
        }
    }
    if (D_00207084 < 0)
        return;

    switch (D_0038E618[D_00207084].state) {
    case 6:
        if (func_133B00()) {
            D_0038E618[D_00207084].state = 7;
            func_133A98(1);
            func_133B18(1);
            D_00207084 = -1;
        } else if (D_0038E618[D_00207084].field810) {
            D_0038E618[D_00207084].state = D_0038E618[D_00207084].field814 == 0 ? 3 : 4;
            func_133A98(1);
        } else if (func_133AE8()) {
            if (D_00207074 > 0x6000) {

                memcpy((void *)D_00207078, D_00387E00, 0x6000);
                D_00207074 -= 0x6000;
                D_00207078 += 0x6000;
                D_0020707C += 0x6000;
                if (!func_133A10(1, D_0038E618[D_00207084].key, D_00387E00,
                                 D_00207074 > 0x6000 ? 0x6000 : D_00207074, D_0020707C)) {
                    D_0038E618[D_00207084].state = 7;
                    D_00207084 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_00207078, D_00387E00, D_00207074);
                D_0038E618[D_00207084].state = 5;
                D_00207074 = 0;
                D_00207078 = 0;
                D_0020707C = 0;
                v = func_131A40(&D_0038E618[D_00207084], D_0038E618[D_00207084].field814);
                func_0A3CB8(D_0038E618[D_00207084].texture_data, v, 0, 1, 1,
                            &D_0038E618[D_00207084].field820);
                D_00207084 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_131A40(&D_0038E618[D_00207084], D_0038E618[D_00207084].field810);
        int b = func_131AF8(&D_0038E618[D_00207084], D_0038E618[D_00207084].field810);
        D_00207074 = a;
        D_0020707C = b;
        }
        D_00207078 = (int)D_0038E618[D_00207084].texture_data;
        if (func_133AE8()) {
            if (func_133A10(1, D_0038E618[D_00207084].key, D_00387E00, 0x6000, D_0020707C)) {
                D_0038E618[D_00207084].state = 6;
                D_0038E618[D_00207084].field814 = D_0038E618[D_00207084].field810;
                D_0038E618[D_00207084].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_0038E618[D_00207084].field810)
            D_0038E618[D_00207084].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_0038E618[D_00207084].field810)
            D_0038E618[D_00207084].state = 3;
        break;
    }
}
