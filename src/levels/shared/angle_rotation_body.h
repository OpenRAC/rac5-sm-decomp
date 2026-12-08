    Quaternion rotation;
    Quaternion *entry;
    float amount_value = *amount;
    float period;
    float square;
    float phase;
    float turns;
    float angle;

    if (amount_value <= 0.0f)
        return;

    square = amount_value * amount_value;
    if (short_period != 0) {
        period = 6.2831855f;
        phase = period - square * period;
    } else {
        period = 18.849556f;
        phase = period - square * period;
    }
    turns = floorf(phase * 0.15915494f + 0.5f);
    angle = phase - turns * 6.2831855f;
    BUILD_ROTATION(&rotation, ROTATION_AXIS, angle);
    entry = (Quaternion *)ORIENTATION_ENTRY(0);
    COMBINE_ROTATION(entry, &rotation, entry);
