    Node *n;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    rec = &o->model->records[o->model_index];
    n = o->proxy;
    base = o->flags & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->record_0C == 0) {
        fl = alt;
    }
    if (rec->record_10 != 0) {
        fl |= 0x100;
    }
    if (rec->record_14 != 0) {
        fl |= 0x200;
    }
    if (o->model->mode_3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x2000;
    if (MEASURE_PROXY_BOUNDS(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
