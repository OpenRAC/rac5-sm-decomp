    switch (shape->kind) {
    case 5:
        func_080FE0(low->values, high->values, shape->center.values, shape->dimensions);
        break;
    case 0: {
        Vec3 *center = &shape->center;
        float base = shape->dimensions[0];
        float radius = sqrtf(LengthXZSquared(center)) + base;

        float bottom = center->coordinates.y - base;
        float upper;

        low->coordinates.x = -radius;
        low->coordinates.y = bottom;
        low->coordinates.z = -radius;
        upper = center->coordinates.y;
        high->coordinates.x = radius;
        upper += base;
        high->coordinates.z = radius;
        high->coordinates.y = upper;
        break;
    }
    case 4: {
        Vec3 *center = &shape->center;
        float base = shape->dimensions[0];
        float extension = shape->dimensions[1];
        float radius = sqrtf(LengthXZSquared(center)) + base;

        float bottom = center->coordinates.y - base;
        float upper;

        low->coordinates.x = -radius;
        low->coordinates.y = bottom;
        low->coordinates.z = -radius;
        upper = center->coordinates.y;
        high->coordinates.x = radius;
        upper += base;
        high->coordinates.z = radius;
        high->coordinates.y = upper + extension;
        break;
    }
    }
