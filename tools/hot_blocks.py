"""Profile-guided dispatch for the offline browser build."""
import re
from hashlib import sha256

# Most frequently executed guest blocks during a sov05u.map draw sample.
HOT = {
    0x4861e7,0x4861ea,0x4861f4,0x48652e,0x48654f,0x4888c9,0x4888d9,0x488912,
    0x488928,0x488938,0x48b184,0x48b1bb,0x48b1d6,0x48b20e,0x48b21f,0x48b22d,
    0x548070,0x548084,0x54808b,0x5480a5,0x79816d,0x7981e8,
}


# SOV01T, 10,000 E2. Include complete loop bodies between sampled exits.
ARMY_HOT = {
    0x40abf0,0x40ac06,0x40ac0d,0x40ac12,0x40ac18,0x40ac1d,0x40ac1f,
    0x40ac24,0x40ac26,0x40ac37,0x40ac3f,0x40ac46,0x40ac4c,0x40ac63,0x40ac6e,
    0x40ac73,0x40ac7a,0x40ac80,0x40ce03,0x40ce07,0x4ce273,0x4ce277,
    0x594770,0x59477b,0x594781,0x5d3bd0,0x5d3bdb,0x5d3bdf,0x5d3bef,
    0x5d3bf7,0x5d3bfe,0x5d3c02,0x5d3c08,0x5d3c10,0x5d3c1e,0x5d3c23,
    0x6d2da4,0x6d2ed0,0x6d2ed4,0x6d2ed6,0x6d2edc,0x6d2ee4,0x6d2eea,
    0x6d2ef2,0x6d2efa,0x6d2f00,0x6d2f08,0x6d2f0e,
}


# SOV01T after draining 10,000 move orders. Only use addresses present
# in this translation, so smaller mission captures remain buildable.
MOVEMENT_HOT = {
    0x40aa81,0x40aa97,0x40aaab,0x40aac1,0x40ab4c,0x40ab78,0x40dc20,0x40dc27,
    0x40dc2c,0x40dc32,0x40dc41,0x40dc45,0x40ffb0,0x410240,0x41b270,0x41b27e,
    0x41b320,0x420d70,0x420d78,0x420d90,0x420da1,0x420dab,0x420dbd,0x420df5,
    0x42257b,0x422581,0x42258f,0x422b20,0x422b33,0x422b63,0x422b75,0x422b91,
    0x427110,0x427142,0x427152,0x427166,0x42716e,0x427180,0x4271a4,0x4271b4,
    0x4271ce,0x427210,0x42724b,0x42726a,0x42727b,0x427283,0x427287,0x4272a3,
    0x42735f,0x42764a,0x42765c,0x42767e,0x42769f,0x4276a8,0x4276e1,0x4276e8,
    0x4276f6,0x427704,0x427714,0x42772f,0x427757,0x427767,0x427786,0x42778e,
    0x4277a4,0x4277ac,0x4277bf,0x4277df,0x427814,0x427837,0x427848,0x42784f,
    0x42786c,0x4278c7,0x4278d0,0x4278d8,0x4278e5,0x4278fb,0x427912,0x427920,
    0x427929,0x42793e,0x427952,0x427957,0x42796c,0x427979,0x427987,0x42799c,
    0x4279a4,0x427a02,0x427a0a,0x427a2c,0x427a5a,0x427a7e,0x427a90,0x427a9c,
    0x427aa8,0x427ac5,0x427ad4,0x427af6,0x427afb,0x427b1a,0x427b1f,0x427b44,
    0x427b5f,0x427b61,0x427b67,0x427b83,0x427b87,0x427b8b,0x427b98,0x427baa,
    0x427bd7,0x427bf9,0x427bfe,0x427c22,0x427c47,0x427c62,0x427c64,0x427c6a,
    0x427c86,0x427c8a,0x427c96,0x427c9e,0x427d40,0x427d7f,0x427e03,0x427e09,
    0x427e2a,0x427e75,0x429dfc,0x429e6e,0x429e7e,0x429ec0,0x429ec8,0x429ff6,
    0x449e40,0x449e54,0x449e66,0x449e74,0x449ef4,0x449f0f,0x449f13,0x449f3f,
    0x449f58,0x449f5e,0x449fa4,0x453c40,0x45437f,0x461520,0x461537,0x461549,
    0x4615e2,0x4615f0,0x4615fe,0x46160c,0x461616,0x46161d,0x461622,0x46169f,
    0x463e90,0x468aae,0x4706c0,0x470db4,0x470dd5,0x470e74,0x476ac0,0x476acc,
    0x476b12,0x47a130,0x47a153,0x47c840,0x47c853,0x47c86c,0x47c87d,0x47c881,
    0x47c899,0x47c8a0,0x47c8b6,0x47c8d5,0x47c8da,0x47c8f2,0x47cf10,0x499fc0,
    0x499fce,0x499fe3,0x499ff8,0x49a014,0x49a019,0x49a01b,0x49a020,0x49a02e,
    0x49a041,0x49a04a,0x49a066,0x49a080,0x49a08d,0x49a0bd,0x49a0c6,0x49a0e2,
    0x4b8be0,0x4b8bed,0x4b8bfe,0x4b8c6a,0x4ba410,0x4ba42a,0x4ba43d,0x4ba457,
    0x4ba45d,0x4c8730,0x4c878c,0x4c8795,0x4c879d,0x4c87a5,0x4c87de,0x4c87ff,
    0x4c88d8,0x4c88f6,0x4c88fe,0x4c892e,0x4c8d00,0x4c8d0b,0x4c8d13,0x4ce260,
    0x4ce27f,0x4d8793,0x4d8797,0x4e5500,0x4e550b,0x4e5580,0x4e558b,0x4e5590,
    0x4e5594,0x4e5598,0x4e559e,0x4e55ae,0x4e55b3,0x4e55cb,0x4ea320,0x4ea32c,
    0x4ea334,0x4ea353,0x4f52b9,0x4f52d0,0x4f52f0,0x4f52ff,0x4f5310,0x503190,
    0x5031cd,0x5031f7,0x503239,0x503267,0x503277,0x50327e,0x5032ae,0x5032d0,
    0x5032ec,0x5032fb,0x503304,0x50333a,0x503344,0x50334d,0x50335a,0x50337c,
    0x50338a,0x5033bb,0x5033c5,0x5033de,0x5033e9,0x5033f1,0x5033fe,0x503405,
    0x503425,0x503441,0x503453,0x50345b,0x5034a0,0x5034ab,0x5034b4,0x5034bf,
    0x5034c4,0x5034cf,0x5034d4,0x5034df,0x5034f4,0x5034ff,0x503504,0x50350f,
    0x503514,0x50351f,0x5035db,0x5035e6,0x503603,0x50363e,0x503645,0x50364e,
    0x503662,0x503684,0x5036a7,0x50370f,0x50371a,0x503735,0x503741,0x503749,
    0x503756,0x50375d,0x503761,0x50377d,0x503784,0x50378f,0x50379c,0x5037a1,
    0x5037a6,0x5037e5,0x5037f9,0x503802,0x50380c,0x503813,0x50381d,0x5038a3,
    0x5038b7,0x5038c3,0x5038c7,0x5038cb,0x5038d2,0x503947,0x503951,0x503959,
    0x503988,0x503997,0x50399b,0x5039b2,0x5039bb,0x5039c7,0x5039cb,0x5039d9,
    0x5039de,0x503a1e,0x503a22,0x503a26,0x503a31,0x506950,0x509800,0x534931,
    0x534945,0x534953,0x5349c4,0x5349d0,0x548000,0x54802e,0x54a33b,0x54a38b,
    0x54a397,0x54a3a1,0x54a3b6,0x54a3cc,0x54a40b,0x54a413,0x54a41e,0x54a433,
    0x54a43b,0x54a448,0x54a456,0x54a45e,0x54a46d,0x54a4a4,0x54a4ab,0x54a4c6,
    0x54a4d8,0x54a518,0x54a531,0x54a537,0x54a65e,0x54a68f,0x54a696,0x54a6a7,
    0x54a6ca,0x54a6dc,0x54a6fd,0x54aad4,0x54aada,0x54fab0,0x54fad9,0x54fae3,
    0x55a280,0x55a2bb,0x55a2c3,0x55a2e8,0x55a2f2,0x55a740,0x55a75a,0x55a785,
    0x55a79d,0x55a7b8,0x55a7d2,0x55a7dd,0x5d4810,0x5d4859,0x5d4e40,0x5d5450,
    0x5d5466,0x5d5477,0x62fca0,0x62fcb4,0x6a4f95,0x6a4fad,0x6a6aed,0x6a6b38,
    0x6a6b56,0x6a6b90,0x6a6ba7,0x6a8d40,0x6a8d58,0x6a8d64,0x6a8d73,0x6a8d80,
    0x6a8dac,0x6a8db9,0x6a8de3,0x6a8df1,0x6a8e1d,0x6a8e28,0x6a8e52,0x6a8e5d,
    0x6a8e87,0x6a8e91,0x6a8ebd,0x6a8ec8,0x6a8ef2,0x6a8efd,0x6a8f29,0x6a8f34,
    0x6a8f43,0x6a8f50,0x6a8f7c,0x6a8f89,0x6a8fb3,0x6a8fc1,0x6a8fed,0x6a8ff8,
    0x6a9022,0x6a902d,0x6a9057,0x6a9062,0x6a908e,0x6a9099,0x6a90c3,0x6a90cd,
    0x6a90f9,0x6a90ff,0x6a9106,0x6a9dcf,0x6aa0af,0x6aa0bf,0x6aa15b,0x6aab69,
    0x6c12c0,0x6c16f0,0x6c1704,0x6c170e,0x6c1715,0x6c1760,0x6c176a,0x6c176f,
    0x6c177b,0x6c178f,0x6c17a8,0x6c17da,0x6c17e2,0x6c6130,0x6c618f,0x6c61b6,
    0x6c61c1,0x6c61c7,0x6c61d2,0x6c620d,0x6c6219,0x6c6221,0x6c622b,0x6c6235,
    0x6c623c,0x6c6241,0x6c624b,0x6c62a2,0x6c62b1,0x6c62ce,0x6c6363,0x6c7182,
    0x6c7197,0x6c7430,0x6cd670,0x6cd678,0x6cd67c,0x6cd681,0x6d8540,0x6d8554,
    0x6d855f,0x6d857e,0x6d8589,0x6d8590,0x6d85a0,0x6d85ab,0x6d85b2,0x6d85c9,
    0x6d85d6,0x6df5c0,0x6df680,0x6e47a0,0x6e47b3,0x6e47c5,0x6e4b00,0x6eccd0,
    0x6eccdf,0x713420,0x713435,0x719ed9,0x71dea0,0x733a90,0x733a9a,0x733aa7,
    0x77f110,0x77f12b,0x798c5b,0x798c6d,0x798cb9,
}


# SOV01 object removal walks the abstract object list. The infantry handler
# calls each base implementation. Guard every virtual call and return by
# the EIP computed by the translated block, including uncommon receivers.
ARMY_RANGES = (
    (0x41ba10,0x41ba32), (0x781d68,0x781f00),  # Object sorting on load.
    (0x674ea0,0x674fef),  # Common to fresh and resumed SOV01 loading.
    (0x4c8460,0x4c86c9), (0x501cb0,0x501cd8), (0x636ba0,0x636be9),
    (0x6d2d10,0x6d3038), (0x468a70,0x468a8a),
)
DETACH_EDGES = {
    0x6ecc07:0x501cb0, 0x501cd5:0x6ecc17, 0x4c86b6:0x501cc3, 0x4c86c1:0x501cc3,
    0x6d3030:0x4c8478, 0x636be5:0x6d2d28, 0x636bda:0x6d2d28, 0x5d3c08:0x636bb4,
    0x6d2e9d:0x41b410, 0x41b410:0x6d2ea7,
}


def army_blocks(parts):
    points = set(DETACH_EDGES) | set(DETACH_EDGES.values())
    return ARMY_HOT | {pc for pcs in parts.values() for pc in pcs
                       if pc in points or pc in MOVEMENT_HOT or any(a<=pc<b for a,b in ARMY_RANGES)}


# RA2 ALL12S edge scrolling and Yuri ALL07SMD redraw, sampled at slice boundaries.
# Include intermediate branch targets so pixel loops stay inside the dispatcher.
# Each list is in forward execution order, with only the loop head as
# a backedge. Unexpected exits and smaller budgets use normal dispatch.
RA2_PIXEL_LOOPS = (
    (0x4744dc,0x4744e9,0x4744ec),
    (0x4861e7,0x4861ea,0x4861f4),
    (0x48b184,0x48b197,0x48b1bb,0x48b1d6,0x48b20a,0x48b20e,0x48b211,
     0x48b21c,0x48b21f,0x48b22a,0x48b22d),
)

PIXEL_LOOPS = (
    (0x4912da,0x4912e4,0x4912d7),
    (0x494bb9,0x494bc9,0x494bd7,0x494c02,0x494c15,0x494c18,0x494c25,0x494c28),
    (0x498094,0x4980a7,0x4980cb,0x4980e6,0x49811a,0x49811e,0x498121,0x49812c,0x49812f,0x49813a,0x49813d),
    (0x492d40,0x492d4e,0x492d53,0x492d66,0x492d71,0x492d74),
    (0x756b29,0x756b33,0x756b56),
    (0x7dfa93,),
)

YURI_HOT = {pc for loop in PIXEL_LOOPS for pc in loop} | {
    0x494baa,0x498098,
    0x5657a0,0x5657b4,0x5657bb,0x5657c8,0x5657d5,
    0x568300,0x56831a,0x568324,0x56832a,0x568337,
    0x7dfa1b,0x7dfa2d,0x7dfa3d,0x7dfa53,0x7dfa60,0x7dfa79,0x7dfa80,0x7dfabe,
}


# SUNLIGHT's base uses both the lighting overlay and transparent sprite
# runs heavily. These loops use only integer state, like PIXEL_LOOPS.
OMEGA_PIXEL_LOOPS = (
    (0x7def2d,0x7def33,0x7defa8),
    (0x49185e,0x491869,0x49187f,0x491894),
)
OMEGA_PIXEL_PCS = frozenset(pc for loop in OMEGA_PIXEL_LOOPS for pc in loop)
OMEGA_PIXEL_DIGEST = 'ec514da7f9c74f31540ee8d309b8ee7db0b9268d42c03d4ea55a48667a2c558e'


# Sampled on MO 3.3.6 AREDDAWN during initialization and in the field.
# Route the original blocks through hot dispatch. Never inline a callback
# bridge, its private alias, or a program entry intercepted by the launcher.
OMEGA_RANGES = (
    (0x6cbca0,0x6cbd09), (0x6cbe9d,0x6cbe9e),
    (0x4bbb4e,0x4bbbfc), (0x7c8d20,0x7c8d73), (0x7c8deb,0x7c8df0),
    (0x3164910,0x316499a), (0x3164c10,0x3164c47), (0x3164d7c,0x3164da5),
    (0x7de3c0,0x7de400), (0x55be87,0x55beab), (0x6551de,0x6551f5),
    (0x4e0563,0x4e056f), (0x47f226,0x47f250),
    (0x437889,0x437970), (0x69e580,0x69e5c0), (0x69e7e0,0x69e829),
    (0x6d981a,0x6d9a40), (0x71d238,0x71d290), (0x40acd0,0x40ad60),
)


# Common path across an empty diagonal in the tactical view.
# Each branch and return is checked against the original next PC.
OMEGA_DIAGONAL = (
    0x6d7a1e,0x568300,0x56831a,0x568324,0x56832a,0x568337,0x6d7a2d,
    0x6d7a35,0x5657a0,0x5657b4,0x5657bb,0x5657d5,0x6d7a44,
    0x485020,0x5fdd20,0x5fddd5,0x48502b,0x485030,0x6d7a4d,0x6d7bb8,
)


def omega_blocks(parts):
    pcs = set().union(*parts.values())
    selected = {pc for pc in pcs if any(start <= pc < end for start,end in OMEGA_RANGES)}
    if pcs.issuperset(OMEGA_PIXEL_PCS) and not any(pc+0x5000000 in pcs for pc in OMEGA_PIXEL_PCS):
        selected.update(OMEGA_PIXEL_PCS)
    if pcs.issuperset(OMEGA_DIAGONAL):
        selected.update(OMEGA_DIAGONAL)
    if OMEGA_AUDIO_PCS <= pcs and not any(pc+0x5000000 in pcs for pc in OMEGA_AUDIO_PCS):
        selected.update(OMEGA_AUDIO_PCS)
    return {pc for pc in selected | YURI_HOT if pc+0x5000000 not in pcs}


def replace_once(text, before, after):
    if text.count(before)!=1:
        raise ValueError('unexpected translation template: '+before)
    return text.replace(before,after)


def chained_targets(body, pc, army):
    targets = {int(t,16) for t in re.findall(r'recomp_jump\(c, 0x([0-9a-f]+)u\)',body)}
    if army:
        targets.update(int(t,16) for t in re.findall(r'recomp_call\(c, 0x([0-9a-f]+)u\)',body))
        if pc in DETACH_EDGES:
            targets.add(DETACH_EDGES[pc])
    return targets


# Common straight-line portions of the SOV01 infantry removal path.
# Keep the variable-length reference scan between them in the dispatcher.
ARMY_TRACES = (
    # Infantry path checks frequently call the same virtual getter in
    # succession. Check the actual callee and return PC at each call.
    (
        0x503453,0x50345b,
        0x5034a0,0x594770,0x594781,0x5034ab,
        0x5034b4,0x594770,0x594781,0x5034bf,
        0x5034c4,0x594770,0x594781,0x5034cf,
        0x5034d4,0x594770,0x594781,0x5034df,
        0x5034f4,0x594770,0x594781,0x5034ff,
        0x503504,0x594770,0x594781,0x50350f,
        0x503514,0x594770,0x594781,0x50351f,
        0x5035db,0x594770,0x594781,0x5035e6,0x503603,
    ),
    (0x50370f,0x594770,0x594781,0x50371a,0x503735),
    # The sort calls a comparator indirectly. Guard its identity before
    # entering it, and its return address before resuming either scan.
    (0x781ddc,0x781de9,0x41ba10,0x41ba23,0x781dee),
    (0x781df4,0x781dfb,0x41ba10,0x41ba23,0x781e00),
    (0x781eb8,0x781ebc,0x41ba10,0x41ba23,0x781ec1),
    (
        0x6ecc07,0x501cb0,0x4c8460,0x6d2d10,0x636ba0,0x5d3bd0,0x5d3bef,
        0x5d3bf7,0x5d3c08,0x636bb4,0x636bc0,0x636bda,0x636be5,0x6d2d28,
        0x6d2d2c,0x468a70,0x468a78,0x468aae,0x6d2d38,0x6d2d4e,0x6d2d5e,
        0x6d2da4,0x6d2e76,0x6d2e88,0x6d2e9d,0x41b410,0x6d2ea7,0x6d2ec5,
    ),
    (
        0x6d2edc,0x6d2eea,0x6d2ef2,0x6d2f00,0x6d2f0e,0x6d2f1e,0x6d2f2e,
        0x6d2f3e,0x6d2f4c,0x6d2f5a,0x6d2ff0,0x4ce260,0x4ce27f,0x6d300a,
        0x6d3030,0x4c8478,0x4c848a,0x4c84aa,0x4c84c9,0x4c84d3,0x4c84f1,
        0x4c8501,0x4c850f,0x4c85b9,0x4c8619,0x4c866d,0x4c86c1,0x501cc3,
        0x501cd5,0x6ecc17,
    ),
)


# The first comparison is already part of 6d2ec5. Only the all-miss path
# writes exclusively to the guest stack. Keep the exact translated bodies
# pinned: changed code or an incomplete capture uses ordinary dispatch.
DETACH_MISS = (ARMY_TRACES[-2] + (0x6d2ed6,) + (0x6d2ed0,0x6d2ed6)*7 + ARMY_TRACES[-1])
DETACH_DIGEST = '05ed917f4efe7be469ae1f3430ee0cb2d869b7471853b35edbd9e9c95f082c83'


PATH_CHECK = ARMY_TRACES[0][2:]
PATH_DIGEST = '7061bb8d5631e8dd2ad8f6adc57cc739dd1866c64c4cb5db4459bdb93b29527c'


def path_check(bodies):
    if not set(ARMY_TRACES[0] + (0x59477b,)) <= bodies.keys():
        return ''
    source = ''.join(bodies[pc] for pc in ARMY_TRACES[0]) + bodies[0x59477b]
    if sha256(source.encode()).hexdigest() != PATH_DIGEST:
        return ''
    # All eight getter calls use the same slot and read only the object.
    # A return address aliasing either read region could change later calls.
    return """
static inline int path_check(X86 *c, uint32_t &last) {
    const uint32_t obj=c->r[5], sp=c->r[4];
    if(sp<0x10004 || sp>GUEST_SIZE)return false;
    auto separate=[sp](uint32_t a,uint32_t n){
        return a>=0x10000 && a<=GUEST_SIZE-n && (a>=sp || a+n<=sp-4);
    };
    if(!separate(obj,0x5ac))return false;
    const uint32_t vt=rd32(obj);
    if(!separate(vt,0x170) || rd32(vt+0x16c)!=0x594770)return false;
    uint32_t kind=rd32(obj+0x98);
    // The fallback block includes RET, so both getter paths cost two blocks.
    if(kind==0xffffffffu)kind=rd32(obj+0xa0);
    c->r[0]=kind; c->r[1]=obj; c->r[2]=vt;
    // Each test overwrites all arithmetic flags. Execute the actual final
    // compare and leave the last call's return address on the guest stack.
    switch(kind){
        case 7: last=0x5034ab; wr32(sp-4,last); hot_005034ab(c); return 4;
        case 8: last=0x5034bf; wr32(sp-4,last); hot_005034bf(c); return 8;
        case 9: last=0x5034cf; wr32(sp-4,last); hot_005034cf(c); return 12;
        case 17: last=0x5034df; wr32(sp-4,last); hot_005034df(c); return 16;
        case 11: last=0x5034ff; wr32(sp-4,last); hot_005034ff(c); return 20;
        case 25: last=0x50350f; wr32(sp-4,last); hot_0050350f(c); return 24;
        case 5: last=0x50351f; wr32(sp-4,last); hot_0050351f(c); return 28;
    }
    wr32(sp-4,0x5035e6);
    hot_005035e6(c);
    hot_00503603(c);
    last=0x503603;
    return 33;
}
"""


def detach_miss(bodies):
    if not set(DETACH_MISS) <= bodies.keys():
        return ''
    source = ''.join(bodies[pc] for pc in sorted(set(DETACH_MISS)))
    if sha256(source.encode()).hexdigest() != DETACH_DIGEST:
        return ''
    # The common case makes no object writes. Check the read set before
    # committing the stack effects. In particular, nested calls must not
    # observe the spill area as part of an object, vector or vtable.
    return """
static inline bool detach_miss(X86 *c) {
    const uint32_t sp=c->r[4], target=c->r[6], flag=c->r[7], index=c->r[5];
    if(!(flag&255) || !target || sp<0x10000u+136 || sp>GUEST_SIZE)return false;
    auto separate=[sp](uint32_t a,uint32_t n){
        return a>=0x10000u && a<=GUEST_SIZE-n && (a>=sp || a+n<=sp-136);
    };
    if(!separate(0xac0d64,16))return false;
    const uint32_t entry=rd32(0xac0d64)+index*4;
    if(!separate(entry,4))return false;
    const uint32_t obj=rd32(entry);
    if(!separate(obj,0x5ac) || obj==target)return false;
    const uint32_t vt=rd32(obj);
    if(!separate(vt,0xc4) || rd32(vt+0x28)!=0x501cb0 ||
       rd32(vt+0xc0)!=0x41b410)return false;
    // 5d3bd0, 636bb4, 468a70: one nonmatching vector member.
    const uint32_t members=rd32(obj+0xcc);
    if(rd32(obj+0x34)==target || rd32(obj+0x30)==target ||
       rd32(obj+0xd0)!=1 || !separate(members,4) ||
       rd32(members)==target || rd32(obj+0xfc))return false;
    // 6d2d38 through 6d3030. The eight slots all take the no-store edge.
    auto ref=[obj,target](uint32_t offset){return rd32(obj+offset)==target;};
    if(ref(0x23c) || ref(0x20c) || ref(0x228) || ref(0x22c) ||
       ref(0x1b4) || rd8(obj+0x170))return false;
    for(unsigned i=0;i<8;i++)if(ref(0x25c+i*4))return false;
    if(ref(0x27c) || ref(0x3f8) || ref(0x1b0) || rd32(obj+0x230) ||
       rd32(obj+0x238) || rd32(obj+0x208) || ref(0x384) || ref(0x108) ||
       rd32(obj+0x3b8) || rd32(obj+0x3d0))return false;
    const uint32_t list=rd32(obj+0x3c0);
    if(!separate(list,0x14) || rd32(list+0x10)!=0x4ce260)return false;
    // 4c8478 and 501cc3. Non-empty lists take the ordinary path.
    if(ref(0x4c4) || rd32(obj+0x580) || ref(0x4c8) || ref(0x498) ||
       ref(0x494) || ref(0x4bc) || rd32(obj+0x4ac) || rd32(obj+0x488) ||
       ref(0x5a8))return false;
    // Preserve even the popped words left by the translated calls, including
    // the three words overwritten by the final vector search. Leave the two
    // 12-byte SUB ESP local areas untouched.
    const uint32_t a=c->r[3];
    wr32(sp-4,flag); wr32(sp-8,target); wr32(sp-12,0x6ecc17);
    wr32(sp-16,target); wr32(sp-20,flag); wr32(sp-24,flag);
    wr32(sp-28,target); wr32(sp-32,0x501cc3);
    wr32(sp-48,a); wr32(sp-52,index); wr32(sp-56,obj);
    wr32(sp-60,target); wr32(sp-64,target); wr32(sp-68,target);
    wr32(sp-72,0x4c8478);
    wr32(sp-88,flag); wr32(sp-92,index); wr32(sp-96,obj);
    wr32(sp-100,target); wr32(sp-104,sp-64); wr32(sp-108,0x6d300a);
    wr32(sp-112,obj+0x3c0);
    wr32(sp-116,flag); wr32(sp-120,obj); wr32(sp-124,target);
    wr32(sp-128,flag); wr32(sp-132,target); wr32(sp-136,0x636bb4);
    c->r[1]=c->r[2]=0;
    // The original loop tail sets EAX, EBP, EIP and all arithmetic flags.
    hot_006ecc17(c);
    return true;
}
"""


SCAN_BLOCKS = (0x6d2ed0,0x6d2ed4,0x6d2ed6,0x4ce273,0x4ce277)
SCAN_DIGEST = 'f66fcf55aefa6495967c2ae75c3808b0ec68a52effc5eaf412f5f13b39eb45a8'


# Skip only unsuccessful probes, leaving a real CMP for the flags and exit.
FIND_PREFIX = """
        while(i<=8189 && cpu.r[0]+1u<cpu.r[2] && cpu.r[0]<0x7fffffffu &&
              cpu.r[2]<=0x7fffffffu && rd32(cpu.r[1])!=cpu.r[6]){
            ++cpu.r[0]; cpu.r[1]+=4; i+=2;
        }
"""
OMEGA_FIND = (0x4e0563,0x4e0567)
OMEGA_FIND_DIGEST = 'c346098a4299fcf00656a6126a76f2cfcc8b6a13eb41bceaedfbf0cf41e502b4'


def reference_scans(bodies):
    if not set(SCAN_BLOCKS) <= bodies.keys():
        return {}
    source = ''.join(bodies[pc] for pc in SCAN_BLOCKS)
    if sha256(source.encode()).hexdigest() != SCAN_DIGEST:
        return {}
    # Consume only complete pairs whose successor is the same comparison.
    # Always leave at least one block for the original CMP so it overwrites
    # all flags, selects the exit and records the correct yielding PC.
    return {
        0x6d2ed0: """
        while(i<=8189 && cpu.r[1]>1 && cpu.r[1]<=8){
            if(rd32(cpu.r[0])==cpu.r[5])wr32(cpu.r[0],cpu.r[7]);
            cpu.r[0]+=4; --cpu.r[1]; i+=2;
        }
""",
        0x4ce273: FIND_PREFIX,
    }


# During the eight-tick infantry replans, fuse the ordinary ground cell
# lookup and the neighbor region-index calculation across their returns.
# Keep all guest blocks, including stack traffic and out-of-map branches.
# Frequent indirect calls and returns sampled while testing a neighboring
# cell in SOV01T. These are predictions only: dispatch still checks the
# translated EIP and the remaining slice before every direct transfer.
PATH_LINKS = {
    0x427814:(0x503190,), 0x5039de:(0x427837,),
    0x47a153:(0x5031f7,0x50327e), 0x476b12:(0x503277,),
    0x5032d0:(0x4c8730,), 0x4c892e:(0x5032ec,), 0x55a7dd:(0x50335a,),
    0x50363e:(0x509800,), 0x50380c:(0x509800,), 0x509800:(0x503645,0x503813),
    0x4e558b:(0x6c7430,), 0x6c7430:(0x4e5590,), 0x4e5598:(0x503741,),
    0x50381d:(0x5038a3,), 0x5038b7:(0x71dea0,), 0x71dea0:(0x5038c3,),
    0x6d857e:(0x6c12c0,), 0x6c12c0:(0x506950,), 0x506950:(0x6d8589,0x6c170e),
    0x713435:(0x6d855f,), 0x6df5c0:(0x6d8590,),
}


PATH_TRACES = (
    (0x4271ce,0x548070,0x548084,0x54808b,0x5480a5,0x427210,0x42724b),
    (0x42769f,0x4276e8,0x427704,0x427714,0x42772f,0x427757,
     0x54fab0,0x54fad9,0x54fae3,0x427767),
)


# A forward-only neighborhood of translated blocks. Insert the virtual
# helper between its call and continuation so its return is forward too.
NEIGHBOR = tuple(sorted(pc for pc in MOVEMENT_HOT if 0x42769f <= pc <= 0x427757)) + (
    0x54fab0, 0x54fad9, 0x54fae3,
) + tuple(sorted(pc for pc in MOVEMENT_HOT if 0x427767 <= pc <= 0x427814))


# Straight-line portions of the infantry passability check. Keep the two
# invocations of the same helper distinct, including their return addresses.
INFANTRY_PREFIX = (
    0x503190,0x5031cd,0x47a130,0x47a153,0x5031f7,0x503239,0x503267,
    0x476ac0,0x476acc,0x548070,0x548084,0x54808b,0x5480a5,0x476b12,
    0x503277,0x47a130,0x47a153,0x50327e,0x5032ae,0x5032d0,
    0x4c8730,0x4c878c,0x4c8795,0x4c879d,0x4c87a5,0x4c87de,0x4c87ff,
    0x4c88d8,0x4c88f6,0x4c88fe,0x4c892e,0x5032ec,0x5032fb,0x503304,
    0x50333a,0x503344,0x50334d,0x55a740,0x55a75a,0x55a785,0x55a79d,
    0x55a7b8,0x55a7d2,0x55a7dd,0x50335a,0x50337c,0x503425,0x503441,
)
INFANTRY_OCCUPANT = ARMY_TRACES[0] + (
    0x50363e,0x509800,0x503645,0x50370f,0x594770,0x594781,0x50371a,
    0x503735,0x4e5580,0x4e558b,0x6c7430,0x4e5590,0x4e5594,0x4e5598,
    0x503741,0x50380c,0x509800,0x503813,0x50381d,0x5038a3,0x5038b7,
    0x71dea0,0x5038c3,
)

# These translations use only GPRs, EIP and arithmetic flags. Recheck the
# bodies before using a partial register file. Guest stores remain immediate.
INFANTRY_CELL = INFANTRY_OCCUPANT + (0x5038cb,)
INFANTRY_NEXT = (0x5038d2,)
# Stop before the floating-point comparison at 0x503959.
INFANTRY_END = (0x503947, 0x503951)
INFANTRY_PCS = set(INFANTRY_PREFIX + INFANTRY_CELL + INFANTRY_NEXT + INFANTRY_END)
INFANTRY_DIGEST = '9ef2b4033fb735fe281ff731a04408ceb0e637edeb76e5990ec5d710420b4317'


def register_trace(trace, occupants=False):
    # Keep registers live through the occupant list. Every segment has
    # a fixed upper bound, including when a guest list contains a cycle.
    name = f'infantry_{trace[0]:08x}'
    lines = [f'static __attribute__((noinline)) int {name}(X86 *state, uint32_t &last, int budget) {{',
             'X86 local;', 'constexpr auto bytes=__builtin_offsetof(X86,eflags_df);',
             '__builtin_memcpy(&local,state,bytes);', 'int count=0;']

    def segment(pcs):
        lines.append(f'if(count+{len(pcs)}>budget) goto done;')
        for pc in pcs:
            lines.append(f'if(local.eip!={pc}) goto done;')
            lines.append(f'hot_{pc:08x}(&local); last={pc}; ++count;')

    segment(trace)
    if occupants:
        lines.append('for(;;) {')
        segment(INFANTRY_CELL)
        lines.append(f'if(local.eip!={INFANTRY_NEXT[0]}) break;')
        segment(INFANTRY_NEXT)
        lines.append('}')
        segment(INFANTRY_END)
    lines.extend(['done:', '__builtin_memcpy(state,&local,bytes);', 'return count;', '}'])
    case = f'if(i<={8192-len(trace)}) {{i+={name}(&cpu,previous,8192-i)-1; continue;}}'
    return '\n'.join(lines), case


# Each input byte produces two samples. The compiler can eliminate flag
# stores between adjacent tests. Keep the guest stack and indirect returns.
AUDIO_LOOPS = ((0x40aa97, 0x40aaab, 0x40aac1), (0x40ab4c, 0x40ab5e, 0x40ab78))
AUDIO_PCS = {pc for pc in ARMY_HOT if 0x40abf0 <= pc <= 0x40ac7a} | set(sum(AUDIO_LOOPS, ()))
AUDIO_DIGEST = '8281680bd70c7f95f2d9a9f4f270dcea10a37ee8ff87846e1bcf8aa8371e206e'


# The two ADPCM decoders have the same control flow. MO moves the code
# by 0xe0 bytes and uses different step and index tables. Check the entire
# translation, including both callers, before sharing the optimized loops.
AUDIO_GROUP_PCS = (0x40aa81,0x40aad2,0x40ab15,0x40ab25,0x40ab2f,0x40ab8f,0x40abad)
OMEGA_AUDIO_PCS = {pc+0xe0 for pc in AUDIO_PCS.union(AUDIO_GROUP_PCS)}
OMEGA_AUDIO_DIGEST = '39109586f39c060a37c4e3dc273f3badd97b5ea26ead8c860e4f4d26dc357e15'


def omega_audio_layout(code):
    # Relocate only the guest PCs and generated helper names in this template.
    code = re.sub(r'(0x|hot_00|audio_00)(40a[abc][0-9a-f]{2})',
                  lambda m: m[1]+format(int(m[2],16)+0xe0,'x'), code)
    return code.replace('0x7ccfe0','0x816518').replace('0x7cd020','0x816558')


AUDIO_GROUPS=r"""
template<bool stereo>
static int audio_groups(X86 *c,uint32_t &last,int budget){
    constexpr unsigned channels=stereo?2:1, worst=stereo?172:85;
    const uint32_t sp=c->r[4], obj=c->r[6], src=c->r[5];
    if(budget<int(worst) || sp<0x1000c || sp>GUEST_SIZE-32 ||
       obj<0x10000 || obj>GUEST_SIZE-0xc4)return 0;
    if(stereo && (c->r[0]!=2 || rd32(obj+0xa4)!=2))return 0;
    const uint32_t left=rd32(sp+(stereo?16:20)),offset=rd32(obj+0x94);
    const uint32_t dst=rd32(obj+0x90)+offset;
    if(!left || left>0x7fffffff)return 0;
    uint32_t count=stereo?(left+7)/8:left;
    if(count>budget/worst)count=budget/worst;
    const uint32_t bytes=count*channels*4;
    if(src<0x10000 || src>GUEST_SIZE-bytes || dst<0x10000 || dst>GUEST_SIZE-4*bytes)return 0;
    auto apart=[](uint32_t a,uint32_t n,uint32_t b,uint32_t m){return a+n<=b || b+m<=a;};
    auto safe=[&](uint32_t a,uint32_t n){
        return apart(a,n,src,bytes) && apart(a,n,0x7ccfe0,64+89*4);
    };
    if(!safe(sp-12,44) || !safe(obj,0xc4) || !safe(dst,bytes*4) ||
       !apart(sp-12,44,obj,0xc4) || !apart(sp-12,44,dst,bytes*4) ||
       !apart(obj,0xc4,dst,bytes*4))return 0;
    if(rd32(obj+0xb8)>88 || (stereo && rd32(obj+0xc0)>88))return 0;

    // Earlier groups leave only channel states, PCM, counters and stack
    // scratch behind. Execute the final byte normally to restore all flags,
    // scratch, and the last guest PC, including the outer-loop backedge.
    int blocks=(count-1)*(stereo?4:1)+(stereo?2:0);
    for(unsigned channel=0;channel<channels;++channel){
        const uint32_t state=obj+0xb4+8*channel;
        uint32_t sample=rd32(state), index=rd32(state+4);
        for(unsigned g=0;g<count;++g){
            for(unsigned j=0;j<4;++j){
                const unsigned pos=(g*channels+channel)*4+j;
                if(pos+1==bytes)break;
                uint32_t data=rd8(src+pos);
                blocks+=3;
                for(unsigned k=0;k<2;++k,data>>=4){
                    const unsigned bits=data&15;
                    const int32_t step=rd32(0x7cd020+index*4);
                    uint32_t delta=uint32_t(step>>3);
                    if(bits&1)delta+=uint32_t(step>>2);
                    if(bits&2)delta+=uint32_t(step>>1);
                    if(bits&4)delta+=uint32_t(step);
                    sample+=(bits&8)?0u-delta:delta;
                    if(int32_t(sample)>32767)sample=32767;
                    if(int32_t(sample)<-32768)sample=0xffff8000u;
                    wr16(dst+2*((g*8+j*2+k)*channels+channel),sample);
                    index+=rd32(0x7ccfe0+bits*4);
                    blocks+=int32_t(index)<0?8:9;
                    if(int32_t(index)<0)index=0;
                    else if(index>88)index=88;
                }
            }
        }
        wr32(state,sample);wr32(state+4,index);
    }
    wr32(obj+0x94,offset+16*channels*(count-1));
    c->r[5]=src+bytes-1;
    c->r[7]=dst+bytes*4-2*channels-2;
    if(stereo){
        wr32(sp+16,left-8*(count-1));wr32(sp+20,obj+0xbc);
        wr32(sp+24,1);wr32(sp+28,1);
        blocks+=audio_0040ab4c(c,last,21);
        hot_0040ab8f(c);hot_0040abad(c);
        last=0x40abad;return blocks+2;
    }
    wr32(sp+20,left-count+1);wr32(sp+24,1);
    blocks+=audio_0040aa97(c,last,21);
    hot_0040aad2(c);last=0x40aad2;return blocks+1;
}
"""


def audio_loop(loop):
    # Four nibble tests always execute four blocks. Their arithmetic flags
    # and EDI are overwritten by 40ac26. Use the real push/pop, accumulator,
    # index update and RET blocks, including potentially aliased stores.
    decode = """
        hot_0040abf0(c);
        const uint32_t bits=c->r[1], step=c->r[6];
        uint32_t delta=c->r[0];
        delta+=(bits&1) ? uint32_t(int32_t(step)>>2) : 0u;
        delta+=(bits&2) ? uint32_t(int32_t(step)>>1) : 0u;
        delta+=(bits&4) ? step : 0u;
        c->r[0]=(bits&8) ? 0u-delta : delta;
        hot_0040ac26(c);
        const int32_t sample=int32_t(c->r[0]);
        if(sample>32767)wr32(c->r[2],32767);
        if(sample< -32768)wr32(c->r[2],0xffff8000u);
        hot_0040ac4c(c);
        n+=7;
        if(c->eip==0x40ac63){
            hot_0040ac63(c); last=0x40ac63; ++n;
        }else{
            hot_0040ac6e(c);
            last=c->eip;
            if(last==0x40ac73)hot_0040ac73(c);
            else hot_0040ac7a(c);
            n+=2;
        }
    """
    if loop[0] in OMEGA_AUDIO_PCS:
        decode = omega_audio_layout(decode)
    # One byte costs three caller blocks and two 8- or 9-block decodes.
    name = f'audio_{loop[0]:08x}'
    lines = [f'static int {name}(X86 *c, uint32_t &last, int budget) {{',
             'int n=0;', 'do {']
    for i, head in enumerate(loop):
        lines.append(f'hot_{head:08x}(c); last={head}; ++n;')
        if i < 2:
            lines.extend(['{', decode, '}', f'if(c->eip!={loop[i+1]}) return n;'])
    lines.append(f'}} while(c->eip=={loop[0]} && n+21<=budget); return n; }}')
    case = f'if(i<=8192-21) {{i+={name}(&cpu,previous,8192-i)-1; continue;}}'
    return '\n'.join(lines), case


# RA2 movement cost uses x87 and the integer register file. Verify every
# translated block before keeping this prefix of X86 local across calls.
COST_DIGEST='39c88eb3fe69672afa6ba431563cf29f6365f4c2e68c9aec710d359797a66f7f'
COST_HEAD=0x427837
COST_RETURN={0x41b320:0x4271ce,0x5480a5:0x427210,0x548098:0x427210}
COST_VIRTUAL={0x4271b4:0x41b320,0x4271bf:0x41b320}


def cost_blocks(parts):
    return {pc for pcs in parts.values() for pc in pcs if
            0x427110<=pc<=0x42735f or 0x427837<=pc<=0x42786c or
            0x4b8be0<=pc<=0x4b8c6a or 0x548070<=pc<=0x5480a5 or
            pc in (0x41b320,0x4278c7)}


def movement_cost(bodies):
    edges={}
    for pc,body in bodies.items():
        targets={int(x,16) for x in re.findall(r'recomp_(?:call|jump)\(c, 0x([\da-f]+)u\)',body)}
        if pc in COST_VIRTUAL:
            targets.add(COST_VIRTUAL[pc])
        if 'recomp_return(c)' in body:
            targets.add(COST_RETURN.get(pc,0x4271b4 if pc>=0x4b8be0 else 0x42786c))
        edges[pc]=sorted(targets & bodies.keys())
    # Reserve only until the next loop iteration. All edges still check
    # actual EIP, in particular the vtable target and every stack return.
    lengths={}
    def depth(pc):
        if pc not in lengths:
            lengths[pc]=None
            lengths[pc]=1+max((depth(t) for t in edges[pc] if t!=0x427166),default=0)
        if lengths[pc] is None:
            raise ValueError('unexpected cycle')
        return lengths[pc]
    first=depth(COST_HEAD)
    loop=depth(0x427166)
    # The digest-pinned cost paths use one x87 scratch slot. Normalize
    # its index to zero so LLVM can keep the value in a scalar local.
    lines=[r"""static __attribute__((noinline)) int movement_cost(X86 *state,uint32_t &last,int budget){
        X86 local;
        constexpr auto size=__builtin_offsetof(X86,eflags_df);
        __builtin_memcpy(&local,state,size);
        const unsigned slot=(state->fpu_top-1u)&7u;
        local.fpu_top=1;
        local.fpu_cw=state->fpu_cw;
        local.fpu_sw=state->fpu_sw;
        local.fpu_tag=ftag_of(state,slot);
        local.st[0]=state->st[slot];
        local.st_bits[0]=state->st_bits[slot];
        local.st_exact[0]=state->st_exact[slot];
        int n=0;""",f'goto M{COST_HEAD};']
    for pc in lengths:
        body=bodies[pc]
        if 'RECOMP_BACKEDGE' in body or 'fs_base' in body:
            raise ValueError(hex(pc))
        lines.append(f'M{pc}: hot_{pc:08x}(&local); ++n;')
        for target in edges[pc]:
            condition=f' && n+{loop}<=budget' if target==0x427166 else ''
            lines.append(f'if(local.eip=={target}{condition})goto M{target};')
        lines.append(f'last={pc};goto done;')
    lines.append(r"""done:
        __builtin_memcpy(state,&local,size);
        state->fpu_top=(slot+local.fpu_top)&7u;
        state->fpu_sw=local.fpu_sw;
        ftag_put(state,slot,ftag_of(&local,0));
        state->st[slot]=local.st[0];
        state->st_bits[slot]=local.st_bits[0];
        state->st_exact[slot]=local.st_exact[0];
        return n;}""")
    return '\n'.join(lines),first,loop


def region_cases(region, outgoing):
    # Reserve the longest reachable path once. Even for an unexpected
    # callee, an omitted branch or a backedge, charge only executed blocks.
    lengths = {}
    edges = {}
    for pc in reversed(region):
        edges[pc] = sorted(outgoing[pc] & lengths.keys())
        lengths[pc] = 1 + max((lengths[t] for t in edges[pc]), default=0)
    lines = [f'if(i <= {8192-lengths[region[0]]}) {{']
    for pos, pc in enumerate(region):
        if pos:
            lines.append(f'N{pc}: ++i;')
        lines.append(f'hot_{pc:08x}(&cpu);')
        for target in edges[pc]:
            lines.append(f'if(cpu.eip=={target}) goto N{target};')
        lines.append(f'previous={pc}; continue;')
    return '\n'.join(lines + ['}'])


# Cost estimation follows the chain of units in front of a moving unit.
# Charge whole iterations only after checking each actual call and return.
LOOKAHEAD = (0x427166,0x42716e,0x427180,0x4271a4,0x4b8be0,0x4b8bed,
             0x4b8bfe,0x4b8c6a,0x4271b4,0x41b320) + PATH_TRACES[0]


def repeat_trace(trace):
    head = trace[0]
    name = f'follow_{head:08x}'
    lines = [f'static __attribute__((noinline)) int {name}(X86 *c, uint32_t &last, int budget) {{',
             'int count=0;', 'do {']
    for j,pc in enumerate(trace):
        lines.append(f'hot_{pc:08x}(c);')
        if j+1<len(trace):
            lines.append(f'if(c->eip!={trace[j+1]}) {{ last={pc}; return count+{j+1}; }}')
    lines.extend([f'count+={len(trace)};',
                  f'}} while(c->eip=={head} && count+{len(trace)}<=budget);',
                  f'last={trace[-1]}; return count;', '}'])
    case = f'if(i<={8192-len(trace)}) {{i+={name}(&cpu,previous,8192-i)-1; continue;}}'
    return '\n'.join(lines), case


def trace_cases(trace):
    # Enter only with space for the entire trace. Each unexpected exit
    # re-enters dispatch after charging exactly the executed prefix.
    lines = [f'if (i <= {8192-len(trace)}) {{']
    for j, pc in enumerate(trace):
        lines.append(f'hot_{pc:08x}(&cpu);')
        exit_code = f'previous={pc}; i+={j}; continue;'
        if j+1 == len(trace):
            lines.append(exit_code)
        else:
            lines.append(f'if (cpu.eip!={trace[j+1]}) {{ {exit_code} }}')
    return lines + ['}']


PIXEL_PCS = frozenset(pc for loop in PIXEL_LOOPS for pc in loop)
PIXEL_DIGEST = '3b08842f20fe03ec29c74be9c61feb213297f3924dbbe2347519d2605839e27c'


# One byte per index, transparent zero. The translated ADD at the next
# iteration overwrites arithmetic flags. Leave that iteration to the normal
# path, even at the slice boundary. Only use under the pixel digest guard.
OMEGA_PALETTE = """
        while (i<=8188 && cpu.r[1]>1 && cpu.r[0]<256) {
            uint32_t index=rd8(cpu.r[6]++);
            cpu.r[7]+=2;
            cpu.r[0]=index;
            if(index) {
                uint16_t color=rd16(cpu.r[3]+2*index);
                cpu.r[2]=(cpu.r[2]&0xffff0000u)|color;
                wr16(cpu.r[7],color);
                ++i;
            }
            --cpu.r[1];
            i+=2;
        }
"""


def pixel_cases(loop, outgoing, pixels=False):
    # Reserve a conservative upper bound once per pixel. Keep all original
    # block bodies, including guest arithmetic flags, reads and stores.
    head = loop[0]
    lines = [f'if (i <= {8192-len(loop)}) {{']
    state = 'local' if pixels else 'cpu'
    if pixels:
        # Reviewed blocks use only integer registers, EIP and arithmetic flags.
        lines.extend(['X86 local;', 'constexpr auto bytes=__builtin_offsetof(X86,eflags_df);',
                      '__builtin_memcpy(&local,&cpu,bytes);'])
    lines.append('do {')
    for pos, pc in enumerate(loop):
        if pos:
            lines.append(f'P{pc}:')
        lines.append(f'hot_{pc:08x}(&{state}); ++i; previous={pc};')
        for target in sorted(outgoing[pc]):
            if target == head:
                lines.append(f'if({state}.eip=={target}) continue;')
            elif target in loop[pos+1:]:
                lines.append(f'if({state}.eip=={target}) goto P{target};')
        lines.append('break;')
    # The outer for loop increments i after continue.
    lines.append(f'}} while(i <= {8192-len(loop)});')
    if pixels:
        lines.append('__builtin_memcpy(&cpu,&local,bytes);')
    return lines + ['--i; continue;', '}']


# The common terrain lookup and sprite bounds paths have short, predictable
# returns. Use the translated bodies, including their stack and flag effects.
# A different successor simply resumes at the guest PC already written.
OMEGA_CALLS = (
    (0x568300,0x56831a,0x568324,0x56832a,0x568337),
    (0x5657a0,0x5657b4,0x5657bb,0x5657d5),
    (0x69e7e0,0x69e580,0x69e591,0x69e7e5,0x69e7e9,0x69e7f5,0x69e800),
)


def omega_call(trace):
    lines = [f'void follow_{trace[0]:08x}(X86 *c) {{']
    for pc in trace:
        lines.extend([f'if (c->eip != {pc}u) return;',
                      f'--moBudget; moLast={pc}u; hot_{pc:08x}(c);'])
    return '\n'.join(lines+['}'])


# Frequent branch paths in BLEED RED. Keep the individual entry points
# available for callbacks, side exits, and resuming in the middle of a loop.
OMEGA_REGIONS = (
    (0x40cf13,0x40cf17),
    (0x548d84,0x548d9b,0x548de4),
    (0x58263c,0x582640),
    (0x5784a2,0x5784b3,0x5784cc,0x5784cd,0x5784e5,0x578500,0x57851a,0x578525,0x57852e),
    (0x44e904,0x44e916,0x44e924,0x44e932,0x44e940,0x44e94e,0x44e9a4,0x44e9b2,0x44ea07),
    (0x44ea15,0x44ea1a,0x44ea22,0x44ea26,0x44ea2f,0x44ea52,0x44ea60,0x44ea6b,0x44ea6f,0x44ea71),
    (0x4734b0,0x4734b9,0x4734f6),
    (0x5f5230,0x5f524f,0x5f5257,0x5f5268,0x5f527a),
    (0x65aad4,0x65aae0,0x65aafa,0x65ab05),
    (0x7077ee,0x707803,0x707811,0x70781f,0x70782d,0x70783b,0x707849,
     0x70785f,0x7078b2,0x7078db,0x707930,0x70793e,0x70794c,0x70795a,
     0x7079a1,0x707a72,0x707a86),
    (0x707acd,0x707ad1,0x707ad3,0x707ad9,0x707ae7,0x707aed,0x707afb),
    (0x707b29,0x707b39,0x707b4e,0x707b64,0x707b8b,0x707bb2,0x707bc0,0x707bce),
    (0x314a910,0x314a93b),
    (0x315d300,0x315d312,0x315d31c),
    (0x7579f0,0x7579f1,0x757a17,0x757a34,0x757a4a,0x757a9a,0x757aa4,0x757ac9,
     0x757b27,0x757b2a,0x757b57,0x757b64,0x757ba0),
)


# Straight-line predictions through frequent reference checks. Each step
# runs the original translation. A branch, changed vtable or unexpected
# return leaves the actual target pending at an ordinary block boundary.
REGION_AT = {region[0]: region for region in OMEGA_REGIONS}
# Attached animations and free objects use different virtual getters.
ATTACHED_POSITION = (0x41be00,0x422be0,0x422c39,0x5f65a0,0x422c45,0x41be0e)
OMEGA_PATHS = (
    (0x7077c0,0x65aac0,*REGION_AT[0x5f5230],0x65aad4,0x65aae0,0x65aafa,0x65ab05,0x7077d8,0x7077e2,
     0x4734b0,0x4734b9,0x4734f6,*REGION_AT[0x7077ee],0x707a9a,0x41c010,0x707aa4,
     0x707ac2,0x707ad3,*((0x707acd,0x707ad3)*7),0x707ad9,0x707ae7,0x707aed,0x707afb),
    (*REGION_AT[0x707b29],0x707c64,0x4e0550,0x4e056f,0x707c7e,0x707ca4),
    (*REGION_AT[0x44e904][:-2],0x44ea07,0x44ea0b,0x410210,0x426580,0x41021d),
    (0x44ea15,0x44ea1a,0x44ea26,*((0x44ea22,0x44ea26)*7),0x44ea2f,
     0x44ea52,0x44ea60,0x44ea71,0x44ea6b,0x44ea71,0x44ea6b,0x44ea71,0x44ea77,
     0x45a610,0x45a62f,0x44ea92,0x44eab8,0x44eb02),
    (0x5f6bd0,0x41be00,0x5f65a0,0x41be0e,0x5f6be6,0x41be00,0x5f65a0,0x41be0e,0x5f6bf7),
    (0x41be00,0x5f65a0,0x41be0e),
    (0x422bc0,0x5f6bd0,*ATTACHED_POSITION,0x5f6be6,*ATTACHED_POSITION,0x5f6bf7,0x422bc8),
    ATTACHED_POSITION[1:-1],
    REGION_AT[0x5f5230],
)


# Common Yuri movement paths with many infantry converging on a cell.
# Keep each virtual getter and each return in the trace. The same getter
# may return a different value on any call, even in the same cell.
YURI_NEIGHBOR = (
    0x429dc2,0x429e0b,0x429e27,0x429e37,0x429e52,0x429e7a,
    0x56d3f0,0x56d419,0x56d423,0x429e8a,0x429ea9,0x429eb1,0x429ec7,0x429ecf,
)
YURI_CELL = (
    0x51bf90,0x51bfcd,0x484f20,0x484f43,0x51bff7,0x51c039,0x51c067,
    0x481810,0x48181c,0x5657a0,0x5657b4,0x5657bb,0x5657d5,0x481862,
    0x51c077,0x484f20,0x484f43,0x51c07e,0x51c0ae,0x51c0d0,
    0x4d9c60,0x4d9cbc,0x4d9cc5,0x4d9ccd,0x4d9cd5,0x4d9d0e,0x4d9d2f,
    0x4d9e08,0x4d9e26,0x4d9e2e,0x4d9e5e,0x51c0ec,0x51c0fb,0x51c104,
    0x51c13a,0x51c144,0x51c14d,0x578540,0x57855a,0x578585,0x57859d,
    0x5785b8,0x5785d2,0x5785dd,0x51c15a,0x51c17c,0x51c225,0x51c23f,
)
YURI_OCCUPANT = (
    0x51c251,0x51c259,0x51c29e,0x51c2cf,0x70c5b0,0x51c2d9,
    0x51c2e1,0x5b3040,0x5b3051,0x51c2ec,0x51c2f5,0x5b3040,0x5b3051,0x51c300,
    0x51c305,0x5b3040,0x5b3051,0x51c310,0x51c315,0x5b3040,0x5b3051,0x51c320,
    0x51c335,0x5b3040,0x5b3051,0x51c340,0x51c345,0x5b3040,0x5b3051,0x51c350,
    0x51c355,0x5b3040,0x5b3051,0x51c360,0x51c41c,0x5b3040,0x5b3051,0x51c427,
    0x51c444,0x51c482,0x523340,0x51c489,0x51c553,0x5b3040,0x5b3051,0x51c55e,
    0x51c579,0x4f9a90,0x4f9a9b,0x6f9dc0,0x4f9aa0,0x4f9aa4,0x4f9aa8,
    0x51c585,0x51c650,0x523340,0x51c657,0x51c661,0x51c6e7,0x51c6fb,0x75ab30,0x51c707,
)
YURI_MOVEMENT = (
    YURI_NEIGHBOR,YURI_CELL,YURI_OCCUPANT,
    (0x51c7df,0x51c7e3,0x51c7fa,0x51c803,0x4f9a10,0x4f9a1b,0x51c80f,0x51c813,0x51c821,0x51c826),
    (0x4d9978,0x4d998a,0x4d99aa,0x4d99c9,0x4d99d3,0x4d99f1,0x4d9a01,
     0x4d9a0f,0x4d9ac9,0x4d9b35,0x4d9b43,0x4d9b97,0x4d9beb),
)


# Partial CPU state is safe only for these audited integer translations.
YURI_MOVEMENT_DIGEST = '3c7866c0395a17462f2a7eaebd7521b2470580996b0812a949c09fbe61bd939e'


def path_bodies(src, parts, targets, candidates=OMEGA_PATHS):
    # Exclude hook sites, including private aliases, and custom dispatch.
    paths = [p for p in candidates if all(pc in targets and pc+0x5000000 not in targets for pc in p)]
    wanted = {pc for path in paths for pc in path}
    bodies = {}
    for name, pcs in parts.items():
        selected = wanted.intersection(pcs)
        if not selected:
            continue
        text = (src/name).read_text()
        for pc in selected:
            pos = text.index(f'void fn_{pc:08x}(')
            body = text[text.index('{',pos):text.index('\n}',pos)+2]
            # Only integer state through PF and AF is local to the path.
            if set(re.findall(r'c->(\w+)',body)) - {'r','eip','eflags_cf','eflags_zf',
                                                      'eflags_sf','eflags_of','eflags_pf','eflags_af'}:
                raise ValueError(f'non-integer state in path at {pc:#x}')
            bodies[pc] = body
    return {p[0]:p for p in paths}, bodies


def add_paths(text, pcs, paths, bodies):
    helpers = []
    for head in sorted(set(pcs).intersection(paths)):
        path = paths[head]
        pos = text.index(f'void fn_{head:08x}(X86 *RECOMP_CTX c) {{')
        pos = text.index('{',pos)+1
        lines = [f'\n    if (moBudget >= {len(path)-1}) {{',
                 '        X86 state; constexpr auto bytes=__builtin_offsetof(X86,eflags_df);',
                 '        __builtin_memcpy(&state,c,bytes);',
                 '        do {']
        for i,pc in enumerate(path):
            if i:
                lines.append(f'            if (state.eip != {pc}u) [[unlikely]] {{ moLast={path[i-1]}u; moBudget-={i-1}; break; }}')
            lines.append(f'            step_{pc:x}(&state);')
        lines.extend([f'            moLast={path[-1]}u; moBudget-={len(path)-1};',
                      '        } while(false);',
                      '        __builtin_memcpy(c,&state,bytes); return;\n    }'])
        text = text[:pos]+'\n'.join(lines)+text[pos:]
        helpers.extend(path)
    if helpers:
        # Insert after chain_transfers so the template steps do not themselves
        # recurse into translated targets. Calls still push guest return PCs.
        steps = ''.join(f'static inline __attribute__((always_inline)) void step_{pc:x}(X86 *c) {bodies[pc]}\n'
                        for pc in sorted(set(helpers)))
        pos = text.index('\n',text.index('#define recomp_shim_call'))+1
        text = text[:pos]+steps+text[pos:]
    return text


def fuse_regions(text, pcs, targets):
    """Lower local transfers to branches within the same Wasm function."""
    available = {pc for pc in pcs if pc in targets and pc+0x5000000 not in targets}
    for region in OMEGA_REGIONS:
        if not available.issuperset(region):
            continue
        # Only direct jumps between ordinary translated blocks can be folded.
        # The outer caller already charged the entry. Charge each additional
        # block when taking its branch, preserving the exact last PC at yield.
        def branch(match):
            pc = int(match[1],16)
            if pc not in region:
                # Exit the local-register helper before following an external jump.
                if region[0] == 0x7579f0:
                    return f'c->eip={pc}u; return;'
                return match[0]
            return (f'c->eip={pc}u; if (!moBudget) return; '
                    f'--moBudget; moLast={pc}u; goto local_{pc:x};')

        parts = []
        fast = []
        spans = []
        for pc in region:
            start = text.index(f'void fn_{pc:08x}(')
            end = text.index('\n}',start)+2
            spans.append((text.index('{',start)+1,end-1,pc))
            if pc == region[0]:
                head, tail = text.index('{',start)+1, end-1
            block = text[text.index('{',start):end]
            if 'recomp_call(' in block or 'recomp_shim_call(' in block:
                raise ValueError(f'unexpected call in jump region at {pc:#x}')
            jump = r'recomp_jump\(c, 0x([0-9a-f]+)u\); return;'
            if region[0] == 0x7579f0:
                # A strictly increasing sequence can visit each PC at most
                # once. Check the budget at entry and on backedges only so
                # clang can discard flags not observed by the scheduler.
                def advance(match):
                    dest = int(match[1],16)
                    if dest not in region:
                        return f'moLast={pc}u; c->eip={dest}u; return;'
                    check = ''
                    if dest <= pc:
                        check = (f'if (moBudget < {len(region)}u) {{ moLast={dest}u; '
                                 f'c->eip={dest}u; goto local_{dest:x}; }} ')
                    return f'--moBudget; {check}goto fast_{dest:x};'

                if 'return;' in re.sub(jump,'',block):
                    raise ValueError(f'unexpected voxel exit at {pc:#x}')
                fast.append(f'fast_{pc:x}: ' + re.sub(jump,advance,block))
            block = re.sub(jump,branch,block)
            parts.append(f'local_{pc:x}: {block} return;')
        code = '\n'.join(parts)
        if region[0] == 0x7579f0:
            # Keep voxel coordinates, flags and budget local through the nested
            # span loops. Resume at any block after the scheduler yields. A
            # voxel can span several slices without revisiting the entry.
            if set(re.findall(r'c->(\w+)',code)) - {'r','eip','eflags_cf','eflags_zf',
                                                    'eflags_sf','eflags_of','eflags_pf','eflags_af'}:
                raise ValueError('non-integer voxel state')
            entries = ''.join(f'case {pc}u: if (budget >= {len(region)}u) goto fast_{pc:x}; '
                              f'goto local_{pc:x};\n' for pc in region)
            code = '\n'.join(fast) + '\n' + code
            helper = '''
static __attribute__((noinline)) void voxel_region(X86 *c, unsigned entry) {
    X86 state;
    constexpr auto bytes=__builtin_offsetof(X86,eflags_df);
    __builtin_memcpy(&state,c,bytes);
    unsigned budget=moBudget, last=moLast;
    [&](X86 *c) {
        switch(entry) {
''' + entries + '''
            default: __builtin_trap();
        }
''' + code.replace('moBudget','budget').replace('moLast','last') + '''
    }(&state);
    __builtin_memcpy(c,&state,bytes);
    moBudget=budget; moLast=last;
}
'''
            for begin, end, pc in sorted(spans,reverse=True):
                text = text[:begin] + f' voxel_region(c,{pc}u); ' + text[end:]
            first = min(text.index(f'void fn_{pc:08x}(') for pc in region)
            text = text[:first] + helper + text[first:]
            continue
        text = text[:head] + code + text[tail:]
    return text


# The building callback traverses two base classes and two Ares hooks.
# Only the no-match path with empty lists has no writes outside the stack.
BUILDING_MISS = ((0x44e8f0,) + OMEGA_PATHS[0] +
    (0x707b09,0x315d300,0x315d31c,0x20520,0x5707b09,0x707b19,0x314a910,0x314a93b,0x20520)
    + OMEGA_PATHS[1] + OMEGA_PATHS[2] + OMEGA_PATHS[3])
# Other target types skip the check of the eight type-specific slots.
BUILDING_OTHER = (BUILDING_MISS[:BUILDING_MISS.index(0x426580)] +
                  (0x46b550,0x41021d,0x44ea15) + BUILDING_MISS[BUILDING_MISS.index(0x44ea52):])
BUILDING_DIGEST = '875ced308e4d59de3275ed832a0e797355817d32a9b141f203d9c24f023803a7'


def building_miss(src, parts, targets):
    if (len(BUILDING_MISS),len(BUILDING_OTHER)) != (122,105):
        return ''
    if not targets.issuperset((*BUILDING_MISS,0x46b550)) or 'extension.cpp' not in parts:
        return ''
    required = set(BUILDING_MISS + BUILDING_OTHER) - {0x20520}
    if any(pc+0x5000000 in targets for pc in required-{0x707b09,0x707b19}):
        return ''
    digest = sha256((src/'extension.cpp').read_bytes())
    for name, pcs in sorted(parts.items()):
        selected = required.intersection(pcs)
        if not selected:
            continue
        text = (src/name).read_text()
        for pc in sorted(selected):
            pos = text.index(f'void fn_{pc:08x}(')
            end = text.index('\n',pos) if pc in (0x707b09,0x707b19) else text.index('\n}',pos)+2
            digest.update(text[pos:end].encode())
    if digest.hexdigest() != BUILDING_DIGEST:
        return ''
    return """
extern "C" uint32_t guestCapacity();
static inline unsigned building_miss(X86 *c) {
    // MO allocates objects above the core header's default 256 MiB.
    const uint32_t capacity=guestCapacity();
    const uint32_t sp=c->r[4], obj=c->r[1];
    if(sp<108 || sp>capacity-12 || !rd8(sp+8))return 0;
    // A temporary stack write must never be observed through any pointer.
    auto separate=[sp,capacity](uint32_t a,uint32_t len){
        return a>=0x10000 && a<=capacity-len && (a>=sp+12 || a+len<=sp-108);
    };
    const uint32_t target=rd32(sp+4);
    if(!separate(obj,0x680) || !separate(target,0x119) ||
       !separate(0xa8e7ac,4) || rd32(0xa8e7ac))return 0;
    auto slot=[&](uint32_t a,uint32_t off,uint32_t pc){
        return separate(a,off+4) && rd32(a+off)==pc;
    };
    // Verify virtual targets, object type and vector lengths before committing.
    const uint32_t members=rd32(obj+0xe4), type=rd32(obj+0x520);
    if(rd32(obj+0xe8)!=1 || !separate(members,4) || rd32(members)==target ||
       !separate(type,0x16ae) || rd8(type+0x16ad) ||
       !slot(rd32(obj),0xc4,0x41c010) || !slot(rd32(obj+0x470),0x10,0x4e0550) ||
       !slot(rd32(obj+0x66c),0x10,0x45a610) || !slot(rd32(target+4),0xc,0x410210) ||
       !separate(rd32(target),0x30))return 0;
    const auto kind=rd32(rd32(target)+0x2c);
    if(kind!=0x426580 && kind!=0x46b550)return 0;
    if(kind==0x426580 && rd8(target+0x118))return 0;
    if(rd32(obj+0x118) || rd8(obj+0x1d8) || rd32(obj+0x274) ||
       rd32(obj+0x294) || rd32(obj+0x2bc) || rd32(obj+0x2d0) || rd32(obj+0x468) ||
       rd32(obj+0x480) || rd32(obj+0x67c))return 0;
    auto ref=[=](unsigned i){return rd32(obj+i)==target;};
    if(ref(0x34)||ref(0x30)||ref(0x88)||ref(0x2d4)||ref(0x2e0)||ref(0x2cc)||
       ref(0x278)||ref(0x428)||ref(0x2e4)||ref(0x1cc)||ref(0x11c)||ref(0x1d0)||
       ref(0x1d4)||ref(0x2c8)||ref(0x130)||ref(0x2b4)||ref(0x2b8)||ref(0x21c)||
       ref(0x324)||ref(0x500)||ref(0x218)||ref(0x2c0)||ref(0x2a8)||ref(0x2ac)||
       ref(0x2b0)||ref(0x434)||ref(0x12c)||ref(0x540)||ref(0x548)||ref(0x524)||
       ref(0x600)||ref(0x614)||ref(0x57c)||ref(0x520))return 0;
    for(unsigned i=0;i<8;i++)if(ref(0x304+4*i))return 0;
    if(kind==0x426580)for(unsigned i=0;i<8;i++)if(ref(0x5c8+4*i))return 0;
    for(unsigned i=0;i<3;i++)if(ref(0x5ec+4*i))return 0;

    // CMP 0,0 supplies both the final flags and the second hook snapshot.
    c->eflags_cf=c->eflags_of=c->eflags_sf=c->eflags_af=0;
    c->eflags_zf=c->eflags_pf=1;
    const auto flags=x86_get_eflags(c);
    x86_set_eflags(c,flags);
    // Preserve popped stack words, including the second hook frame partly
    // overwritten by the final vector calls. The local gap stays untouched.
    wr32(sp+8,target);
    wr32(sp-4,c->r[3]); wr32(sp-8,c->r[5]); wr32(sp-12,c->r[6]); wr32(sp-16,c->r[7]);
    wr32(sp-20,sp+8); wr32(sp-24,0x44ea92); wr32(sp-28,obj);
    wr32(sp-44,c->r[3]); wr32(sp-48,target); wr32(sp-52,obj); wr32(sp-56,c->r[7]);
    wr32(sp-60,sp-16); wr32(sp-64,0x707c7e); wr32(sp-68,obj+0x470); wr32(sp-72,0);
    wr32(sp-76,sp-56); wr32(sp-80,target); wr32(sp-84,obj); wr32(sp-88,rd32(obj+0x1d0));
    wr32(sp-92,flags); wr32(sp-96,0x707b19); wr32(sp-100,1174);
    wr32(sp-104,sp-96); wr32(sp-108,0x20520);
    c->r[0]=c->r[2]=0; c->r[1]=obj+0x66c;
    c->eip=rd32(sp); c->r[4]=sp+12;
    return kind==0x426580 ? @FULL@ : @OTHER@;
}
""".replace('@FULL@',str(len(BUILDING_MISS))).replace('@OTHER@',str(len(BUILDING_OTHER)))


def chain_hooks(text, targets, bindings):
    """Follow a verified hook and its normal return within the guest budget."""
    def hook(match):
        site, index = int(match[1],16), int(match[2])
        entry = bindings[index]
        alias = site+0x5000000
        if not {entry,alias,0x20520} <= targets:
            return match[0]
        # Keep the real callback stack. Other returns (including a second
        # handler at this site) rejoin dispatch at their actual guest PC.
        return f"""void fn_{entry:08x}(X86*);
void fn_00020520(X86*);
void fn_{site:08x}(X86 *c) {{
    omegaEnter(c,{index});
    if (c->eip!={entry}u || moBudget==0 || moDepth>=12) return;
    --moBudget; moLast={entry}u;
    ++moDepth; fn_{entry:08x}(c); --moDepth;
    if (c->eip!=0x20520 || moBudget==0) return;
    --moBudget; moLast=0x20520; fn_00020520(c);
    if (c->eip==0x{alias:x}u) {{ recomp_jump(c, 0x{alias:x}u); return; }}
}}"""
    return re.sub(r'void fn_([0-9a-f]{8})\(X86 \*c\) \{ omegaEnter\(c,([0-9]+)\); \}',hook,text)


def chain_transfers(text, targets, calls=()):
    """Use tail jumps and bounded calls within a single guest slice.

    The helper has already set EIP. On budget exhaustion the ordinary return
    leaves that destination pending for the next slice. Retain the generated
    return-address check so matched calls can follow their continuation.
    At depth 12 the next call falls back to dispatch. All guest stack writes
    and the current PC survive unwinding, including imports and early exits.
    """
    declarations = set()
    def direct(match):
        target = int(match[1], 16)
        if target not in targets:
            return match[0]
        declarations.add(target)
        if match[0].startswith('recomp_call'):
            return (match[0] + f' if (moBudget > 0 && moDepth < 12) {{ --moBudget; moLast = {target}u; '
                    f'++moDepth; fn_{target:08x}(c); --moDepth; }}')
        return (match[0] + f' if (moBudget > 0) {{ --moBudget; moLast = {target}u; '
                f'[[clang::musttail]] return fn_{target:08x}(c); }}')

    pattern = (r'recomp_(?:jump|call)\(c, 0x([a-f0-9]+)u\);'
               r'(?=\s*(?:return;|if \(c->eip != 0x[a-f0-9]+u\) return;))')
    body = re.sub(pattern, direct, text)
    prototypes = '#ifdef __wasm__\nextern unsigned __attribute__((address_space(1))) moBudget,moLast,moDepth;\n#else\nextern unsigned moBudget,moLast,moDepth;\n#endif\n'
    # The main index excludes inline entries. A missing or out-of-image
    # target must return to the full dispatcher (including extension hooks).
    if 'recomp_call(c, t_);' in body or 'recomp_jump(c, t_); return;' in body:
        prototypes += 'extern void (*omegaIndex[0x400000])(X86*);\n'
        body = body.replace('recomp_jump(c, t_); return;', """recomp_jump(c, t_);
        if (moBudget && t_-0x400000u < 0x400000u) {
            if (auto fn=omegaIndex[t_-0x400000u]) {
                --moBudget;
                moLast=t_;
                [[clang::musttail]] return fn(c);
            }
        }
        return;""")
        body = body.replace('recomp_call(c, t_);', """recomp_call(c, t_);
        if (moBudget && t_-0x400000u < 0x400000u && moDepth < 12) {
            if (auto fn=omegaIndex[t_-0x400000u]) {
                --moBudget;
                moLast=t_;
                ++moDepth;
                fn(c);
                --moDepth;
            }
        }""")
    for trace in calls:
        target = trace[0]
        site = f'recomp_call(c, 0x{target:x}u);'
        if site in body:
            # A translated call already checks the return PC before continuing.
            # Charge each callee block and retain its actual PC on early exit.
            guard = re.escape(site) + r'(?=\s*if \(c->eip != 0x[a-f0-9]+u\) return;)'
            body = re.sub(guard, site+f' if (moBudget >= {len(trace)}) follow_{target:08x}(c);', body)
            prototypes += f'void follow_{target:08x}(X86*);\n'
    prototypes += ''.join(f'void fn_{pc:08x}(X86*);\n' for pc in sorted(declarations))
    return replace_once(body, '#include "x86.h"', '#include "x86.h"\n' + prototypes)


def specialize(src, parts, main, kit, work, hot=HOT, path_queries=False, scans=False, audio=False, pixels=False, lookahead=False, chains=None):
    # No dirty range or store watch is armed in the browser runtime. Make that
    # invariant visible to each translation unit without changing the core kit.
    header = (kit/'x86.h').read_text()
    for var in ('g_watch_len','g_dirty_count'):
        header = replace_once(header, f'extern uint32_t {var};', f'static constexpr uint32_t {var} = 0;')
    if chains is not None:
        header = replace_once(header, 'extern const int recomp_resumable_stacks;',
                              'static constexpr int recomp_resumable_stacks = 1;')
        main = replace_once(main, 'const int recomp_resumable_stacks = 1;', '')
        # Use WebAssembly popcnt for the low byte's even parity.
        header = replace_once(header, '''    v &= 0xffu;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (~v) & 1u;''', '    return !__builtin_parity(v & 255u);')
    (work/'x86.h').write_text(header)
    main = replace_once(main, 'recomp_frame_watch, g_dirty_count, g_watch_len, g_watch_base',
                        'recomp_frame_watch, g_watch_base')
    helpers = ['#include <setjmp.h>']
    for name in ('recomp_jump','recomp_call','recomp_shim_call'):
        if f'void {name}(X86 *c, uint32_t target) {{ c->eip = target; }}' not in main:
            raise ValueError('changed dispatch helper '+name)
        helpers.append(f'#define {name}(c,t) ((c)->eip=(t))')
    functions, cases, outgoing = [], [], {}
    if audio:
        if not AUDIO_PCS.issubset(set().union(*parts.values())):
            raise ValueError('incomplete RA2 audio loop')
        hot = hot | AUDIO_PCS
    omega_audio = chains is not None and hot.issuperset(OMEGA_AUDIO_PCS)
    audio_pcs = OMEGA_AUDIO_PCS if omega_audio else AUDIO_PCS
    calls = tuple(t for t in OMEGA_CALLS if chains is not None and hot.issuperset(t))
    pixel_loops = PIXEL_LOOPS
    if chains is not None and hot.issuperset(OMEGA_PIXEL_PCS):
        pixel_loops += OMEGA_PIXEL_LOOPS
    loops = pixel_loops
    if chains is not None:
        loops += ((0x47f226,0x47f233,0x47f236), (0x4e0563,0x4e0567))
    if hot.issuperset(HOT | ARMY_HOT):
        available = set().union(*parts.values())
        rows = tuple(loop for loop in RA2_PIXEL_LOOPS if available.issuperset(loop))
        loops += rows
        hot = hot.union(*rows)
    cost = cost_blocks(parts) if path_queries and hot.issuperset(HOT | ARMY_HOT) else set()
    hot = hot | cost
    use_region = path_queries and hot.issuperset(NEIGHBOR)
    traces = ARMY_TRACES
    if path_queries:
        # A partial translation can still use the shorter linear trace.
        traces = ARMY_TRACES[1:] + (PATH_TRACES[:1] if use_region else PATH_TRACES)
    guarded = {}
    if chains is not None:
        paths, bodies = path_bodies(src, parts, chains)
        if 'extension.cpp' not in parts:
            # The cell lookup is already in the hot dispatcher. Its original
            # blocks are safe to inline here, but never replace their entries.
            movement, steps = path_bodies(src, parts, chains | (hot & YURI_HOT), YURI_MOVEMENT)
            source = ''.join(steps[pc] for pc in sorted(steps))
            if sha256(source.encode()).hexdigest() == YURI_MOVEMENT_DIGEST:
                paths.update(movement)
                bodies.update(steps)
    bindings = []
    miss = ''
    if chains is not None and 'extension.cpp' in parts:
        miss = building_miss(src, parts, chains)
        bindings = [int(n) for n in re.findall(r'^\{\d+,(\d+)\},', (src/'extension.cpp').read_text(), re.M)]
    for name, pcs in parts.items():
        text = (src/name).read_text()
        # The Ares callback bridge has no translated blocks or jump macros.
        if name == 'extension.cpp':
            (work/name).write_text(text)
            continue
        unit = replace_once(text,'#include <setjmp.h>', '\n'.join(helpers))
        if chains is not None:
            unit = fuse_regions(unit, pcs, chains)
            if bindings:
                unit = chain_hooks(unit, chains, bindings)
            unit = chain_transfers(unit, chains, calls)
            unit = add_paths(unit, pcs, paths, bodies)
            if bindings and miss and BUILDING_MISS[0] in pcs:
                marker = 'void fn_0044e8f0(X86 *RECOMP_CTX c) {'
                charge = len(BUILDING_MISS)-1
                unit = replace_once(unit, marker, miss + marker +
                    f'\n    if(moBudget>={charge}) if(auto n=building_miss(c)) {{'
                    ' moBudget-=n-1; moLast=0x44eb02; return; }')
        (work/name).write_text(unit)
        for pc in sorted(hot.intersection(pcs)):
            signature = f'void fn_{pc:08x}('
            start = text.index(signature)
            body = text[start:text.index('\n}',start)+2]
            if (chains is not None and pc in OMEGA_FIND) or (pixels and (pc in PIXEL_PCS or pc in OMEGA_PIXEL_PCS)) or pc in audio_pcs or pc in INFANTRY_PCS or pc in DETACH_MISS or pc in ARMY_TRACES[0] or pc == 0x59477b or pc in SCAN_BLOCKS or pc in cost:
                guarded[pc] = body
            functions.append(body.replace(signature, f'static __attribute__((always_inline)) inline void hot_{pc:08x}('))
            cases.append(f'case {pc}: L{pc}:')
            for trace in (*traces, *calls):
                if pc == trace[0] and hot.issuperset(trace):
                    cases.extend(trace_cases(trace))
            for loop in loops:
                if pc == loop[0] and hot.issuperset(loop):
                    cases.append(loop)
            cases.append(f'hot_{pc:08x}(&cpu); previous={pc};')
            # Charge every block exactly once, including direct backedges.
            # An indirect exit or exhausted budget rejoins the ordinary loop.
            targets = chained_targets(body, pc, 0x6ecc07 in hot)
            if path_queries:
                targets.update(PATH_LINKS.get(pc, ()))
            outgoing[pc] = targets
            for target in sorted(hot.intersection(targets)):
                cases.append(f'if(i<8191 && cpu.eip=={target}) {{++i;goto L{target};}}')
            cases.append('continue;')
    if len(functions)!=len(hot) or 'for (int i=0; i<8192; ++i)' not in main:
        raise ValueError('incompatible build or dispatch budget')
    functions.extend(omega_call(t) for t in calls)
    if pixels:
        if chains is not None and hot.issuperset(OMEGA_PIXEL_PCS):
            source = ''.join(guarded[pc] for pc in sorted(OMEGA_PIXEL_PCS))
            if sha256(source.encode()).hexdigest() != OMEGA_PIXEL_DIGEST:
                raise ValueError('changed Omega pixel loops')
        source = ''.join(guarded.get(pc, '') for pc in sorted(PIXEL_PCS))
        if sha256(source.encode()).hexdigest() != PIXEL_DIGEST:
            raise ValueError('changed Yuri pixel loops')
    if not hot:
        (work/'main.cpp').write_text(main)
        return
    cases = ['\n'.join(pixel_cases(case, outgoing, pixels and case in pixel_loops)) if isinstance(case, tuple) else case for case in cases]
    if chains is not None:
        if pixels and 0x4912da in hot:
            head = 0x4912da
            cases.insert(cases.index(f'case {head}: L{head}:')+1, OMEGA_PALETTE)
        source = ''.join(guarded.get(pc, '') for pc in OMEGA_FIND)
        if sha256(source.encode()).hexdigest() == OMEGA_FIND_DIGEST:
            head = OMEGA_FIND[0]
            cases.insert(cases.index(f'case {head}: L{head}:')+1, FIND_PREFIX)
    if use_region:
        head = NEIGHBOR[0]
        edges = dict(outgoing)
        edges[0x54fae3] = {0x427767}
        cases.insert(cases.index(f'case {head}: L{head}:')+1, region_cases(NEIGHBOR, edges))
    if scans:
        for pc, prefix in reference_scans(guarded).items():
            cases.insert(cases.index(f'case {pc}: L{pc}:')+1, prefix)
    guards = [(DETACH_MISS, detach_miss)]
    if path_queries:
        guards.append((PATH_CHECK, path_check))
    for trace, emit in guards:
        fast = emit(guarded)
        if not fast:
            continue
        functions.append(fast)
        head, last = trace[0], trace[-1]
        budget = len(trace)
        index = cases.index(f'case {head}: L{head}:')+1
        if emit is path_check:
            cases.insert(index, f'if(i<={8192-budget}) {{uint32_t last; int n=path_check(&cpu,last); if(n) {{previous=last; i+=n-1; continue;}}}}')
            continue
        cases.insert(index, f'if(i<={8192-budget} && {emit.__name__}(&cpu)) {{previous={last}; i+={budget-1}; continue;}}')
    if chains is not None and hot.issuperset(OMEGA_DIAGONAL):
        function, case = repeat_trace(OMEGA_DIAGONAL)
        functions.append(function)
        head = OMEGA_DIAGONAL[0]
        cases.insert(cases.index(f'case {head}: L{head}:')+1, case)
    if lookahead:
        if not path_queries or not hot.issuperset(LOOKAHEAD):
            raise ValueError("movement lookahead requires the complete path query trace")
        function, case = repeat_trace(LOOKAHEAD)
        functions.append(function)
        head = LOOKAHEAD[0]
        cases.insert(cases.index(f'case {head}: L{head}:')+1, case)
    if path_queries and hot.issuperset(INFANTRY_PCS):
        source = ''.join(guarded[pc] for pc in sorted(INFANTRY_PCS))
        if sha256(source.encode()).hexdigest() != INFANTRY_DIGEST:
            raise ValueError('changed infantry register trace')
        for trace in (INFANTRY_PREFIX, INFANTRY_OCCUPANT):
            function, case = register_trace(trace, occupants=trace == INFANTRY_PREFIX)
            functions.append(function)
            cases.insert(cases.index(f'case {trace[0]}: L{trace[0]}:')+1, case)
    if audio or omega_audio:
        source = ''.join(guarded[pc] for pc in sorted(audio_pcs))
        digest = OMEGA_AUDIO_DIGEST if omega_audio else AUDIO_DIGEST
        if sha256(source.encode()).hexdigest() != digest:
            raise ValueError('changed audio loop')
        for loop in AUDIO_LOOPS:
            if omega_audio:
                loop = tuple(pc+0xe0 for pc in loop)
            function, case = audio_loop(loop)
            head = loop[0]
            functions.append(function)
            cases.insert(cases.index(f'case {head}: L{head}:')+1, case)
        if omega_audio:
            functions.append(omega_audio_layout(AUDIO_GROUPS))
            for pc,stereo in ((0x40ab61,'false'),(0x40abf5,'true')):
                case = f'{{int n=audio_groups<{stereo}>(&cpu,previous,8192-i);if(n){{i+=n-1;continue;}}}}'
                cases.insert(cases.index(f'case {pc}: L{pc}:')+1, case)
    if cost:
        bodies = {pc: guarded[pc] for pc in sorted(cost)}
        # Incomplete translations and instrumented tests keep ordinary dispatch.
        if sha256(''.join(bodies.values()).encode()).hexdigest() == COST_DIGEST:
            function, first, _ = movement_cost(bodies)
            functions.append(function)
            case = f'if(i<=8192-{first}){{i+=movement_cost(&cpu,previous,8192-i)-1;continue;}}'
            cases.insert(cases.index(f'case {COST_HEAD}: L{COST_HEAD}:')+1, case)
    main = replace_once(main, '#define cpu','\n'.join(functions)+'\n#define cpu')
    anchor = '        struct Block {'
    if chains is not None:
        # The scheduler variables are private to this Wasm instance and
        # never addressed by guest memory. Keep them in mutable globals.
        main = replace_once(main, 'unsigned moBudget,moLast;',
                            'unsigned __attribute__((address_space(1))) moBudget,moLast,moDepth;')
        main = replace_once(main, 'static Entry direct[0x400000];', 'auto &direct=omegaIndex;')
        main = replace_once(main, '#define cpu ', 'void (*omegaIndex[0x400000])(X86*);\n#define cpu ')
        # Reuse the main image index to bypass the sparse switch for ordinary
        # returns and indirect calls. Only inline entries need the switch.
        # Imports, Ares PCs and holes still reach the original checked lookup.
        clear = ''.join(f'            direct[{pc-0x400000}]=nullptr;\n'
                        for pc in sorted(hot) if 0x400000 <= pc < 0x800000)
        main = replace_once(main, '            indexed=true;', clear + '            indexed=true;')
        anchor = '        // Hot loops usually revisit the same few guest PCs.'
        # Imports have no translated entry. Prove both ranges are empty
        # before bypassing the hot cases and binary search on every call.
        # Keep the same checked exit even if a future kit adds an extension.
        if not any(0x7e1000 <= pc < 0x7e2000 or 0x21000 <= pc < 0x23000
                   for pcs in parts.values() for pc in pcs):
            shortcut = '''        if (pc-0x7e1000u<0x1000u || pc-0x21000u<0x2000u) {
            if (!extend_block(&cpu,pc)) return pc;
            FINISH_BLOCK();
            continue;
        }
'''
            main = replace_once(main, anchor, shortcut + anchor)
    main = replace_once(main, anchor, '        switch(pc){\n'+'\n'.join(cases)+'\n        }\n'+anchor)
    (work/'main.cpp').write_text(main)
