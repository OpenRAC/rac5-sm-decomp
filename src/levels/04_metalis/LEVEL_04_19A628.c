/* RAC5 role
 * Symbol: func_19A628
 * Name: ActivateMicrobotToss
 * Kind: descriptive
 * Subsystem: Level 04 / MicrobotToss
 * Confidence: medium
 * Behavior: Prepares the object when it becomes active. It turns the stored
 *   offset of a group resource into a pointer and returns 0 if that fails. It
 *   then resolves two lists of up to four members, stores their counts, sets
 *   flag 0x20 on every member, and collects the resource's members whose class
 *   hash is 0xD25FE964. A second optional resource offset is resolved before
 *   it returns 1.
 * Evidence: The class callback table names this body MicrobotToss::activate;
 *   func_014810 converts list offsets to pointers and returns the number
 *   converted, using the load base D_002201B4. The meaning of flag 0x20 and of
 *   the matched class is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x19A628; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x19A628 */
typedef struct Obj Obj;

typedef struct Cls {
    char pad_00[0x24];
    unsigned int hash;
} Cls;

struct Obj {
    char pad_00[0x40];
    Cls *cls;
    char pad_44[0x20];
    unsigned int flags;
};

typedef struct Info {
    char pad_00[0x47];
    unsigned char n;
} Info;

typedef struct Res {
    char pad_00[0x40];
    int w40;
    char pad_44[0x10];
    Obj **members;
    Info *info;
} Res;

typedef struct Hdr {
    Obj *list0[4];
    Obj *list1[4];
    Res *res;
    char pad_24[0xC];
    Res *res2;
} Hdr;

typedef struct Rec {
    char pad_00[0x40];
    Obj *found[1];
    char pad_44[0x1C];
    unsigned char n;
    unsigned char b61;
    unsigned char c0;
    unsigned char c1;
} Rec;

typedef struct Owner {
    char pad_00[0x54];
    Hdr *hdr;
    Rec *rec;
} Owner;

extern int D_002201B4;

extern unsigned int func_014810(int *p, unsigned int n);

static __inline__ int Relocate(int *p)
{
    int v = *p;
    int ok;
    Res *t;

    if (v == 0) {
        ok = 0;
    } else {
        t = (Res *)(D_002201B4 + v);
        if (t->w40 == 0) {
            *p = 0;
            ok = 0;
        } else {
            *p = (int)t;
            ok = 1;
        }
    }
    return ok;
}

int func_19A628(Owner *o)
{
    Hdr *hdr;
    Rec *rec;
    Res *r;
    Obj **member;
    unsigned int i;
    unsigned int j;
    unsigned int n;

    hdr = o->hdr;
    rec = o->rec;
    if (!Relocate((int *)&hdr->res))
        return 0;
    rec->b61 = 0;
    rec->c0 = func_014810((int *)hdr->list0, 4);
    rec->c1 = func_014810((int *)hdr->list1, 4);
    for (j = 0; j < rec->c0; j++)
        hdr->list0[j]->flags |= 0x20;
    for (i = 0; i < rec->c1; i++)
        hdr->list1[i]->flags |= 0x20;
    rec->n = 0;
    r = hdr->res;
    n = r->info->n;
    for (i = 0; i < n; i++) {
        member = &r->members[i];
        if ((*member)->cls->hash == 0xD25FE964) {
            rec->found[rec->n] = *member;
            rec->n++;
        }
    }
    Relocate((int *)&hdr->res2);
    return 1;
}
