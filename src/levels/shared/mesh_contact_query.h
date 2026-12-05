    int hit = 0;
    int more;

    if (func_1161A0(distance, &distance, contact->normal, &contact->surface,
                    origin, direction, D_00206D9C, reject_flags)) {
        hit = 1;
        contact->hit_kind = hit;
    }
    more = func_020DB0(distance, output, contact, origin, direction,
                     filter_mask, filter_value, reject_flags) != 0;
    return more | hit;
