/* RAC5 role
 * Symbol: func_12AB10
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_12A0E0 starts a read into the buffer D_00374B80,
 *   func_12A1B8 tells whether it is finished and func_12A1D0 whether it
 *   failed. func_128110 and func_1281C8 return the size and the file position
 *   of an entry, and func_09E488 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x12AB10; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x12AB10 */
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

extern Record D_0037B398[];
extern int D_001F5C84;
extern unsigned int D_001F5C74;
extern int D_001F5C78;
extern int D_001F5C7C;
extern char D_00374B80[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_12AA70(unsigned int);
extern int func_12AA38(unsigned int);
extern int func_12A1D0(void);
extern int func_12A168(int);
extern int func_12A1E8(int);
extern int func_12A1B8(void);
extern int func_12A0E0(int, int, char *, unsigned int, int);
extern int func_128110(void *, int);
extern int func_1281C8(void *, int);
extern int func_09E488(const unsigned char *, unsigned int, int, int, int, int *);

void func_12AB10(void)
{
    unsigned int i;

    if (D_001F5C84 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_0037B398[i].field810 == 0)
                continue;
            if (func_12AA70(i) == 0)
                continue;
            if (func_12AA38(i) != 0)
                continue;
            D_001F5C84 = i;
            break;
        }
    }
    if (D_001F5C84 < 0)
        return;

    switch (D_0037B398[D_001F5C84].state) {
    case 6:
        if (func_12A1D0()) {
            D_0037B398[D_001F5C84].state = 7;
            func_12A168(1);
            func_12A1E8(1);
            D_001F5C84 = -1;
        } else if (D_0037B398[D_001F5C84].field810) {
            D_0037B398[D_001F5C84].state = D_0037B398[D_001F5C84].field814 == 0 ? 3 : 4;
            func_12A168(1);
        } else if (func_12A1B8()) {
            if (D_001F5C74 > 0x6000) {

                memcpy((void *)D_001F5C78, D_00374B80, 0x6000);
                D_001F5C74 -= 0x6000;
                D_001F5C78 += 0x6000;
                D_001F5C7C += 0x6000;
                if (!func_12A0E0(1, D_0037B398[D_001F5C84].key, D_00374B80,
                                 D_001F5C74 > 0x6000 ? 0x6000 : D_001F5C74, D_001F5C7C)) {
                    D_0037B398[D_001F5C84].state = 7;
                    D_001F5C84 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001F5C78, D_00374B80, D_001F5C74);
                D_0037B398[D_001F5C84].state = 5;
                D_001F5C74 = 0;
                D_001F5C78 = 0;
                D_001F5C7C = 0;
                v = func_128110(&D_0037B398[D_001F5C84], D_0037B398[D_001F5C84].field814);
                func_09E488(D_0037B398[D_001F5C84].texture_data, v, 0, 1, 1,
                            &D_0037B398[D_001F5C84].field820);
                D_001F5C84 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_128110(&D_0037B398[D_001F5C84], D_0037B398[D_001F5C84].field810);
        int b = func_1281C8(&D_0037B398[D_001F5C84], D_0037B398[D_001F5C84].field810);
        D_001F5C74 = a;
        D_001F5C7C = b;
        }
        D_001F5C78 = (int)D_0037B398[D_001F5C84].texture_data;
        if (func_12A1B8()) {
            if (func_12A0E0(1, D_0037B398[D_001F5C84].key, D_00374B80, 0x6000, D_001F5C7C)) {
                D_0037B398[D_001F5C84].state = 6;
                D_0037B398[D_001F5C84].field814 = D_0037B398[D_001F5C84].field810;
                D_0037B398[D_001F5C84].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_0037B398[D_001F5C84].field810)
            D_0037B398[D_001F5C84].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_0037B398[D_001F5C84].field810)
            D_0037B398[D_001F5C84].state = 3;
        break;
    }
}
