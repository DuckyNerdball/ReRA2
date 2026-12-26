// Called once per main executable, before the first guest instruction.
// Slot names are four ASCII bytes from the session-local battle catalog.
static bool skirmishPending;
static uint32_t battleSlot, battleDifficulty;
extern "C" int setBattle(uint32_t slot, uint32_t difficulty) {
    if (!slot || battleSlot || difficulty > 2) return 0;
    battleSlot = slot;
    battleDifficulty = difficulty;
    return 1;
}

template<void (*original)(X86*), uint32_t newGame, unsigned reg, uint32_t dispatch>
void battleMenu(X86 *c) {
    if (!battleSlot) return original(c);
    if (battleSlot == 11) {
        skirmishPending = true;
        c->r[reg] = 11;
        battleSlot = 0;
        c->eip = dispatch;
    } else c->eip = newGame;
}

template<void (*original)(X86*), uint32_t table, uint32_t difficulty, uint32_t proceed>
void battleFaction(X86 *c) {
    if (!battleSlot) return original(c);
    const auto entries = rd32(table), count = rd32(table + 12);
    for (uint32_t i=0; i<count; ++i) {
        const auto name = rd32(entries + i*4) + 0x24;
        if ((rd32(name) | 0x202020) != (battleSlot | 0x202020) || rd8(name+4)) continue;
        wr32(c->r[R_ESP]+0x14, i);
        wr32(difficulty, battleDifficulty);
        battleSlot = 0;
        c->eip = proceed;
        return;
    }
    __builtin_trap();
}

// The engine allocates its own player and registers it with the session.
// Suspend at the setup boundary so the host can supply validated game rules.
static X86 setupFrame;

template<void (*original)(X86*)>
void skirmishSetup(X86 *c) {
    if (!skirmishPending) return original(c);
    setupFrame=*c;
    c->r[R_EBX]=c->r[R_EDI]=0xffffffff;
    c->eip=0x20510;
}
template<void (*original)(X86*), uint32_t finish>
void skirmishFinish(X86 *c) {
    if (!skirmishPending) return original(c);
    skirmishPending=false;
    *c=setupFrame;
    wr32(c->r[R_ESP]+4,0x617);
    c->eip=finish;
}
