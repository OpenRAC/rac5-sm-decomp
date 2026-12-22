/* RAC5 role
 * Symbol: func_084758
 * Name: RequestParticleRecord
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: medium
 * Behavior: Clamps the kind, packs it with the mode and a 16-bit id into a
 *   request word, and asks the particle cache for a matching 0x6C-byte record.
 *   It clears the record, sets its field at 0x20 to 1 and returns it, or
 *   returns 0 when no handle or record is available.
 * Evidence: func_087718 fills the request, func_0879B8 returns its handle or
 *   -1, and func_0883F8 or func_088318 supplies the record depending on the
 *   fourth argument. LEVEL_01 0x0E89E0 uses the result as a new particle; the
 *   meaning of the kind and mode bits is still unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x084758; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x084758 */
extern void *memset(void *, int, unsigned int);

typedef struct {
    char pad00[0x20];
    float f20;
    char pad24[0x48];
} Slot;

struct Node;

extern void func_087718(unsigned int *req, unsigned int word, unsigned int cb0, int size, int a, int b, unsigned int cb1);
extern int func_0879B8(unsigned int *req);
extern struct Node *func_0883F8(int h);
extern Slot *func_088318(int *ok, int h, int a);
extern char D_000828C8[];
extern char D_00082530[];

static __inline__ unsigned char IsFirst(int mode)
{
    if (mode == 0) {
        return 1;
    }
    return 0;
}

Slot *func_084758(int kind, int mode, unsigned short id, int flag, int unused)
{
    unsigned int req[4];
    int ok;
    int idx;
    int v;
    int first;
    int h;
    unsigned int word;
    unsigned int bits;
    Slot *s;

    if (kind == 4) {
        idx = 9;
    } else {
        v = 3;
        if (kind < 3) {
            v = kind;
        }
        if (v < 0) {
            v = 0;
        }
        idx = 0x13 - v;
    }
    first = IsFirst(mode);
    word = ((unsigned int)idx << 27) | ((unsigned int)id << 16);
    word |= (unsigned int)first << 15;
    bits = ((unsigned int)mode << 6) | 0x7000;
    word |= bits;
    word |= 5;
    func_087718(req, word, (unsigned int)D_000828C8, 0x6C, 1, -1, (unsigned int)D_00082530);
    h = func_0879B8(req);
    if (h == -1) {
        return 0;
    }
    if (flag == 1) {
        s = (Slot *)func_0883F8(h);
        if (s == 0) {
            return 0;
        }
    } else {
        s = func_088318(&ok, h, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(s, 0, 0x6C);
    s->f20 = 1.0f;
    return s;
}
