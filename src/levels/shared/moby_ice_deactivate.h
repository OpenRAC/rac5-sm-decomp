    Rec *r;
    Target *t;
    Class *cls;
    Cfg *c;
    Sub *s;
    float f;
    Node *n;

    r = o->rec;
    if (r->w24 != 0) {
        n = &r->node;
        if (n->prev != 0) {
            n->prev->next = n->next;
            if (n->next != 0)
                n->next->prev = n->prev;
            n->prev = 0;
        }
        return;
    }
    t = r->target;
    if (t == 0) {
        return;
    }
    if (o->b45 != 0) {
        return;
    }
    cls = t->cls;
    if (cls->fn == 0) {
        return;
    }
    c = &MOBY_ICE_CONFIG;
    s = &c->sub;
    if (GetMode(c) >= 0 && GetMode(c) >= 2 && GetMode(c) == 2) {
        f = s->scale * 0.5f;
    } else {
        f = s->scale;
    }
    cls->fn(t, s->b, s->c, 0, f, 0, o);
