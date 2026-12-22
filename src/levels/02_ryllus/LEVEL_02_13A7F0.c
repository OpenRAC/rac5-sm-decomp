/* RAC5 role
 * Symbol: func_13A7F0
 * Name: UpdateTextureStreaming
 * Kind: descriptive
 * Subsystem: Textures / Streaming
 * Confidence: high
 * Behavior: Advances the loading of one of six streamed textures by one step
 *   per call. Picks the first record with a pending request, starts to read
 *   its file in blocks of 0x6000 bytes, copies each finished block to its
 *   place and creates the texture after the last one. A new request during
 *   loading or a read error restarts or ends the transfer.
 * Evidence: func_139DC0 starts a read into the buffer D_0039F300,
 *   func_139E98 tells whether it is finished and func_139EB0 whether it
 *   failed. func_137DF0 and func_137EA8 return the size and the file position
 *   of an entry, and func_0AA5C8 is the copy of the BOOT function
 *   TEXMGR_LoadTextureFromMemory.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x13A7F0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x13A7F0 */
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

extern Record D_003A5B18[];
extern int D_0021C044;
extern unsigned int D_0021C034;
extern int D_0021C038;
extern int D_0021C03C;
extern char D_0039F300[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_13A750(unsigned int);
extern int func_13A718(unsigned int);
extern int func_139EB0(void);
extern int func_139E48(int);
extern int func_139EC8(int);
extern int func_139E98(void);
extern int func_139DC0(int, int, char *, unsigned int, int);
extern int func_137DF0(void *, int);
extern int func_137EA8(void *, int);
extern int func_0AA5C8(const unsigned char *, unsigned int, int, int, int, int *);

void func_13A7F0(void)
{
    unsigned int i;

    if (D_0021C044 < 0) {
        for (i = 0; i < 6; i++) {
            if (D_003A5B18[i].field810 == 0)
                continue;
            if (func_13A750(i) == 0)
                continue;
            if (func_13A718(i) != 0)
                continue;
            D_0021C044 = i;
            break;
        }
    }
    if (D_0021C044 < 0)
        return;

    switch (D_003A5B18[D_0021C044].state) {
    case 6:
        if (func_139EB0()) {
            D_003A5B18[D_0021C044].state = 7;
            func_139E48(1);
            func_139EC8(1);
            D_0021C044 = -1;
        } else if (D_003A5B18[D_0021C044].field810) {
            D_003A5B18[D_0021C044].state = D_003A5B18[D_0021C044].field814 == 0 ? 3 : 4;
            func_139E48(1);
        } else if (func_139E98()) {
            if (D_0021C034 > 0x6000) {

                memcpy((void *)D_0021C038, D_0039F300, 0x6000);
                D_0021C034 -= 0x6000;
                D_0021C038 += 0x6000;
                D_0021C03C += 0x6000;
                if (!func_139DC0(1, D_003A5B18[D_0021C044].key, D_0039F300,
                                 D_0021C034 > 0x6000 ? 0x6000 : D_0021C034, D_0021C03C)) {
                    D_003A5B18[D_0021C044].state = 7;
                    D_0021C044 = -1;
                }
            } else {
                int v;
                memcpy((void *)D_0021C038, D_0039F300, D_0021C034);
                D_003A5B18[D_0021C044].state = 5;
                D_0021C034 = 0;
                D_0021C038 = 0;
                D_0021C03C = 0;
                v = func_137DF0(&D_003A5B18[D_0021C044], D_003A5B18[D_0021C044].field814);
                func_0AA5C8(D_003A5B18[D_0021C044].texture_data, v, 0, 1, 1,
                            &D_003A5B18[D_0021C044].field820);
                D_0021C044 = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_137DF0(&D_003A5B18[D_0021C044], D_003A5B18[D_0021C044].field810);
        int b = func_137EA8(&D_003A5B18[D_0021C044], D_003A5B18[D_0021C044].field810);
        D_0021C034 = a;
        D_0021C03C = b;
        }
        D_0021C038 = (int)D_003A5B18[D_0021C044].texture_data;
        if (func_139E98()) {
            if (func_139DC0(1, D_003A5B18[D_0021C044].key, D_0039F300, 0x6000, D_0021C03C)) {
                D_003A5B18[D_0021C044].state = 6;
                D_003A5B18[D_0021C044].field814 = D_003A5B18[D_0021C044].field810;
                D_003A5B18[D_0021C044].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_003A5B18[D_0021C044].field810)
            D_003A5B18[D_0021C044].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_003A5B18[D_0021C044].field810)
            D_003A5B18[D_0021C044].state = 3;
        break;
    }
}
