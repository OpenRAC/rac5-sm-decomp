/* LEVEL_19:0x08A508 -- appends a callback and context to a per-player render queue. */
struct RenderWork;
typedef void (*RenderCallback)(struct RenderWork *, void *);

struct Rec_0994D8 {
    unsigned int flags;
    short h4;
    char b6;
    char pad7;
    short h8;
    short pada;
    RenderCallback draw;
    void *context;
};
struct Ch_0029AEF8 {
    char pad0[0x240];
    struct Rec_0994D8 rec[128];
    int count;
    char pad[2760];
};
extern struct Ch_0029AEF8 D_002514B8[];

void func_08A508(RenderCallback draw, void *context, unsigned int flags, int index)
{
    int slot = D_002514B8[index].count;

    if (slot < 128) {
        struct Rec_0994D8 *rec = D_002514B8[index].rec;
        struct Rec_0994D8 *r = &rec[slot];
        r->context = context;
        r->flags = flags;
        r->h8 = slot;
        r->draw = draw;
        r->b6 = 0;
        r->h4 = 0;
        D_002514B8[index].count++;
    }
}
