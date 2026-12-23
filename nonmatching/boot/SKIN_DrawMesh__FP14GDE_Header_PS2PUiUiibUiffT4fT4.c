/* RAC5 role
 * Symbol: SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4
 * Name: SKIN_DrawMesh
 * Kind: recovered
 * Subsystem: Graphics / Mesh drawing
 * Confidence: high
 * Behavior: Draws a mesh through the current display list. It uploads the
 *   scale, selects one of three vector programs and takes the command list of
 *   the requested level of detail, or of the nearest lower level that has one.
 *   The commands upload a matrix with the reciprocal lengths of its rows,
 *   select and set a material, choose a mask bit, link a geometry packet
 *   unless its mask bit is skipped, or end the list.
 * Evidence: The name and the parameter types come from the retail symbol.
 *   SYSTEM_UploadMatrix, MATERIAL_Activate, TexOffset and FlushTexTransform
 *   are retail names of its callees. The meaning of the commands 0x12, 0x1D,
 *   0x9B and 0xFD, which do nothing here, is not known.
 * Scope: SCUS_976.15, BOOT 0x01E8A2F8, one placement
 */

/* USA BOOT 0x01E8A2F8, 1572 bytes; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1572 bytes; 6 differing words by position; first difference +0x56C. No matching
 * credit.
 * Remaining difference: three registers in the last flush, behind the command loop. Retail
 * gives the address half of g_cntTag, the constant 0x13000000 and the count 1 the registers
 * $a1, $a2 and $a3, this source $a3, $a1 and $a2 (6 words). Every other word agrees. When
 * every exit of the loop reaches that flush, the compiler computes the address in front of
 * the loop, has no register for it there and loads it again at the flush in $a3. Retail
 * computes it as a value of the last block, so its source had a path from the loop around
 * the flush. With a second test of the end flag in front of the flush, if (done), the body
 * is exact, but the loop ends only when the flag is set and retail holds no instruction of
 * the test, so it is left out here (blocker 19). Of 40 measured forms of the loop, every
 * one without such a test leaves 6 words or more. LEVEL_01:0x088350 is the copy in the
 * level modules and has the same difference.
 * Reopen with a form of the loop that has a path around the last flush and only the
 * branches of the retail code, or with evidence of the second test, for example another
 * build of the game.
 */
/* USA boot 0x01E8A2F8 -- draws one level of detail of a mesh: runs the command list of the mesh, uploads matrices and their inverse scales, selects materials and links the geometry packets that the mask allows. */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
extern int MATERIAL_Activate__FPC12Material_PS2UiUib(const Material *material, u32 slot, u32 frame, int upload);
extern void FlushTexTransform__Q34scee3Psp2Guv(void);
extern void TexOffset__Q34scee3Psp2Guff(float u, float v);
extern void SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4(int slot, void *matrix);
extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int program);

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

static __inline__ void Link(DisplayLists *lists, u32 address, u32 size)
{
    DisplayList *list = lists->list;
    u128 *open = (u128 *)list->open;

    *open = qpack(0, 0, address, (size >> 4) | 0x30000000);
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

void SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4(Mesh *mesh, Matrix *matrices, int detail, u32 skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit)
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
        SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(10);
    else if (lit)
        SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(9);
    else
        SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(8);
    if ((u32)detail >= 7)
        return;
    first = 1;
    command = mesh->details->lists[detail];
    while (command == 0 && detail != 0)
        command = mesh->details->lists[--detail];
    if (command == 0)
        return;
    lists = &db_dlist;
    done = 0;
    mask = 1;
    do {
        word = *command++;
        switch (word & 0xFF000000) {
        case 0x00000000:
        case 0x12000000:
        case 0x1D000000:
        case 0x9B000000:
        case 0xFD000000:
            break;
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
                SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4(slot + 6, matrix);
            break;
        }
        case 0x01000000:
            if (pass < material->count && !(mask & skipped)) {
                Packet *packet = (Packet *)((char *)mesh + (word & 0xFFFFFF));

                Link(lists, packet->address, packet->size);
                first = 1;
            }
            break;
        case 0xFC000000:
            Flush(lists);
            material = &mesh->materials[word & 0xF];
            if (material->flags & 0x40) {
                TexOffset__Q34scee3Psp2Guff(u, v);
                FlushTexTransform__Q34scee3Psp2Guv();
            }
            if (bind)
                MATERIAL_Activate__FPC12Material_PS2UiUib(material, 0, frame, 1);
            pass = 0;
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
