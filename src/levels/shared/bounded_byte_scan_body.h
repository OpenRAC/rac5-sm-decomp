    unsigned int i, limit;
    unsigned char seen;

    limit = 128u;
    if (count < 129u)
        limit = count;
    if (limit == 1)
        return 1;
    seen = 0;
    for (i = 0; i < limit; ++i) {
        if (SCAN_COUNT_REPEAT(base + i, 2) == 0) {
            ++seen;
        } else {
            break;
        }
    }
    return seen;
