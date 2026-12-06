    int matches = 0;
    char *fields = (char *)FIND_GADGET(first, fourth);
    int offset = index * 4;

    if (*(void **)(fields + offset + 0x30) == 0)
        goto finish;
    {
        void *expected;
        void **field;

        fields = (char *)FIND_GADGET(first, fourth);
        fields += 0x30;
        expected = STAT_ENTRY(second);
        field = (void **)(fields + offset);
        matches = (*field == expected);
    }
finish:
    return matches;
