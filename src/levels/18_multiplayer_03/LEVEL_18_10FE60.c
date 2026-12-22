/* RAC5 role
 * Symbol: func_10FE60
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_10F430 starts a read into the buffer D_002D6020,
 *   func_10F508 tells whether it is finished and func_10F520 whether it
 *   failed. func_10D570 and func_10D628 return the size and the file position
 *   of an entry, and func_091E38 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x10FE60; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x10FE60 */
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

extern Record D_002DC838[];
extern int D_001B6014;
extern unsigned int D_001B6004;
extern int D_001B6008;
extern int D_001B600C;
extern char D_002D6020[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_10FDC0(unsigned int);
extern int func_10FD88(unsigned int);
extern int func_10F520(void);
extern int func_10F4B8(int);
extern int func_10F538(int);
extern int func_10F508(void);
extern int func_10F430(int, int, char *, unsigned int, int);
extern int func_10D570(void *, int);
extern int func_10D628(void *, int);
extern int func_091E38(const unsigned char *, unsigned int, int, int, int, int *);

void func_10FE60(void)
{
    unsigned int i;

    if (D_001B6014 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_002DC838[i].field810 == 0)
                continue;
            if (func_10FDC0(i) == 0)
                continue;
            if (func_10FD88(i) != 0)
                continue;
            D_001B6014 = i;
            break;
        }
    }
    if (D_001B6014 < 0)
        return;

    switch (D_002DC838[D_001B6014].state) {
    case 6:
        if (func_10F520()) {
            D_002DC838[D_001B6014].state = 7;
            func_10F4B8(1);
            func_10F538(1);
            D_001B6014 = -1;
        } else if (D_002DC838[D_001B6014].field810) {
            D_002DC838[D_001B6014].state = D_002DC838[D_001B6014].field814 == 0 ? 3 : 4;
            func_10F4B8(1);
        } else if (func_10F508()) {
            if (D_001B6004 > 0x6000) {

                memcpy((void *)D_001B6008, D_002D6020, 0x6000);
                D_001B6004 -= 0x6000;
                D_001B6008 += 0x6000;
                D_001B600C += 0x6000;
                if (!func_10F430(1, D_002DC838[D_001B6014].key, D_002D6020,
                                 D_001B6004 > 0x6000 ? 0x6000 : D_001B6004, D_001B600C)) {
                    D_002DC838[D_001B6014].state = 7;
                    D_001B6014 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001B6008, D_002D6020, D_001B6004);
                D_002DC838[D_001B6014].state = 5;
                D_001B6004 = 0;
                D_001B6008 = 0;
                D_001B600C = 0;
                v = func_10D570(&D_002DC838[D_001B6014], D_002DC838[D_001B6014].field814);
                func_091E38(D_002DC838[D_001B6014].texture_data, v, 0, 1, 1,
                            &D_002DC838[D_001B6014].field820);
                D_001B6014 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_10D570(&D_002DC838[D_001B6014], D_002DC838[D_001B6014].field810);
        int b = func_10D628(&D_002DC838[D_001B6014], D_002DC838[D_001B6014].field810);
        D_001B6004 = a;
        D_001B600C = b;
        }
        D_001B6008 = (int)D_002DC838[D_001B6014].texture_data;
        if (func_10F508()) {
            if (func_10F430(1, D_002DC838[D_001B6014].key, D_002D6020, 0x6000, D_001B600C)) {
                D_002DC838[D_001B6014].state = 6;
                D_002DC838[D_001B6014].field814 = D_002DC838[D_001B6014].field810;
                D_002DC838[D_001B6014].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_002DC838[D_001B6014].field810)
            D_002DC838[D_001B6014].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_002DC838[D_001B6014].field810)
            D_002DC838[D_001B6014].state = 3;
        break;
    }
}
