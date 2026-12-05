    State *state = actor->state;

    func_1E7190(&state->effect, (int)actor, &D_002444F0);
    func_032890(state, (int)actor, state->linked, &state->velocity, D_00244488);
    func_1F0B48(state->blend, state->linked, actor,
                D_0024F950.amount / D_0024F950.duration, actor->y);
    func_1E1530(state, actor, D_00237D50, 0);
    func_1E2520(state, actor);
