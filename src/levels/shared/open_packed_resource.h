    unsigned int n;
    unsigned int i;
    unsigned int odd;
    unsigned int *fl;
    Hdr *r;

    memset(d, 0, 0xC);
    r = (Hdr *)p;
    if (VALIDATE_RESOURCE_HEADER(r) != 0) {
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
            if (CHECK_RESOURCE_RELOCATION(d) == 0) {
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
