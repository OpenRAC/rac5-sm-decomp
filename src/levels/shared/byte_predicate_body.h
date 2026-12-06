    unsigned long result;
    if (BYTE_PREDICATE_CURRENT())
        return 0;
    result = 0;
    if (BYTE_PREDICATE_FIRST && BYTE_PREDICATE_SECOND) {
        int tested = !BYTE_PREDICATE_THIRD;
        result = tested;
    }
    return result;
