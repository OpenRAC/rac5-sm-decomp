/* RAC5 role
 * Symbol: func_13AED8
 * Name: CreateObjectPool
 * Kind: descriptive
 * Subsystem: Lightweight objects / Pool
 * Confidence: high
 * Behavior: Records the pool capacity, allocates the 0x2330-byte objects and
 *   a 12-byte-per-object side buffer, links the objects into a free list and
 *   stores its head. It then allocates a 64-byte-aligned buffer block, resets
 *   every object through the helper, gives each one its own slice of 64 bytes
 *   times the second argument and clears one field.
 * Evidence: func_0D4FE0 and func_0D4F30 are the memory allocators and
 *   receive the source-name string D_001732A8 and line numbers. D_002F5390 is
 *   the free-list head, D_002F5394 the object array and D_002F5398 the
 *   capacity. What one object represents is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x13AED8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x13AED8 */
struct Obj_20F4B8 {
    struct Obj_20F4B8 *next;
    char pad_04[0xC];
    char sub_10[0xB8];
    char *buf_C8;
    char pad_CC[8];
    int f_D4;
    char pad_D8[0x2330 - 0xD8];
};

extern char D_001732A8[];
extern struct Obj_20F4B8 *D_002F5390;
extern struct Obj_20F4B8 *D_002F5394;
extern int D_002F5398;
extern char *D_002F539C;

extern void *func_0D4FE0(int size, int a1, char *name, int id);
extern char *func_0D4F30(int align, int size, int a2, char *name, int id);
extern void func_13AE88(char *p);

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

void func_13AED8(int a0, int a1)
{
    struct Obj_20F4B8 *p;
    struct Obj_20F4B8 *end;
    char *buf;

    D_002F5398 = a0;
    D_002F5394 = func_0D4FE0(a0 * 0x2330, 0, D_001732A8, 0x37);
    D_002F539C = func_0D4FE0(a0 * 12, 0, D_001732A8, 0x38);
    LinkFreeList(&D_002F5390, D_002F5394, D_002F5398);
    buf = func_0D4F30(0x40, a0 * a1 * 64, 0, D_001732A8, 0x3D);
    p = D_002F5394;
    end = p + a0;
    for (; p != end; p++) {
        func_13AE88(p->sub_10);
        p->buf_C8 = buf;
        p->f_D4 = 0;
        buf += a1 << 6;
    }
}
