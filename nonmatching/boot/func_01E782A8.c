/* USA boot at 0x01E782A8. Isolated pinned/pinned link emitted 624 bytes for a 660-byte
 * retail body. 150 word positions differ, starting at +0x0.
 * Find a measured constant TImode route for the register-built return tag and recover the
 * distinct stack lifetimes in the sizing and packet passes.
 */

/* Build draw-state upload lists indexed by the enabled state bits. */

typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char unknown[4];
    const void *identity;
    float view_z, view_w, view_x, view_y;
    unsigned char ambient[4];
} DrawDefaults;

typedef struct {
    void *lists;
    unsigned char next_bank[0x1708];
} DrawBank;

extern const char D_01F1E7C8[];
extern const Vec4 D_01F1E7D8, D_01F1E7E8;
extern const DrawDefaults D_01F1E890;
extern DrawBank D_01F69558[];
extern void *MEM_malloc__FUi12MEMAssetTypePcUi(unsigned int, int, const char *, unsigned int);
extern Quadword *SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b(
    Quadword *, int, const void *, int);
extern Quadword *SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(
    Quadword *, unsigned int, Vec4 *, unsigned int);

void func_01E782A8(void)
{
    int state;
    int bank = 0;
    unsigned int bytes = 60;

    for (state = 1; state < 16; state++) {
        unsigned int words = (state & 1) ? 116 : 4;
        if (state & 6)
            words += 64;
        if (state & 8)
            words += 64;
        bytes += words;
    }

    do {
        Quadword **lists = MEM_malloc__FUi12MEMAssetTypePcUi(bytes, 0, D_01F1E7C8, 0x516);
        Quadword *packet = (Quadword *)(lists + 16);
        for (state = 1; state < 16; state++) {
            Quadword *begin = packet;
            if (state & 1)
                packet = SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b(
                    packet, 2, D_01F1E890.identity, 0);
            if (state & 6) {
                Vec4 vector = D_01F1E7D8;
                if (state & 2) {
                    vector.z = D_01F1E890.view_z;
                    vector.w = D_01F1E890.view_w;
                    vector.x = D_01F1E890.view_x;
                    vector.y = D_01F1E890.view_y;
                }
                packet = SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(packet, 20, &vector, 1);
            }
            if (state & 8) {
                Vec4 vector = D_01F1E7E8;
                vector.x = D_01F1E890.ambient[0] * (1.0f / 256);
                vector.y = D_01F1E890.ambient[1] * (1.0f / 256);
                vector.z = D_01F1E890.ambient[2] * (1.0f / 256);
                vector.w = D_01F1E890.ambient[3] * (1.0f / 256);
                packet = SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(packet, 21, &vector, 1);
            }
            *packet++ = (Quadword)0x60000000U;
            lists[state - 1] = begin;
        }
        D_01F69558[bank].lists = lists;
        bank++;
    } while (bank == 0);
}
