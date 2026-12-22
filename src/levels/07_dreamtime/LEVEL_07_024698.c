/* RAC5 role
 * Symbol: func_024698
 * Name: TearDownObjectsOfTwoKeyedEntries
 * Kind: descriptive
 * Subsystem: Object cleanup / Keyed entries
 * Confidence: high
 * Behavior: Runs the related release step, then tears down every flagged
 *   object of two table entries found by fixed keys. Between the two it clears
 *   the busy word of the global system when that word is set.
 * Evidence: Both lookups compare the key at +0x24 and walk objects of 0x80
 *   bytes. func_07E7F0 tears down an active object and func_03C738 clears the
 *   word at +0x5D4. A missing key is not checked before its object list is
 *   read.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x024698; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x024698 */
typedef struct {
    char pad_00[0x64];
    unsigned int flags;
    char pad_68[0x18];
} Rec;

typedef struct {
    char pad_00[0x0C];
    Rec *recs;
    char pad_10[0x20];
    unsigned int count;
    char pad_34[0x10];
} Sub;

typedef struct {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x1C];
} Entry;

typedef struct {
    char pad_00[0x34];
    Entry *items;
    unsigned int count;
} List;

typedef struct {
    char pad_00[0x5D4];
    int busy;
} Sys;

extern List *D_0021B090;
extern Sys *D_002088E4;

extern void func_13C318(void);
extern void func_03C738(char *object);
extern void func_07E7F0(Rec *r, int n);

static __inline__ Sub *FindSub(unsigned int key)
{
    List *lst;
    unsigned int i;

    lst = D_0021B090;
    for (i = 0; i < lst->count; i++) {
        if (lst->items[i].key == key) {
            return (Sub *)&lst->items[i];
        }
    }
    return 0;
}

static __inline__ void Release(Sub *s)
{
    Rec *r;
    unsigned int i;

    r = s->recs;
    for (i = 0; i < s->count; i++) {
        if (r->flags & 1) {
            func_07E7F0(r, 1);
        }
        r++;
    }
}

void func_024698(void)
{
    Sub *s;
    Sys *sys;

    func_13C318();
    s = FindSub(0xA6FC50BBu);
    Release(s);
    sys = D_002088E4;
    if (sys->busy != 0) {
        func_03C738((char *)sys);
    }
    s = FindSub(0x227D4A51u);
    Release(s);
}
