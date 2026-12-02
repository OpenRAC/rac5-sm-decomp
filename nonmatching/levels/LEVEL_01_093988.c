/*
 * USA LEVEL_01.REL 0x093988, 296-byte nonmatching body.
 * pinned / gnu-ee-trial (-O2 -G0) links 296 bytes, with 18 differing words
 * and first differing byte +0x2A.
 * Recover the packed idle-bit branch and its live request-word register
 * using the neighboring accepted request builders.
 */
extern void *memset(void *, int, unsigned int);

typedef struct {
    char pad00[0x20];
    float f20;
} Slot;

extern void func_096948(unsigned int *req, unsigned int word, unsigned int cb0, int size, int a, int b, unsigned int cb1);
extern int func_096C60(unsigned int *req);
struct Node;
extern struct Node *func_097738(int h);
extern Slot *func_097658(int *ok, int h, int a);
extern char D_00091AF8[];
extern char D_00091760[];

Slot *func_093988(int kind, int mode, unsigned short id, int flag)
{
    unsigned int req[4];
    int ok;
    unsigned int word;
    unsigned int idx;
    int v;
    int h;
    Slot *s;

    if (kind == 4) {
        idx = 9;
    } else {
        v = 3;
        if (!(2 < kind)) {
            v = kind;
        }
        if (!(-1 < v)) {
            v = 0;
        }
        idx = 0x13 - v;
    }
    word = (idx << 27) | ((unsigned int)id << 16) | ((mode == 0) << 15) |
           ((unsigned int)mode << 6) | 0x7000 | 5;
    func_096948(req, word, (unsigned int)D_00091AF8, 0x6C, 1, -1, (unsigned int)D_00091760);
    h = func_096C60(req);
    if (h == -1) {
        return 0;
    }
    if (flag == 1) {
        s = (Slot *)func_097738(h);
        if (s == 0) {
            return 0;
        }
    } else {
        s = func_097658(&ok, h, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(s, 0, 0x6C);
    s->f20 = 1.0f;
    return s;
}
