/*
 * USA FRONTEND.REL:0x026F40, retained C attempt. 1,204/1,224 bytes, 171/306
 * matching words with sdk991111 and the GNU EE assembler at -O2 -G0. First
 * difference +0x3C, branch displacement. Reopen with evidence for the
 * native dynamic_cast expansion and the lifetimes of the two qualified-type
 * pointers.
 * No matching credit.
 */
/* FRONTEND:0x026F40, 1224 bytes. Run-time type descriptor compatibility test (pointer/qualifier chain walk): converts both descriptor objects to their pointer or qualifier kinds, compares the cv flags level by level and returns the third argument when the types match, or the result of the target type's virtual conversion method. */
typedef void (*Getter)(void);
struct Obj;
typedef struct Tbl {
    short off;
    short pad2;
    Getter getter;
    int pad8;
    int padC;
    short adj;
    short pad12;
    void *(*fn)(void *self, struct Obj *a, int b, void *c, void *d, void *e);
} Tbl;
typedef struct Obj {
    int pad0;
    Tbl *tbl;
    struct Obj *p8;
    int flags;
} Obj;

extern int func_026878(Obj *a, Obj *b);
extern Obj *func_0275D0(void);
extern void func_026CF8(void);
extern void func_026ED8(void);
extern void func_027C28(void);
extern void func_027BB8(void);
extern void func_027AD8(void);
extern void *func_027520(Getter, Getter, int, void *, Getter, void *);

#define DCASTD(r, p, T) \
    { \
        if ((p) == 0) \
            (r) = 0; \
        else \
            (r) = (Obj *)func_027520((p)->tbl->getter, T, 1, (char *)(p) + (p)->tbl->off, func_026ED8, (p)); \
    }
#define DCAST(r, p, T) \
    { \
        Obj *r_; \
        if ((p) == 0) \
            r_ = 0; \
        else \
            r_ = (Obj *)func_027520((p)->tbl->getter, T, 1, (char *)(p) + (p)->tbl->off, func_026ED8, (p)); \
        (r) = r_; \
    }

void *func_026F40(Obj *a, Obj *b, void *c)
{
    struct { void *p; int q; } R;
    Obj *t, *u, *v, *w, *z;
    int fa, fb, keep, from_const;

    if (func_026878(a, b))
        return c;
    R.p = 0;
    DCASTD(t, b, func_026CF8);
    if (t == 0) {
        DCAST(b, b, func_027C28);
        if (!b)
            goto done;
        DCAST(u, a, func_027C28);
        if (!u)
            goto done;
        b = b->p8;
        a = u->p8;
        DCAST(v, b, func_027BB8);
        fb = 0;
        if (v) {
            b = v->p8;
            fb = v->flags;
        }
        DCAST(v, a, func_027BB8);
        fa = 0;
        if (v) {
            a = v->p8;
            fa = v->flags;
        }
        from_const = fb & 1;
        keep = fa & 1;
        if (from_const > keep)
            goto done;
        if ((fb & 2) > (fa & 2))
            goto done;
        if (func_026878(a, b)) {
            R.p = c;
            goto done;
        }
        if (func_026878(a, func_0275D0())) {
            if (b == 0)
            {
                R.p = c;
                goto done;
            }
            w = (Obj *)func_027520(b->tbl->getter, func_027AD8, 1, (char *)b + b->tbl->off, func_026ED8, b);
            if (!w) {
                R.p = c;
                goto done;
            }
        }
        DCASTD(t, b, func_026CF8);
    }
    if (t) {
        R.p = t->tbl->fn((char *)t + t->tbl->adj, a, 1, c, 0, 0);
        goto done;
    }
    DCAST(b, b, func_027C28);
    if (!b)
        goto done;
    DCAST(a, a, func_027C28);
    if (!a)
        goto done;
    a = a->p8;
    b = b->p8;
    for (;;) {
        DCAST(v, b, func_027BB8);
        fb = 0;
        if (v) {
            b = v->p8;
            fb = v->flags;
        }
        DCAST(v, a, func_027BB8);
        fa = 0;
        if (v) {
            a = v->p8;
            fa = v->flags;
        }
        if ((fb & 1) > (fa & 1))
            goto done;
        if ((fb & 2) > (fa & 2))
            goto done;
        if (!keep) {
            if ((fb & 1) < (fa & 1))
                goto done;
            if ((fb & 2) < (fa & 2))
                goto done;
        }
        if (func_026878(a, b)) {
            R.p = c;
            break;
        }
        DCAST(a, a, func_027C28);
        DCASTD(b, b, func_027C28);
        if (!a)
            goto done;
        if (!b)
            goto done;
        a = a->p8;
        b = b->p8;
        if ((fa ^ 1) & 1)
            keep = 0;
    }
  done:
    return R.p;
}
