    struct Ref *r;
    struct Ent *e;
    struct Obj *q;
    float d;
    int near;
    int same;

    r = p->r54;
    e = p->r58;
    if (r->b6 != 0) {
        return 0;
    }
    q = &DISTANCE_REFERENCE;
    d = DistSq(&q->fx, &p->fx);
    same = (e->b28 ^ p->b45) == 0;
    near = 1;
    if (!(d < DISTANCE_THRESHOLD)) {
        near = 0;
    }
    return Result(same, near);
