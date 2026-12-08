/*
 * USA FRONTEND.REL:0x021D18, 964 bytes. A targeted local link reproduced
 * 964/964 body bytes and the 28-byte jump table at 0x109DE0 with pinned and
 * the GNU EE assembler at -O2 -G0 -fno-builtin.
 * The focused replay reproduced all 21 USA modules with unpinned tools. No
 * matching credit. Reopen for pinned qualification and review of applicable
 * placements.
 */
/* FRONTEND:0x021D18, 964 bytes. Per-frame state machine over the 0x824-byte stream records: picks the first usable record when none is selected, then advances its state (queued streaming copies in 0x6000-byte chunks, state 6 handling, closing the selection when done). */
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

extern Record D_001EC1E8[];
extern int D_0003284C;
extern unsigned int D_0003283C;
extern int D_00032840;
extern int D_00032844;
extern char D_001E59D0[];

extern void *memcpy(void *, const void *, unsigned int);
extern int func_021C78(unsigned int);
extern int func_021C40(unsigned int);
extern int func_0214A0(void);
extern int func_021438(int);
extern int func_0214B8(int);
extern int func_021488(void);
extern int func_0213B0(int, int, char *, unsigned int, int);
extern int func_01F208(void *, int);
extern int func_01F2C0(void *, int);
extern int func_008AC0(const unsigned char *, unsigned int, int, int, int, int *);

void func_021D18(void)
{
    unsigned int i;

    if (D_0003284C < 0) {
        for (i = 0; i < 6; i++) {
            if (D_001EC1E8[i].field810 == 0)
                continue;
            if (func_021C78(i) == 0)
                continue;
            if (func_021C40(i) != 0)
                continue;
            D_0003284C = i;
            break;
        }
    }
    if (D_0003284C < 0)
        return;

    switch (D_001EC1E8[D_0003284C].state) {
    case 6:
        if (func_0214A0()) {
            D_001EC1E8[D_0003284C].state = 7;
            func_021438(1);
            func_0214B8(1);
            D_0003284C = -1;
        } else if (D_001EC1E8[D_0003284C].field810) {
            D_001EC1E8[D_0003284C].state = D_001EC1E8[D_0003284C].field814 == 0 ? 3 : 4;
            func_021438(1);
        } else if (func_021488()) {
            if (D_0003283C > 0x6000) {

                memcpy((void *)D_00032840, D_001E59D0, 0x6000);
                D_0003283C -= 0x6000;
                D_00032840 += 0x6000;
                D_00032844 += 0x6000;
                if (!func_0213B0(1, D_001EC1E8[D_0003284C].key, D_001E59D0,
                                 D_0003283C > 0x6000 ? 0x6000 : D_0003283C, D_00032844)) {
                    D_001EC1E8[D_0003284C].state = 7;
                    D_0003284C = -1;
                }
            } else {
                int v;
                memcpy((void *)D_00032840, D_001E59D0, D_0003283C);
                D_001EC1E8[D_0003284C].state = 5;
                D_0003283C = 0;
                D_00032840 = 0;
                D_00032844 = 0;
                v = func_01F208(&D_001EC1E8[D_0003284C], D_001EC1E8[D_0003284C].field814);
                func_008AC0(D_001EC1E8[D_0003284C].texture_data, v, 0, 1, 1,
                            &D_001EC1E8[D_0003284C].field820);
                D_0003284C = -1;
            }
        }
        break;
    case 3:
    case 4:
        {
        int a = func_01F208(&D_001EC1E8[D_0003284C], D_001EC1E8[D_0003284C].field810);
        int b = func_01F2C0(&D_001EC1E8[D_0003284C], D_001EC1E8[D_0003284C].field810);
        D_0003283C = a;
        D_00032844 = b;
        }
        D_00032840 = (int)D_001EC1E8[D_0003284C].texture_data;
        if (func_021488()) {
            if (func_0213B0(1, D_001EC1E8[D_0003284C].key, D_001E59D0, 0x6000, D_00032844)) {
                D_001EC1E8[D_0003284C].state = 6;
                D_001EC1E8[D_0003284C].field814 = D_001EC1E8[D_0003284C].field810;
                D_001EC1E8[D_0003284C].field810 = 0;
            }
        }
        break;
    case 5:
        if (D_001EC1E8[D_0003284C].field810)
            D_001EC1E8[D_0003284C].state = 4;
        break;
    case 7:
        break;
    case 1:
        if (D_001EC1E8[D_0003284C].field810)
            D_001EC1E8[D_0003284C].state = 3;
        break;
    }
}
