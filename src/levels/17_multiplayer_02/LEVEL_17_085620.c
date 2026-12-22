/* RAC5 role
 * Symbol: func_085620
 * Name: RequestParticleRecord
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: medium
 * Behavior: Clamps the kind, packs it with the mode and a 16-bit id into a
 *   request word, and asks the particle cache for a matching 0x6C-byte record.
 *   It clears the record, sets its field at 0x20 to 1 and returns it, or
 *   returns 0 when no handle or record is available.
 * Evidence: func_087F70 fills the request, func_088210 returns its handle or
 *   -1, and func_088CE8 or func_088C08 supplies the record depending on the
 *   fourth argument. LEVEL_01 0x0E89E0 uses the result as a new particle; the
 *   meaning of the kind and mode bits is still unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x085620; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x085620 */
extern void *memset(void *, int, unsigned int);

typedef struct {
    char pad00[0x20];
    float f20;
    char pad24[0x48];
} Slot;

struct Node;

extern void func_087F70(unsigned int *req, unsigned int word, unsigned int cb0, int size, int a, int b, unsigned int cb1);
extern int func_088210(unsigned int *req);
extern struct Node *func_088CE8(int h);
extern Slot *func_088C08(int *ok, int h, int a);
extern char D_00083790[];
extern char D_000833F8[];

static __inline__ unsigned char IsFirst(int mode)
{
    if (mode == 0) {
        return 1;
    }
    return 0;
}

Slot *func_085620(int kind, int mode, unsigned short id, int flag, int unused)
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
    func_087F70(req, word, (unsigned int)D_00083790, 0x6C, 1, -1, (unsigned int)D_000833F8);
    h = func_088210(req);
    if (h == -1) {
        return 0;
    }
    if (flag == 1) {
        s = (Slot *)func_088CE8(h);
        if (s == 0) {
            return 0;
        }
    } else {
        s = func_088C08(&ok, h, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(s, 0, 0x6C);
    s->f20 = 1.0f;
    return s;
}
