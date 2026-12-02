/* USA LEVEL_01:0x0986D8. Build the draw-state upload lists for each flag combination. */
typedef unsigned int PacketQuadword __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } UploadVector;
typedef struct { float xyz[12]; } UploadMatrix;

typedef struct {
    unsigned int flags;
    const UploadMatrix *matrix;
    float vectors[4];
    unsigned char colour[4];
} DrawDefaults;

typedef struct {
    PacketQuadword **lists;
    char pad04[0x1708];
} DrawState;

extern DrawState D_0029C600[1];
extern const DrawDefaults D_00210A90;
extern const char D_002109C8[];
extern const UploadVector D_002109D8;
extern const UploadVector D_002109E8;
extern void *func_10F7A0(unsigned int bytes, int kind, const char *file, unsigned int line);
extern PacketQuadword *func_0A1A20(PacketQuadword *dst, int slot,
                                   const UploadMatrix *matrix, int close);
extern PacketQuadword *func_0A1968(PacketQuadword *dst, unsigned int slot,
                                   UploadVector *data, unsigned int count);

void func_0986D8(void)
{
    unsigned int size = 0x3C;
    unsigned int flags;
    unsigned int state;

    for (flags = 1; flags < 16; flags++) {
        unsigned int entry_size = (flags & 1) ? 0x74 : 4;
        if (flags & 6)
            entry_size += 0x40;
        if (flags & 8)
            entry_size += 0x40;
        size += entry_size;
    }

    for (state = 0; state < 1; state++) {
        PacketQuadword **lists = func_10F7A0(size, 0, D_002109C8, 0x516);
        PacketQuadword *dst = (PacketQuadword *)(lists + 16);

        for (flags = 1; flags < 16; flags++) {
            PacketQuadword *start = dst;
            UploadVector vector;

            if (flags & 1)
                dst = func_0A1A20(dst, 2, D_00210A90.matrix, 0);
            if (flags & 6) {
                vector = D_002109D8;
                if (flags & 2) {
                    vector.z = D_00210A90.vectors[0];
                    vector.w = D_00210A90.vectors[1];
                    vector.x = D_00210A90.vectors[2];
                    vector.y = D_00210A90.vectors[3];
                }
                dst = func_0A1968(dst, 20, &vector, 1);
            }
            if (flags & 8) {
                vector = D_002109E8;
                vector.x = D_00210A90.colour[0] * (1.0f / 256.0f);
                vector.y = D_00210A90.colour[1] * (1.0f / 256.0f);
                vector.z = D_00210A90.colour[2] * (1.0f / 256.0f);
                vector.w = D_00210A90.colour[3] * (1.0f / 256.0f);
                dst = func_0A1968(dst, 21, &vector, 1);
            }
            *dst++ = (PacketQuadword)0x60000000U;
            lists[flags - 1] = start;
        }
        D_0029C600[state].lists = lists;
    }
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 628 of 660 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Resolve the command-table data names and compare live packet pointers through allocation and matrix/vector append.
 */
