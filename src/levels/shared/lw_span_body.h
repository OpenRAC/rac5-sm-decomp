    const struct LWListRecord *end;
    const struct LWListRecord *span;
    int count;

    LW_SPAN_BEGIN(context, target);
    span = spans;
    end = spans + span_count;
    for (; span != end; span++) {
        int start;
        int selector;

        selector = span->selector;
        start = span->start;
        count = (int)(((unsigned int)span->limit - (unsigned int)start) * 0x38E38E39u) >> 4;
        if (count > 0) {
            LW_SPAN_SUBMIT(start, count, context, target, selector, mode);
        }
    }
    LW_SPAN_END(context, target);
