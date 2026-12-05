    LaserState *laser = obj->laser;
    Vec3 motion;
    Vec3 position;
    Vec3 increment;
    unsigned int i;

    if ((obj->flags & 1) == 0)
        return;
    if (obj->state == 1) {
        func_141C40(obj);
        return;
    }

    obj->timer += step;
    if (obj->timer >= 5.0f) {
        func_141B80(obj);
        return;
    }

    scale(&motion, &obj->axis, laser->speed * step);
    add(&obj->position, &obj->position, &motion);
    func_141690(obj);

    scale(&position, &obj->axis, -0.375f);
    add(&position, &obj->position, &position);
    scale(&increment, &obj->axis, 0.15f);
    for (i = 0; i < 5; ++i) {
        copy(&laser->units[i]->position, &position);
        add(&position, &position, &increment);
    }

    if (func_141748(obj) != 0)
        func_141B80(obj);
