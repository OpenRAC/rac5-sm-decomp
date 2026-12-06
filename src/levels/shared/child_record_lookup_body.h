    Record44 *rec;
    Record44 *rec_end;
    Record34 *c;
    Record34 *c_end;

    if (outer_key == 0)
        return 0;

    {
        rec = LOOKUP_TABLE->records;
        rec_end = rec + LOOKUP_TABLE->record_count;
        for (;;) {
            if (rec == rec_end)
                return 0;
            if (rec->key == outer_key)
                break;
            rec++;
        }
        c = rec->children;
        if (c == 0)
            return 0;
        c_end = c + rec->child_count;
        for (;;) {
            if (c == c_end)
                return 0;
            if (c->key == inner_key)
                break;
            c++;
        }
        LOOKUP_SELECTED = c;
        return 1;
    }
done:
    return 0;
