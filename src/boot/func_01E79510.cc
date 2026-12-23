/* RAC5 role
 * Symbol: func_01E79510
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
 * Evidence: It is the static function behind DRAW_Render in the same source:
 *   it reads the table of matrices in D_01F67E50, calls
 *   SYSTEM_ActivateMicrocode, SYSTEM_SetAlphaTestMode, SYSTEM_SetDepthWrite,
 *   SYSTEM_UpdateMatricies and TEXMGR_SetCurrent, and writes through db_dlist.
 *   LEVEL_01:0x0999B0 is the same function in the level modules, with a second
 *   3D microcode for two kinds of level. The symbol table has no name for this
 *   address.
 * Scope: SCUS_976.15, BOOT 0x01E79510, one placement
 */

/* USA boot 0x01E79510, 2900 bytes. */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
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
extern Tag scissor_giftag_textured_unfogged;
extern const u64 D_01F1E7F8[];
extern const BlendPair D_01F1E838[];
extern const unsigned int D_01F1E880[];
extern struct {
    unsigned int *next;
} D_01F67E38;
extern DrawContext D_01F67E50;

extern void SYSTEM_UpdateMatricies__Fv(void);
extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(bool enabled, unsigned char reference, unsigned int test);
extern void SYSTEM_SetDepthWrite__Fb(bool write);
extern void TEXMGR_SetCurrent__FUi(unsigned int texture);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DisplayList *list, int address, void *data, int count);
extern void dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(DisplayList *list, void *data);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *list, u64 value, u64 address);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *list);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *list);
extern void dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(DisplayList *list, int a, u64 b, u64 c, u64 d, u64 e);
void func_01E79510(Batch *start, Batch *last);
}

static inline void AddCommand(char *next)
{
    D_01F67E38.next = (unsigned int *)next;
    *D_01F67E38.next = 0x01000404;
    *++D_01F67E38.next = 0;
    *++D_01F67E38.next = 0;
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
    dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(lists->current, data);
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
        TEXMGR_SetCurrent__FUi(texture);
    return used;
}

void func_01E79510(Batch *start, Batch *last)
{
    DisplayListState *lists = &db_dlist;
    DisplayList *list = lists->current;

    Call(lists, D_01F67E50.matrices[14]);
    SYSTEM_UpdateMatricies__Fv();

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
            Call(lists, D_01F67E50.matrices[released - 1]);
            Flush(lists->current);
            SYSTEM_UpdateMatricies__Fv();
        }
        if (slot != 0) {
            bound = slot;
            Call(lists, batch->matrix);
            Flush(lists->current);
            SYSTEM_UpdateMatricies__Fv();
        }
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        if (changed & 0x3C0) {
            unsigned int blend = state & 0x3C0;

            if (blend == 0) {
                blended = false;
            } else {
                const u64 *setting = &D_01F1E7F8[D_01F1E838[blend >> 6].first];

                blended = true;
                dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, *setting, 0x42);
            }
        }
        if (changed & 0x4000)
            dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, (u64)((state >> 14) & 1) << 15 | 0x7F00000000UL, 0x3B);
        if (changed & 0x1000) {
            unsigned int clamp = (state >> 12) & 1;

            dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, clamp | (u64)clamp << 2, 8);
        }
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
        if (changed & 0x2000)
            SYSTEM_SetAlphaTestMode__FbUcUi((state >> 13) & 1, 0, 6);
        Flush(list);
        if (changed & 0x8000)
            SYSTEM_SetDepthWrite__Fb(!GetBit(~state, 15));
        if (changed & 0x07FF0000) {
            unsigned int texture = (state >> 16) & 0x7FF;

            textured = SelectTexture(texture);
        }

        unsigned int names;

        if (mode < 3) {
            names = 0x413;
            SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0xB);
            flat = true;
            if (!g_DRAW_Do2D)
                continue;
        } else {
            SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0xC);
            names = 0x412;
            dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 3, &scissor_giftag_textured_unfogged, 1);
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
        primitive = D_01F1E880[shape];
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
            *++D_01F67E38.next = 0x6C018000;
            next += 0x10;
            *(Tag *)next = *(Tag *)&work;
            next += 0x10;
            AddCommand(next);
            *++D_01F67E38.next = 0x6C008001 | (count * 3) << 16;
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
            *++D_01F67E38.next = 0x17000000;
            next += 0x10;
            D_01F67E38.next++;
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

                int index = second ? D_01F1E838[blend].second : D_01F1E838[blend].first;
                const u64 *setting = &D_01F1E7F8[index];

                blended = true;
                dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
                dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, *setting, 0x42);
                dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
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
    dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(list, 1, 0, 1, 0x44, 0x7F00000000UL);
    SYSTEM_SetDepthWrite__Fb(true);
}
