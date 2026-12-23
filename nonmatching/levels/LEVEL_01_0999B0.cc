/* RAC5 role
 * Symbol: func_0999B0
 * Name: DrawBatchRun
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: medium
 * Behavior: Draws a run of queued batches. For each batch it brings the
 *   graphics state in line with the state word of the batch, binds its
 *   matrix and appends its vertices to the display list in packets of at
 *   most forty, once for every pass.
 * Evidence: The loop compares the state word of each batch with the last
 *   one and calls the state functions only for the parts that differ. The
 *   packet length limit of forty and the reference tags are visible in the
 *   code. The meaning of several state bits is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0999B0; 20 USA placements
 */

/* USA LEVEL_01.REL:0x0999B0, 2932 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953cxx, assembler r5900-loop6, options -fopt-stack -fbyte-bool
 * -fno-exceptions -g -mno-check-zero-division.
 * Compiled 2920 bytes; 673 differing words by position, 456 after alignment; first
 * difference +0x0. No matching credit.
 * Remaining difference: the 128-bit reference tag of each vertex packet (blocker 16), and
 * the set-up of the packet loop: retail tests the texture flag with a branch and keeps
 * three 64-bit parts of the primitive word in stack slots before the loop.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted. The set-up of the packet loop needs work first.
 */
/* LEVEL_01:0x0999B0 -- draws a run of queued batches: brings the graphics state in line with each batch's state word, binds its matrix, and appends its vertices to the display list in packets of at most forty, once for every pass. */
typedef unsigned int u128 __attribute__((mode(TI)));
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

extern "C" void dlib_displist_qw(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern "C" void dlib_displist_add_call(DisplayList *list, void *data) __asm__("dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata");
extern "C" void dlib_displist_add_data_ul64(DisplayList *list, u64 value, u64 address) __asm__("dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl");
extern "C" void dlib_displist_direct_begin(DisplayList *list) __asm__("dlib_displist_direct_begin__FP13DLIB_DISPLIST");
extern "C" void dlib_displist_direct_end(DisplayList *list) __asm__("dlib_displist_direct_end__FP13DLIB_DISPLIST");
extern "C" void dlib_displist_set_texture_state(DisplayList *list, int a, u64 b, u64 c, u64 d, u64 e) __asm__("dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl");

extern "C" {
extern DisplayListState db_dlist;
extern Tag g_cntTag;
extern bool g_DRAW_Do2D;
extern bool g_DRAW_Do3D;
extern Tag D_001F67D0;
extern u64 D_002109F8[];
extern BlendPair D_00210A38[];
extern unsigned int D_00210A80[];
extern int D_0021A7F0;
extern struct {
    unsigned int *next;
} D_0029AEE0;
extern DrawContext D_0029AEF8;

extern void func_0A1C30(void);
extern int func_0A1D08(int microcode);
extern void func_0A1FF0(bool enabled, int reference, int test);
extern void func_0A2468(bool write);
extern void func_0A2F20(unsigned int texture);
void func_0999B0(Batch *batch, Batch *last);
}

static inline void AddCommand(char *next)
{
    D_0029AEE0.next = (unsigned int *)next;
    *D_0029AEE0.next = 0x01000404;
    *++D_0029AEE0.next = 0;
    *++D_0029AEE0.next = 0;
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
    unsigned int *tag = (unsigned int *)list->tag;

    tag[0] = 0x30000000 | count;
    tag[1] = (unsigned int)data;
    tag[2] = 0;
    tag[3] = 0;
}

static inline void Call(void *data)
{
    Flush(db_dlist.current);
    dlib_displist_add_call(db_dlist.current, data);
}

static inline bool UsesTexture(bool textured, bool mapped)
{
    if (!textured)
        return false;
    return mapped;
}

static inline u64 PrimitiveBits(u64 type, u64 smooth, u64 textured, u64 blended, u64 flat)
{
    return type | smooth << 3 | textured << 4 | blended << 6 | flat << 8;
}

static inline bool SelectTexture(unsigned int texture)
{
    bool used = true;

    if (texture == 0x7FC)
        used = false;
    else if (texture != 0x7FD)
        func_0A2F20(texture);
    return used;
}

void func_0999B0(Batch *batch, Batch *last)
{
    DisplayList *list = db_dlist.current;
    unsigned int previous = 0x07FF3040;
    int bound = 0;
    bool blended = true;
    bool flat;
    bool textured = true;

    Call(D_0029AEF8.matrices[14]);
    func_0A1C30();
    for (; batch != last; batch++) {
        unsigned int state = batch->state;
        unsigned int shape;
        bool strip;
        int pass;
        int passes;
        unsigned int mode;
        unsigned int changed;
        int slot;
        int leave;
        bool draw;
        int names;

        if ((state & 0xC00) == 0x800)
            continue;
        strip = (int)((state >> 6) & 0xF) < 8;
        slot = batch->slot;
        passes = batch->total / batch->count;
        shape = state & 3;
        mode = (state >> 2) & 0xF;
        changed = previous ^ state;
        pass = 0;
        leave = bound & ~slot;
        if (leave != 0) {
            bound = 0;
            Call(D_0029AEF8.matrices[leave - 1]);
            Flush(db_dlist.current);
            func_0A1C30();
        }
        if (slot != 0) {
            bound = slot;
            Call(batch->matrix);
            Flush(db_dlist.current);
            func_0A1C30();
        }
        dlib_displist_direct_begin(list);
        if (changed & 0x3C0) {
            unsigned int blend = state & 0x3C0;

            if (blend == 0) {
                blended = false;
            } else {
                const u64 *setting = &D_002109F8[D_00210A38[blend >> 6].first];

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
            func_0A1FF0((state >> 13) & 1, 0, 6);
        Flush(list);
        if (changed & 0x8000)
            func_0A2468(!((~state >> 15) & 1));
        if (changed & 0x07FF0000) {
            unsigned int texture = (state >> 16) & 0x7FF;

            textured = SelectTexture(texture);
        }
        if (mode < 3) {
            names = 0x413;
            func_0A1D08(0xB);
            flat = true;
            draw = g_DRAW_Do2D;
        } else {
            if (D_0021A7F0 == 0x15 || D_0021A7F0 == 0xF)
                func_0A1D08(0xD);
            else
                func_0A1D08(0xC);
            names = 0x412;
            dlib_displist_qw(list, 3, &D_001F67D0, 1);
            flat = false;
            draw = g_DRAW_Do3D;
        }
        if (draw) {
            unsigned int remaining = batch->total;
            unsigned int first = 0;
            bool smooth = true;
            bool mapped = true;
            bool other = false;
            unsigned int primitive;

            if (mode == 2 || mode == 9)
                mapped = false;
            else if (mode - 2 < 2 || mode == 5 || mode == 7)
                smooth = false;
            primitive = D_00210A80[shape];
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
                work.bits.primitive = PrimitiveBits(primitive, smooth, UsesTexture(textured, mapped), blended, flat);
                work.bits.registers = 3;
                work.bits.names = names;
                *(Tag *)list->tag = g_cntTag;
                next = list->next;
                AddCommand(next);
                *++D_0029AEE0.next = 0x6C018000;
                next += 0x10;
                *(Tag *)next = *(Tag *)&work;
                next += 0x10;
                AddCommand(next);
                *++D_0029AEE0.next = 0x6C008001 | (count * 3) << 16;
                next += 0x10;
                db_dlist.current->next = next;
                Close(list);
                AddReference(list, batch->vertices + first, count * 3);
                remaining += 2;
                remaining -= count;
                first -= 2;
                first += count;
                if (remaining <= 3)
                    remaining = 0;
                list->tag = list->next;
                list->next += 0x10;
                *(Tag *)list->tag = g_cntTag;
                next = list->next;
                AddCommand(next);
                *++D_0029AEE0.next = 0x17000000;
                next += 0x10;
                D_0029AEE0.next++;
                list->next = next;
                Close(list);
            }
            Flush(list);
            if (!strip) {
                pass++;
                if (pass < passes) {
                    unsigned int blend = (state & 0x3C0) >> 6;
                    const u64 *setting;

                    other = !other;
                    first += batch->count;
                    setting = &D_002109F8[other ? D_00210A38[blend].second : D_00210A38[blend].first];
                    blended = true;
                    dlib_displist_direct_begin(list);
                    dlib_displist_add_data_ul64(list, *setting, 0x42);
                    dlib_displist_direct_end(list);
                    goto again;
                }
            }
            if (primitive == 5) {
                pass++;
                first += 2;
                if (pass < passes)
                    goto again;
            }
        }
        previous = state;
    }
    Flush(list);
    dlib_displist_set_texture_state(list, 1, 0, 1, 0x44, 0x7F00000000UL);
    func_0A2468(true);
}
