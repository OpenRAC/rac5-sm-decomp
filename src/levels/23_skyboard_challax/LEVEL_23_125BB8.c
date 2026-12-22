/* RAC5 role
 * Symbol: func_125BB8
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_125188 starts a read into the buffer D_00359340,
 *   func_125260 tells whether it is finished and func_125278 whether it
 *   failed. func_1231B8 and func_123270 return the size and the file position
 *   of an entry, and func_09A9F8 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x125BB8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x125BB8 */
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

extern Record D_0035FB58[];
extern int D_001DA484;
extern unsigned int D_001DA474;
extern int D_001DA478;
extern int D_001DA47C;
extern char D_00359340[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_125B18(unsigned int);
extern int func_125AE0(unsigned int);
extern int func_125278(void);
extern int func_125210(int);
extern int func_125290(int);
extern int func_125260(void);
extern int func_125188(int, int, char *, unsigned int, int);
extern int func_1231B8(void *, int);
extern int func_123270(void *, int);
extern int func_09A9F8(const unsigned char *, unsigned int, int, int, int, int *);

void func_125BB8(void)
{
    unsigned int i;

    if (D_001DA484 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_0035FB58[i].field810 == 0)
                continue;
            if (func_125B18(i) == 0)
                continue;
            if (func_125AE0(i) != 0)
                continue;
            D_001DA484 = i;
            break;
        }
    }
    if (D_001DA484 < 0)
        return;

    switch (D_0035FB58[D_001DA484].state) {
    case 6:
        if (func_125278()) {
            D_0035FB58[D_001DA484].state = 7;
            func_125210(1);
            func_125290(1);
            D_001DA484 = -1;
        } else if (D_0035FB58[D_001DA484].field810) {
            D_0035FB58[D_001DA484].state = D_0035FB58[D_001DA484].field814 == 0 ? 3 : 4;
            func_125210(1);
        } else if (func_125260()) {
            if (D_001DA474 > 0x6000) {

                memcpy((void *)D_001DA478, D_00359340, 0x6000);
                D_001DA474 -= 0x6000;
                D_001DA478 += 0x6000;
                D_001DA47C += 0x6000;
                if (!func_125188(1, D_0035FB58[D_001DA484].key, D_00359340,
                                 D_001DA474 > 0x6000 ? 0x6000 : D_001DA474, D_001DA47C)) {
                    D_0035FB58[D_001DA484].state = 7;
                    D_001DA484 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_001DA478, D_00359340, D_001DA474);
                D_0035FB58[D_001DA484].state = 5;
                D_001DA474 = 0;
                D_001DA478 = 0;
                D_001DA47C = 0;
                v = func_1231B8(&D_0035FB58[D_001DA484], D_0035FB58[D_001DA484].field814);
                func_09A9F8(D_0035FB58[D_001DA484].texture_data, v, 0, 1, 1,
                            &D_0035FB58[D_001DA484].field820);
                D_001DA484 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_1231B8(&D_0035FB58[D_001DA484], D_0035FB58[D_001DA484].field810);
        int b = func_123270(&D_0035FB58[D_001DA484], D_0035FB58[D_001DA484].field810);
        D_001DA474 = a;
        D_001DA47C = b;
        }
        D_001DA478 = (int)D_0035FB58[D_001DA484].texture_data;
        if (func_125260()) {
            if (func_125188(1, D_0035FB58[D_001DA484].key, D_00359340, 0x6000, D_001DA47C)) {
                D_0035FB58[D_001DA484].state = 6;
                D_0035FB58[D_001DA484].field814 = D_0035FB58[D_001DA484].field810;
                D_0035FB58[D_001DA484].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_0035FB58[D_001DA484].field810)
            D_0035FB58[D_001DA484].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_0035FB58[D_001DA484].field810)
            D_0035FB58[D_001DA484].state = 3;
        break;
    }
}
