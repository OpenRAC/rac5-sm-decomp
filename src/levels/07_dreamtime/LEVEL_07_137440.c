/* RAC5 role
 * Symbol: func_137440
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_136A10 starts a read into the buffer D_0039D700,
 *   func_136AE8 tells whether it is finished and func_136B00 whether it
 *   failed. func_134A40 and func_134AF8 return the size and the file position
 *   of an entry, and func_0A5CB8 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x137440; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x137440 */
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

extern Record D_003A3F18[];
extern int D_0021B384;
extern unsigned int D_0021B374;
extern int D_0021B378;
extern int D_0021B37C;
extern char D_0039D700[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_1373A0(unsigned int);
extern int func_137368(unsigned int);
extern int func_136B00(void);
extern int func_136A98(int);
extern int func_136B18(int);
extern int func_136AE8(void);
extern int func_136A10(int, int, char *, unsigned int, int);
extern int func_134A40(void *, int);
extern int func_134AF8(void *, int);
extern int func_0A5CB8(const unsigned char *, unsigned int, int, int, int, int *);

void func_137440(void)
{
    unsigned int i;

    if (D_0021B384 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_003A3F18[i].field810 == 0)
                continue;
            if (func_1373A0(i) == 0)
                continue;
            if (func_137368(i) != 0)
                continue;
            D_0021B384 = i;
            break;
        }
    }
    if (D_0021B384 < 0)
        return;

    switch (D_003A3F18[D_0021B384].state) {
    case 6:
        if (func_136B00()) {
            D_003A3F18[D_0021B384].state = 7;
            func_136A98(1);
            func_136B18(1);
            D_0021B384 = -1;
        } else if (D_003A3F18[D_0021B384].field810) {
            D_003A3F18[D_0021B384].state = D_003A3F18[D_0021B384].field814 == 0 ? 3 : 4;
            func_136A98(1);
        } else if (func_136AE8()) {
            if (D_0021B374 > 0x6000) {

                memcpy((void *)D_0021B378, D_0039D700, 0x6000);
                D_0021B374 -= 0x6000;
                D_0021B378 += 0x6000;
                D_0021B37C += 0x6000;
                if (!func_136A10(1, D_003A3F18[D_0021B384].key, D_0039D700,
                                 D_0021B374 > 0x6000 ? 0x6000 : D_0021B374, D_0021B37C)) {
                    D_003A3F18[D_0021B384].state = 7;
                    D_0021B384 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_0021B378, D_0039D700, D_0021B374);
                D_003A3F18[D_0021B384].state = 5;
                D_0021B374 = 0;
                D_0021B378 = 0;
                D_0021B37C = 0;
                v = func_134A40(&D_003A3F18[D_0021B384], D_003A3F18[D_0021B384].field814);
                func_0A5CB8(D_003A3F18[D_0021B384].texture_data, v, 0, 1, 1,
                            &D_003A3F18[D_0021B384].field820);
                D_0021B384 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_134A40(&D_003A3F18[D_0021B384], D_003A3F18[D_0021B384].field810);
        int b = func_134AF8(&D_003A3F18[D_0021B384], D_003A3F18[D_0021B384].field810);
        D_0021B374 = a;
        D_0021B37C = b;
        }
        D_0021B378 = (int)D_003A3F18[D_0021B384].texture_data;
        if (func_136AE8()) {
            if (func_136A10(1, D_003A3F18[D_0021B384].key, D_0039D700, 0x6000, D_0021B37C)) {
                D_003A3F18[D_0021B384].state = 6;
                D_003A3F18[D_0021B384].field814 = D_003A3F18[D_0021B384].field810;
                D_003A3F18[D_0021B384].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_003A3F18[D_0021B384].field810)
            D_003A3F18[D_0021B384].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_003A3F18[D_0021B384].field810)
            D_003A3F18[D_0021B384].state = 3;
        break;
    }
}
