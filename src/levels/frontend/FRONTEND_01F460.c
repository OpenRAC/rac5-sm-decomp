/* FRONTEND:0x01F460 -- validates and opens a packed resource.
 * Returns the header address when valid, or zero when validation fails. */
extern void *memset(void *p, int c, unsigned int n);

typedef struct {
    int w0;
    unsigned int flags;
    int w8;
    unsigned int wC;
    int tab[1];
} Hdr;

typedef struct {
    Hdr *hdr;
    unsigned int count;
    int w8;
} Desc;

extern int func_01F150(void *p);
extern int func_01F338(void *p);

int func_01F460(Desc *d, int *p)
{
    unsigned int n;
    unsigned int i;
    unsigned int odd;
    unsigned int *fl;
    Hdr *r;

    memset(d, 0, 0xC);
    r = (Hdr *)p;
    if (func_01F150(r) != 0) {
        fl = &r->flags;
        d->hdr = r;
        n = r->wC;
        odd = r->flags & 1;
        d->count = n;
        p = &r->tab[0];
        if ((r->flags & 4) != 0) {
            r->flags |= 2;
        } else {
            d->w8 = 0;
            if (odd) {
                p = &r->tab[1];
            }
            if (func_01F338(d) == 0) {
                for (i = 0; i < n; i++) {
                    *p = (int)r + *p;
                    p += 2;
                }
                *fl |= 2;
            }
        }
    } else {
        r = 0;
    }
    return (int)r;
}
