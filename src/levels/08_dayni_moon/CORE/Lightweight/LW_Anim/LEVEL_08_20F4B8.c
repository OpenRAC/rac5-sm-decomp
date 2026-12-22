/* RAC5 role
 * Symbol: func_20F4B8
 * Name: CreateObjectPool
 * Kind: descriptive
 * Subsystem: Lightweight objects / Pool
 * Confidence: high
 * Behavior: Records the pool capacity, allocates the 0x2330-byte objects and
 *   a 12-byte-per-object side buffer, links the objects into a free list and
 *   stores its head. It then allocates a 64-byte-aligned buffer block, resets
 *   every object through the helper, gives each one its own slice of 64 bytes
 *   times the second argument and clears one field.
 * Evidence: func_11FF40 and func_11FE90 are the memory allocators and
 *   receive the source-name string D_00279370 and line numbers. D_003EB468 is
 *   the free-list head, D_003EB46C the object array and D_003EB470 the
 *   capacity. What one object represents is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20F4B8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x20F4B8 */
struct Obj_20F4B8 {
    struct Obj_20F4B8 *next;
    char pad_04[0xC];
    char sub_10[0xB8];
    char *buf_C8;
    char pad_CC[8];
    int f_D4;
    char pad_D8[0x2330 - 0xD8];
};

extern char D_00279370[];
extern struct Obj_20F4B8 *D_003EB468;
extern struct Obj_20F4B8 *D_003EB46C;
extern int D_003EB470;
extern char *D_003EB474;

extern void *func_11FF40(int size, int a1, char *name, int id);
extern char *func_11FE90(int align, int size, int a2, char *name, int id);
extern void func_20F468(char *p);

static __inline__ void LinkFreeList(struct Obj_20F4B8 **head, struct Obj_20F4B8 *base, int cnt)
{
    struct Obj_20F4B8 *q;
    struct Obj_20F4B8 *last;

    q = base;
    last = q + cnt - 1;
    for (; q != last; q++) {
        q->next = q + 1;
    }
    base[cnt - 1].next = 0;
    *head = base;
}

void func_20F4B8(int a0, int a1)
{
    struct Obj_20F4B8 *p;
    struct Obj_20F4B8 *end;
    char *buf;

    D_003EB470 = a0;
    D_003EB46C = func_11FF40(a0 * 0x2330, 0, D_00279370, 0x37);
    D_003EB474 = func_11FF40(a0 * 12, 0, D_00279370, 0x38);
    LinkFreeList(&D_003EB468, D_003EB46C, D_003EB470);
    buf = func_11FE90(0x40, a0 * a1 * 64, 0, D_00279370, 0x3D);
    p = D_003EB46C;
    end = p + a0;
    for (; p != end; p++) {
        func_20F468(p->sub_10);
        p->buf_C8 = buf;
        p->f_D4 = 0;
        buf += a1 << 6;
    }
}
