/* RAC5 role
 * Symbol: func_07D8E8
 * Name: DrawBatches
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: high
 * Behavior: Draws a run of queued batches that share one draw layer. For
 *   each batch it compares the state word with the previous one and sends only
 *   the settings that changed: blend mode, texture alpha expansion, texture
 *   clamp, alpha test, depth write and texture. It calls the matrix of the
 *   batch, chooses the microcode for 2D or 3D, and copies the vertices by
 *   reference to the display list in packets of at most forty, where each
 *   packet repeats the last two vertices of the one before. Batches that are
 *   not strips are drawn once for every primitive group, with the second blend
 *   setting in every other pass. Ends with one plain texture state and depth
 *   write enabled.
 * Evidence: LEVEL_01:0x09A5C0 and its copies in the other modules call it
 *   with the first and the end entry of one slot of the layer table in
 *   D_001B2F38; LEVEL_01:0x099628 and its copies sort the 20-byte entries.
 *   func_082528, func_082600, func_0828E8, func_082D60 and func_083818 are
 *   SYSTEM_UpdateMatricies, SYSTEM_ActivateMicrocode, SYSTEM_SetAlphaTestMode,
 *   SYSTEM_SetDepthWrite and TEXMGR_SetCurrent by their boot names. The boot
 *   holds the same function without a name at 0x01E79510. The meaning of the
 *   fifteenth matrix that is called first is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07D8E8, LEVEL_21.REL + 0x07D8E8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x07D8E8 */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */
typedef unsigned long u64;

typedef struct {
    unsigned int word[4];
} Tag;

typedef union {
    u128 all;
    struct {
        unsigned long count : 15;
        unsigned long end : 1;
        unsigned long pad : 30;
        unsigned long use_primitive : 1;
        unsigned long primitive : 11;
        unsigned long format : 2;
        unsigned long registers : 4;
        unsigned long names;
    } bits;
} Quadword;

typedef struct {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *current;
} DisplayListState;

typedef struct {
    char bytes[0x30];
} Vertex;

typedef struct {
    unsigned int state;
    char pad04[2];
    unsigned char count;
    unsigned char slot;
    char pad08[2];
    unsigned short total;
    Vertex *vertices;
    void *matrix;
} Batch;

typedef struct {
    int first;
    int second;
} BlendPair;

typedef struct {
    char pad00[0x1708];
    void **matrices;
} DrawContext;

extern "C" {
extern DisplayListState db_dlist;
extern Tag g_cntTag;
extern bool g_DRAW_Do2D;
extern bool g_DRAW_Do3D;
extern Tag D_0014B450;
extern const u64 D_00165178[];
extern const BlendPair D_001651B8[];
extern const unsigned int D_00165200[];
extern int D_0016EF70;
extern struct {
    unsigned int *next;
} D_001B2F20;
extern DrawContext D_001B2F38;

extern void func_082528(void);
extern int func_082600(int microcode);
extern void func_0828E8(bool enabled, int reference, int test);
extern void func_082D60(bool write);
extern void func_083818(unsigned int texture);
void func_07D8E8(Batch *start, Batch *last);
}
extern "C" void dlib_displist_qw(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern "C" void dlib_displist_add_call(DisplayList *list, void *data) __asm__("dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata");
extern "C" void dlib_displist_add_data_ul64(DisplayList *list, u64 value, u64 address) __asm__("dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl");
extern "C" void dlib_displist_direct_begin(DisplayList *list) __asm__("dlib_displist_direct_begin__FP13DLIB_DISPLIST");
extern "C" void dlib_displist_direct_end(DisplayList *list) __asm__("dlib_displist_direct_end__FP13DLIB_DISPLIST");
extern "C" void dlib_displist_set_texture_state(DisplayList *list, int a, u64 b, u64 c, u64 d, u64 e) __asm__("dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl");

static inline void AddCommand(char *next)
{
    D_001B2F20.next = (unsigned int *)next;
    *D_001B2F20.next = 0x01000404;
    *++D_001B2F20.next = 0;
    *++D_001B2F20.next = 0;
}

static inline void Close(DisplayList *list)
{
    int size = (list->next - list->tag) >> 4;

    *(unsigned short *)list->tag = size - 1;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void Flush(DisplayList *list)
{
    unsigned int *next;

    *(Tag *)list->tag = g_cntTag;
    next = (unsigned int *)list->next;
    next[0] = 0;
    next[1] = 0;
    next[2] = 0;
    next[3] = 0x13000000;
    list->next += 0x10;
    *(unsigned short *)list->tag = 1;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void AddReference(DisplayList *list, void *data, unsigned int count)
{
    u128 *tag = (u128 *)list->tag;

    *tag = qpack(0, 0, (unsigned int)data, 0x30000000 | count);
}

static inline void Call(DisplayListState *lists, void *data)
{
    Flush(lists->current);
    dlib_displist_add_call(lists->current, data);
}

static inline u64 PrimitiveBits(u64 type, u64 smooth, u64 textured, u64 blended, u64 flat)
{
    return type | smooth << 3 | textured << 4 | blended << 6 | flat << 8;
}

static inline int IsStrip(int kind)
{
    return kind < 8;
}

static inline unsigned int GetBit(unsigned int word, int bit)
{
    return (word >> bit) & 1;
}

static inline bool SelectTexture(unsigned int texture)
{
    bool used = true;

    if (texture == 0x7FC)
        used = false;
    else if (texture != 0x7FD)
        func_083818(texture);
    return used;
}

void func_07D8E8(Batch *start, Batch *last)
{
    DisplayListState *lists = &db_dlist;
    DisplayList *list = lists->current;

    Call(lists, D_001B2F38.matrices[14]);
    func_082528();

    int bound = 0;
    unsigned int previous = 0x07FF3040;
    bool blended = true;
    bool flat;
    bool textured = true;

    for (Batch *batch = start; batch != last; batch++) {
        unsigned int state = batch->state;

        if ((state & 0xC00) == 0x800)
            continue;

        unsigned int mode = (state >> 2) & 0xF;
        int slot = batch->slot;
        int released = ~slot;

        released &= bound;

        unsigned int changed = previous ^ state;
        unsigned int shape = state & 3;
        int strip = IsStrip((state >> 6) & 0xF);
        int pass = 0;
        int passes = batch->total / batch->count;

        if (released != 0) {
            bound = 0;
            Call(lists, D_001B2F38.matrices[released - 1]);
            Flush(lists->current);
            func_082528();
        }
        if (slot != 0) {
            bound = slot;
            Call(lists, batch->matrix);
            Flush(lists->current);
            func_082528();
        }
        dlib_displist_direct_begin(list);
        if (changed & 0x3C0) {
            unsigned int blend = state & 0x3C0;

            if (blend == 0) {
                blended = false;
            } else {
                const u64 *setting = &D_00165178[D_001651B8[blend >> 6].first];

                blended = true;
                dlib_displist_add_data_ul64(list, *setting, 0x42);
            }
        }
        if (changed & 0x4000)
            dlib_displist_add_data_ul64(list, (u64)((state >> 14) & 1) << 15 | 0x7F00000000UL, 0x3B);
        if (changed & 0x1000) {
            unsigned int clamp = (state >> 12) & 1;

            dlib_displist_add_data_ul64(list, clamp | (u64)clamp << 2, 8);
        }
        dlib_displist_direct_end(list);
        if (changed & 0x2000)
            func_0828E8((state >> 13) & 1, 0, 6);
        Flush(list);
        if (changed & 0x8000)
            func_082D60(!GetBit(~state, 15));
        if (changed & 0x07FF0000) {
            unsigned int texture = (state >> 16) & 0x7FF;

            textured = SelectTexture(texture);
        }

        unsigned int names;

        if (mode < 3) {
            names = 0x413;
            func_082600(0xB);
            flat = true;
            if (!g_DRAW_Do2D)
                continue;
        } else {
            if (D_0016EF70 == 0x15 || D_0016EF70 == 0xF)
                func_082600(0xD);
            else
                func_082600(0xC);
            names = 0x412;
            dlib_displist_qw(list, 3, &D_0014B450, 1);
            flat = false;
            if (!g_DRAW_Do3D)
                continue;
        }

        unsigned int primitive;
        unsigned int remaining = batch->total;
        unsigned int first = 0;
        bool smooth = true;
        bool mapped = true;
        int second = 0;

        if (mode == 2 || mode == 9)
            mapped = false;
        else if (mode == 2 || mode == 3 || mode == 5 || mode == 7)      /* the program tests mode - 2 < 2 here (addiu, sltiu), so 2 is asked again */
            smooth = false;
        primitive = D_00165200[shape];
again:
        if (!strip)
            remaining = batch->count;
        if (primitive == 5)
            remaining = batch->count;
        while (remaining != 0) {
            Quadword work;
            unsigned int count = remaining < 0x29 ? remaining : 0x28;
            char *next;

            work.all = 0;
            work.bits.count = count;
            work.bits.end = 1;
            work.bits.use_primitive = 1;
            work.bits.primitive = PrimitiveBits(primitive, smooth, textured && mapped, blended, flat);
            work.bits.registers = 3;
            work.bits.names = names;
            *(Tag *)list->tag = g_cntTag;
            next = list->next;
            AddCommand(next);
            *++D_001B2F20.next = 0x6C018000;
            next += 0x10;
            *(Tag *)next = *(Tag *)&work;
            next += 0x10;
            AddCommand(next);
            *++D_001B2F20.next = 0x6C008001 | (count * 3) << 16;
            next += 0x10;
            lists->current->next = next;
            Close(list);
            AddReference(list, batch->vertices + first, count * 3);
            remaining += 2 - count;
            first += count - 2;
            if (remaining <= 3)
                remaining = 0;
            list->tag = list->next;
            list->next += 0x10;
            *(Tag *)list->tag = g_cntTag;
            next = list->next;
            AddCommand(next);
            *++D_001B2F20.next = 0x17000000;
            next += 0x10;
            D_001B2F20.next++;
            list->next = next;
            Close(list);
        }
        Flush(list);
        if (!strip) {
            pass++;
            if (pass < passes) {
                unsigned int blend = (state & 0x3C0) >> 6;

                second = !second;
                first += batch->count;

                int index = second ? D_001651B8[blend].second : D_001651B8[blend].first;
                const u64 *setting = &D_00165178[index];

                blended = true;
                dlib_displist_direct_begin(list);
                dlib_displist_add_data_ul64(list, *setting, 0x42);
                dlib_displist_direct_end(list);
                goto again;
            }
        }
        if (primitive == 5) {
            pass++;
            if (pass < passes) {
                first += 2;
                goto again;
            }
        }
        previous = state;
    }
    Flush(list);
    dlib_displist_set_texture_state(list, 1, 0, 1, 0x44, 0x7F00000000UL);
    func_082D60(true);
}
