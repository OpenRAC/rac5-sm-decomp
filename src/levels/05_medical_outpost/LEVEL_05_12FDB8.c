/* RAC5 role
 * Symbol: func_12FDB8
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_12F388 starts a read into the buffer D_00373CC0,
 *   func_12F460 tells whether it is finished and func_12F478 whether it
 *   failed. func_12D3B8 and func_12D470 return the size and the file position
 *   of an entry, and func_0A2278 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x12FDB8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x12FDB8 */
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

extern Record D_0037A4D8[];
extern int D_001F6104;
extern unsigned int D_001F60F4;
extern int D_001F60F8;
extern int D_001F60FC;
extern char D_00373CC0[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_12FD18(unsigned int);
extern int func_12FCE0(unsigned int);
extern int func_12F478(void);
extern int func_12F410(int);
extern int func_12F490(int);
extern int func_12F460(void);
extern int func_12F388(int, int, char *, unsigned int, int);
extern int func_12D3B8(void *, int);
extern int func_12D470(void *, int);
extern int func_0A2278(const unsigned char *, unsigned int, int, int, int, int *);

void func_12FDB8(void)
{
    unsigned int i;

    if (D_001F6104 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_0037A4D8[i].field810 == 0)
                continue;
            if (func_12FD18(i) == 0)
                continue;
            if (func_12FCE0(i) != 0)
                continue;
            D_001F6104 = i;
            break;
        }
    }
    if (D_001F6104 < 0)
        return;

    switch (D_0037A4D8[D_001F6104].state) {
    case 6:
        if (func_12F478()) {
            D_0037A4D8[D_001F6104].state = 7;
            func_12F410(1);
            func_12F490(1);
            D_001F6104 = -1;
        } else if (D_0037A4D8[D_001F6104].field810) {
            D_0037A4D8[D_001F6104].state = D_0037A4D8[D_001F6104].field814 == 0 ? 3 : 4;
            func_12F410(1);
        } else if (func_12F460()) {
            if (D_001F60F4 > 0x6000) {

                memcpy((void *)D_001F60F8, D_00373CC0, 0x6000);
                D_001F60F4 -= 0x6000;
                D_001F60F8 += 0x6000;
                D_001F60FC += 0x6000;
                if (!func_12F388(1, D_0037A4D8[D_001F6104].key, D_00373CC0,
                                 D_001F60F4 > 0x6000 ? 0x6000 : D_001F60F4, D_001F60FC)) {
                    D_0037A4D8[D_001F6104].state = 7;
                    D_001F6104 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001F60F8, D_00373CC0, D_001F60F4);
                D_0037A4D8[D_001F6104].state = 5;
                D_001F60F4 = 0;
                D_001F60F8 = 0;
                D_001F60FC = 0;
                v = func_12D3B8(&D_0037A4D8[D_001F6104], D_0037A4D8[D_001F6104].field814);
                func_0A2278(D_0037A4D8[D_001F6104].texture_data, v, 0, 1, 1,
                            &D_0037A4D8[D_001F6104].field820);
                D_001F6104 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_12D3B8(&D_0037A4D8[D_001F6104], D_0037A4D8[D_001F6104].field810);
        int b = func_12D470(&D_0037A4D8[D_001F6104], D_0037A4D8[D_001F6104].field810);
        D_001F60F4 = a;
        D_001F60FC = b;
        }
        D_001F60F8 = (int)D_0037A4D8[D_001F6104].texture_data;
        if (func_12F460()) {
            if (func_12F388(1, D_0037A4D8[D_001F6104].key, D_00373CC0, 0x6000, D_001F60FC)) {
                D_0037A4D8[D_001F6104].state = 6;
                D_0037A4D8[D_001F6104].field814 = D_0037A4D8[D_001F6104].field810;
                D_0037A4D8[D_001F6104].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_0037A4D8[D_001F6104].field810)
            D_0037A4D8[D_001F6104].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_0037A4D8[D_001F6104].field810)
            D_0037A4D8[D_001F6104].state = 3;
        break;
    }
}
