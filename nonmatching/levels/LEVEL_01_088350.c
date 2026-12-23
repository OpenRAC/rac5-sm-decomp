/* RAC5 role
 * Symbol: func_088350
 * Name: DrawMeshDetail
 * Kind: descriptive
 * Subsystem: Graphics / Mesh drawing
 * Confidence: high
 * Behavior: Draws one level of detail of a mesh through the current display
 *   list. It sets the blend state, uploads the scale, updates the matrices
 *   and selects one of three microprograms, then takes the command list of
 *   the requested detail or of the next coarser one before it. The commands
 *   upload a matrix with the reciprocal lengths of its rows, select and set
 *   a material, choose a mask bit, link a geometry packet unless its mask
 *   bit is skipped, or end the list.
 * Evidence: db_dlist and g_cntTag are the named display list and tag,
 *   func_0A1748 queues a matrix, func_0941B0 sets a material, func_0A1D08
 *   selects the microprogram, and callers pass a model mesh with its pose.
 *   The meaning of commands 0x12, 0x1D, 0x9B and 0xFD, which do nothing
 *   here, is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x088350; 20 USA placements
 */

/* USA LEVEL_01.REL:0x088350, 1596 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1564 bytes; 321 differing words by position, 123 after alignment; first
 * difference +0x8. No matching credit.
 * Remaining difference: the 128-bit reference tag of each geometry packet (blocker 16).
 * Beside it, command 0x9B keeps a constant load and a test in retail that this source does
 * not have, the count test of command 1 uses a zero in a register, and the flush helper
 * loads its constants earlier.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_01:0x088350 -- draws one level of detail of a mesh: runs the command list of the mesh, uploads matrices and their inverse scales, selects materials and links the geometry packets that the mask allows. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    char b[16];
} Tag;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    int pad00;
    u32 *write;
    Tag *open;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DisplayLists;

typedef struct {
    int pad00[2];
    u32 size;
    u32 address;
} Packet;

typedef struct {
    char pad00[0x68];
    u32 flags;
    u32 count;
    char slots[0x88];
} Material;

typedef struct {
    char pad00[0x18];
    u32 *lists[7];
} Details;

typedef struct {
    char pad00[0x0C];
    Material *materials;
    char pad10[0x0C];
    Details *details;
} Mesh;

extern DisplayLists db_dlist;
extern Tag g_cntTag;

extern float sqrtf(float x);
extern void *memset(void *out, int value, int size);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DisplayList *list, int address, Vec4 *data, int count);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *list, unsigned long state);
extern void DirtyAllMatricies__Q34scee3Psp3Gumv(void);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern int func_0941B0(Material *material, u32 slot, u32 frame, int upload);
extern void func_0A0AC0(void);
extern void func_0A0B78(float u, float v);
extern void func_0A1748(int slot, Matrix *matrix);
extern void func_0A1D08(int program);

static __inline__ void Flush(DisplayLists *lists)
{
    DisplayList *list = lists->list;
    u32 *write;

    *list->open = g_cntTag;
    write = list->write;
    write[0] = 0;
    write[1] = 0;
    write[2] = 0;
    write[3] = 0x13000000;
    list->write += 4;
    *(u16 *)list->open = 1;
    list->open = (Tag *)list->write;
    list->write += 4;
}

static __inline__ u128 PackWords(u32 a, u32 b, u32 c, u32 d)
{
    union {
        u128 quad;
        u32 words[4];
    } value;

    value.words[0] = a;
    value.words[1] = b;
    value.words[2] = c;
    value.words[3] = d;
    return value.quad;
}

static __inline__ void Link(DisplayLists *lists, u32 address, u32 size)
{
    DisplayList *list = lists->list;

    u128 *open = (u128 *)list->open;

    *open = PackWords((size >> 4) | 0x30000000, address, 0, 0);
    list->open = (Tag *)list->write;
    list->write += 4;
}

static __inline__ float LengthSquared(Matrix *matrix, int row)
{
    return matrix->m[row][0] * matrix->m[row][0] + matrix->m[row][1] * matrix->m[row][1] + matrix->m[row][2] * matrix->m[row][2];
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Upload(DisplayLists *lists, int address, Vec4 *data)
{
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(lists->list, address, data, 1);
}

void func_088350(Mesh *mesh, Matrix *matrices, int detail, u32 skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit)
{
    u32 *command;
    Material *material = 0;
    int first;
    int done;
    u32 mask;
    u32 word;
    u32 pass;
    DisplayLists *lists;
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.list, 0x44);
    {
        Vec4 size;

        memset(&size, 0, sizeof(size));
        size.x = scale;
        size.y = scale;
        size.z = scale;
        size.w = 1.0f;
        Upload(&db_dlist, 0, &size);
    }
    DirtyAllMatricies__Q34scee3Psp3Gumv();
    UpdateMatrix__Q34scee3Psp3Gumv();
    if (tinted)
        func_0A1D08(10);
    else if (lit)
        func_0A1D08(9);
    else
        func_0A1D08(8);
    if ((u32)detail >= 7)
        return;
    first = 1;
    command = mesh->details->lists[detail];
    while (command == 0 && detail != 0)
        command = mesh->details->lists[--detail];
    if (command == 0)
        return;
    lists = &db_dlist;
    mask = 1;
    done = 0;
    do {
        word = *command++;
        switch (word & 0xFF000000) {
        case 0x00000000:
        case 0x12000000:
        case 0x9B000000:
        case 0xFD000000:
            break;
        case 0x1D000000:
            continue;
        case 0xFA000000:
        case 0xFB000000: {
            int slot;
            Matrix *matrix;
            Vec4 inverse;
            float x;
            float y;
            float z;

            if (first) {
                first = 0;
                Flush(lists);
            }
            slot = (word >> 16) & 0xF;
            matrix = &matrices[word & 0xFFFF];
            y = LengthSquared(matrix, 1);
            z = LengthSquared(matrix, 2);
            x = LengthSquared(matrix, 0);
            y = Sqrt(y);
            z = Sqrt(z);
            x = Sqrt(x);
            memset(&inverse, 0, sizeof(inverse)); inverse.w = 1.0f; inverse.x = 1.0f / x;
            inverse.y = 1.0f / y;
            inverse.z = 1.0f / z;
            Upload(lists, slot * 5 + 0x22, &inverse);
            if ((u32)slot < 6)
                func_0A1748(slot + 6, matrix);
            break;
        }
        case 0x01000000:
            for (pass = 0; pass < material->count; pass++) {
                if (!(mask & skipped)) {
                    Packet *packet = (Packet *)((char *)mesh + (word & 0xFFFFFF));

                    Link(lists, packet->address, packet->size);
                    first = 1;
                }
                break;
            }
            break;
        case 0xFC000000:
            Flush(lists);
            material = &mesh->materials[word & 0xF];
            if (material->flags & 0x40) {
                func_0A0B78(u, v);
                func_0A0AC0();
            }
            if (bind)
                func_0941B0(material, 0, frame, 1);
            break;
        case 0xF9000000:
            mask = 1 << (word & 0xF);
            break;
        case 0xFE000000:
            done = 1;
            break;
        }
    } while (!done);
    Flush(lists);
}
