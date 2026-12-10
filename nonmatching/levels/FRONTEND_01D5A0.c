/*
 * USA FRONTEND.REL:0x01D5A0, retained C attempt. 1,256/1,276 bytes, 101/319
 * matching words with pinned and the GNU EE assembler at -O2 -G0 -fno-gcse.
 * First difference +0x04, frame size. Seven of the ten jump-table entries
 * match. Reopen after recovering the stack slot for the required count and
 * the vector loop layout.
 * No matching credit.
 */
/* FRONTEND:0x01D5A0, 1276 bytes. Parse a configuration entry from the buffered lines. */
typedef struct Entry {
    char *name;
    void *ptr;
    int count;
    int type;
    unsigned char found;
    struct Sub *sub;
    int subcount;
    float min;
    float max;
} Entry;

extern char D_00197860[];
extern char D_00109568[];
#define LINE(i) (D_00197860 + (i) * 512)

extern unsigned int strlen(const char *s);
extern void func_01CFB8(void *table, int n, int start, int end, int ctx);
extern void *func_01C870(int size, int z, char *file, int line);
extern unsigned int func_0240A0(float f);
extern int func_01CB08(const char *text, int *value, int minimum, int maximum, int ctx);
extern int func_01CB80(const char *text, unsigned int *value, unsigned int lo, unsigned int hi, int ctx);
extern int func_01CC00(const char *text, float *out, int ctx, float lo, float hi);
extern int func_01CC80(const char *text, char *out, int ctx);
extern int func_01CD88(const char *text, void **out, int ctx);
extern int func_01CE10(const char *a, const char *b, const char *c, const char *d, void *out, int ctx, float lo, float hi);

void func_01D5A0(Entry *table, int idx, int end, int ctx)
{
    int k;
    int j;
    Entry *e;
    int res;
    int next;
    int remaining;
    int need;
    char *vec;
    int off;
    char *p;

    e = &table[idx];
    res = 0;
    remaining = end;
    next = -1;
    e->count = 0;
    for (j = 0, p = D_00197860, off = -1; j < end; off += 512, p += 512, j++) {
        if (D_00197860[strlen(p) + off] == ':') {
            remaining = j;
            next = j;
            break;
        }
    }
    if (e->found == 0) {
        if (next != -1) {
            func_01CFB8(e->sub, e->subcount, next, end, ctx);
        }
        need = (e->type == 5) ? 4 : 1;
        if (remaining >= need) {
            e->count = need;
            switch (e->type) {
            case 0:
                res = func_01CB08(LINE(0), e->ptr, (int)e->min, (int)e->max, ctx);
                break;
            case 1: {
                const char *line = LINE(0);
                unsigned int *destination = e->ptr;
                unsigned int minimum = func_0240A0(e->min);
                unsigned int maximum = func_0240A0(e->max);
                res = func_01CB80(line, destination, minimum, maximum, ctx);
                break;
            }
            case 2:
                res = func_01CC00(LINE(0), e->ptr, ctx, e->min, e->max);
                break;
            case 3:
                res = func_01CC80(LINE(0), e->ptr, ctx);
                break;
            case 4:
                res = func_01CD88(LINE(0), e->ptr, ctx);
                break;
            case 5:
                res = func_01CE10(LINE(0), LINE(1), LINE(2), LINE(3), e->ptr, ctx, e->min, e->max);
                break;
            case 6:
                vec = func_01C870(remaining * 4, 0, D_00109568, 0x33E);
                *(void **)e->ptr = vec;
                e->count = remaining;
                for (k = 0; k < remaining && D_00197860[k * 512 + strlen(LINE(k)) - 1] != ':'; k++) {
                    res = func_01CB08(LINE(k), (int *)(vec + k * 4), (int)e->min, (int)e->max, ctx);
                }
                break;
            case 7:
                vec = func_01C870(remaining * 4, 0, D_00109568, 0x34F);
                *(void **)e->ptr = vec;
                e->count = remaining;
                for (k = 0; k < remaining && D_00197860[k * 512 + strlen(LINE(k)) - 1] != ':'; k++) {
                    res = func_01CB80(LINE(k), (unsigned int *)(vec + k * 4), func_0240A0(e->min), func_0240A0(e->max), ctx);
                }
                break;
            case 8:
                vec = func_01C870(remaining * 4, 0, D_00109568, 0x360);
                *(void **)e->ptr = vec;
                e->count = remaining;
                for (k = 0; k < remaining && D_00197860[k * 512 + strlen(LINE(k)) - 1] != ':'; k++) {
                    res = func_01CC00(LINE(k), (float *)(vec + k * 4), ctx, e->min, e->max);
                }
                break;
            case 9:
                vec = func_01C870(remaining * 4, 0, D_00109568, 0x372);
                if (vec == 0) {
                    res = 0;
                    break;
                }
                *(void **)e->ptr = vec;
                e->count = remaining;
                for (k = 0; k < remaining && D_00197860[k * 512 + strlen(LINE(k)) - 1] != ':'; k++) {
                    res = func_01CD88(LINE(k), (void **)(vec + k * 4), ctx);
                }
                break;
            default:
                res = 0;
                break;
            }
            if (res != 0) {
                e->found = 1;
            }
        }
    }
}
