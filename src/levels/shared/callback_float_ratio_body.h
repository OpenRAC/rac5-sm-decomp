    Target *target = obj->target;
    State *state;

    func_03BE20(obj);
    state = target->state;
    if (state->value == 0.0f)
        return 1.0f;
    return state->value / func_0013E8();
