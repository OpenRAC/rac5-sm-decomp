/* USA LEVEL_01.REL 0x02F5C8, 388-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 404 bytes with 78 differing words,
 * first difference +0x4 in LEVEL_01.
 * Reconcile the return type of the shared 131A40 archive helper and model the
 * two adjacent status bytes after checking all writers.
 */
struct Container {
    char *base;
    int count;
};

typedef struct {
    int main_item, extra_item;
    char pad8[8];
    unsigned int main_size, extra_size;
} Stream;

typedef struct {
    char pad0[0x2d4];
    Stream *streams;
    char pad2d8[4];
    char *buffer;
    signed char active;
} StreamState;

extern StreamState *D_002313A8;
extern int D_001F457C;
extern unsigned char D_0023301C, D_0023301D;
extern struct Container D_00232810;

extern int SND_PauseAndSyncATRAC__Fi(int);
extern void *func_131A40(struct Container *, int);
extern void *func_131C98(struct Container *, int, void *, unsigned int);

int func_02F5C8(int index, int option)
{
    const unsigned int main_capacity = 0x84000;
    signed char previous = D_002313A8->active;
    char *base;
    char *extra;
    Stream *stream;
    unsigned int size;

    D_002313A8->active = -1;
    D_001F457C = -1;
    base = D_002313A8->buffer;
    stream = &D_002313A8->streams[index];
    extra = base + main_capacity;
    SND_PauseAndSyncATRAC__Fi(-1);
    if (previous == index) {
        D_0023301C = 0;
    } else {
        D_0023301C = 1;
        if (stream->main_size == 0) {
            size = (unsigned long)func_131A40(&D_00232810, stream->main_item);
            stream->main_size = size;
            if (((size + 0x7ff) & ~0x7ffu) > main_capacity)
                return 0;
        }
        func_131C98(&D_00232810, stream->main_item, base, main_capacity);
        if (stream->extra_item != 0) {
            if (stream->extra_size == 0) {
                size = (unsigned long)func_131A40(&D_00232810, stream->extra_item);
                stream->extra_size = size;
                if (((size + 0x7ff) & ~0x7ffu) > 0x5000)
                    return 0;
            }
            func_131C98(&D_00232810, stream->extra_item, extra, 0x5000);
        }
    }
    D_001F457C = index;
    D_0023301D = option;
    return 1;
}
