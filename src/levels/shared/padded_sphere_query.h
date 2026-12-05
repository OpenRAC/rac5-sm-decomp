    Vec3 d, local, hit, separation;
    Triangle *triangle, *end, *selected;
    int geometry;
    float scale_factor, inverse, inverse_squared;

    scale_factor = sqrtf(dot(&m->axis[0].vector, &m->axis[0].vector));
    subtract(&d, center, &m->origin);
    inverse = 1.0f / scale_factor;
    inverse_squared = inverse * inverse;
    radius *= inverse;
    local.x = dot(&d, &m->axis[0].vector) * inverse_squared;
    local.y = dot(&d, &m->axis[1].vector) * inverse_squared;
    local.z = dot(&d, &m->axis[2].vector) * inverse_squared;

    if (local.x + radius < box->low.x || local.y + radius < box->low.y ||
        local.z + radius < box->low.z || box->high.x < local.x - radius ||
        box->high.y < local.y - radius || box->high.z < local.z - radius)
        return 0;

    triangle = box->triangles;
    end = triangle + box->count;
    geometry = box->field_08;
    selected = 0;
    for (; triangle != end; triangle++) {
        if ((triangle->surface.flags & excluded) == 0 &&
            TEST_LOCAL_TRIANGLE(&hit, triangle, geometry, &local.x, radius) != 0) {
            subtract(&separation, &hit, &local);
            selected = triangle;
            radius = sqrtf(dot(&separation, &separation));
        }
    }
    if (selected != 0) {
        TRANSFORM_CONTACT_POINT(&position_out->x, &m->axis[0].vector.x, &hit.x);
        *radius_out = radius * scale_factor;
        TRANSFORM_CONTACT_NORMAL(normal_out, &m->axis[0].vector.x, &selected->face.normal);
        scale(normal_out, inverse);
        *surface_out = selected->surface;
        return 1;
    }
    return 0;
