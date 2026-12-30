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
    (0x4888c9,0x4888d9,0x4888e7,0x488912,0x488925,0x488928,0x488935,0x488938),
    (0x719ed9,0x719ee3,0x719f06),
    (0x798cb9,0x798cc0,0x798cd3,0x798cfe),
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
#if defined(__wasm_simd128__) && defined(RECOMP_BULK_STRINGS)
        if(cpu.r[0]<cpu.r[2] && cpu.r[2]<=0x7fffffffu && cpu.r[1]>=4096 && cpu.r[1]<=guestCapacity-16){
            const auto key=wasm_i32x4_splat(cpu.r[6]);
            unsigned count=cpu.r[2]-cpu.r[0]-1;
            if(count>unsigned(8191-i)/2)count=(8191-i)/2;
            if(count>(guestCapacity-cpu.r[1])/4)count=(guestCapacity-cpu.r[1])/4;
            unsigned n=0;
            while(n+4<=count){
                const auto values=wasm_v128_load(RECOMP_GUEST_BASE+cpu.r[1]+4*n);
                if(wasm_v128_any_true(wasm_i32x4_eq(values,key)))break;
                n+=4;
            }
            cpu.r[0]+=n;cpu.r[1]+=4*n;i+=2*n;
        }
#endif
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


def pixel_body(loop, outgoing, state, last):
    # Reserve a conservative upper bound once per pixel. Keep all original
    # block bodies, including guest arithmetic flags, reads and stores.
    head = loop[0]
    lines = ['do {']
    for pos, pc in enumerate(loop):
        if pos:
            lines.append(f'P{pc}:')
        lines.append(f'hot_{pc:08x}(&{state}); ++i; {last}={pc};')
        for target in sorted(outgoing[pc]):
            if target == head:
                lines.append(f'if({state}.eip=={target}) continue;')
            elif target in loop[pos+1:]:
                lines.append(f'if({state}.eip=={target}) goto P{target};')
        lines.append('break;')
    # The outer for loop increments i after continue.
    lines.append(f'}} while(i <= {8192-len(loop)});')
    return lines


def pixel_cases(loop, outgoing):
    return [f'if (i <= {8192-len(loop)}) {{', *pixel_body(loop, outgoing, 'cpu', 'previous'),
            '--i; continue;', '}']


# Both engines draw these rows with the same Z test and palette math.
# Their surface pointers and block addresses differ.
DEPTH_ROWS = {
    RA2_PIXEL_LOOPS[0]: (0x839c6c,0x8315b4,'f7b5ecf7fa6ee613c1d1341b1f61233f839f62a53a0e0fa7efa6eb8f67cfdbf7'),
    PIXEL_LOOPS[1]: (0x887644,0x87e8a4,'472dfaaa9acec8d0c811031a19f0aa7e6da9e940d23ceff33c6bd52a649a80ac'),
}
# In the transparent and run-length rows only the final iteration's
# arithmetic flags survive. Reserve that iteration for the original code.
SPRITE_ROWS = {
    RA2_PIXEL_LOOPS[3]: ('c65056f6662c55ce459792e73e65790b806b526ccbcb70c570cade21559268c7', """
    while(i<=8187 && int32_t(local.r[1])>1){
        uint32_t index=rd8(local.r[6]++);
        if(index!=rd32(0x79dad0))wr16(local.r[7],index);
        local.r[7]+=2;
        --local.r[1];
        i+=2;
    }
"""),
    OMEGA_PIXEL_LOOPS[1]: ('91aa41f27c17cea353843b5e3bed831200ebfb32017ca978ee1f3ff51b189a4d', """
    const auto scratch=local.r[4]+24;
    while(i<=8185 && int32_t(local.r[7])>1){
        const auto index=rd8(local.r[2]);
        if(index){
            ++local.r[2];
            wr8(scratch,index);
            const auto color=rd8(rd32(local.r[5]+4)+index);
            local.r[1]=color;
            wr8(local.r[6]++,color);
            --local.r[7];
            i+=2;
        }else{
            // The first scratch write must not alias the skip length.
            if(local.r[2]+1==scratch)break;
            const auto skip=rd8(local.r[2]+1);
            if(skip>=local.r[7])break;
            local.r[2]+=2;
            wr8(scratch,skip);
            local.r[6]+=skip;
            local.r[7]-=skip;
            i+=3;
        }
    }
"""),
}
LIT_ROWS = {
    RA2_PIXEL_LOOPS[5]: (0x839c6c,0x8315b4,'2125320a3baf06d9ee1934799a5be682a6795d0f064cf06350ef6620f8f58449'),
    PIXEL_LOOPS[2]: (0x887644,0x87e8a4,'0681ac9c998861db43d6473c0deacbbc43a9e85d190e8d35ea8bc42807c9c887'),
}
ROW_PCS = frozenset(pc for row in (*DEPTH_ROWS,*SPRITE_ROWS,*LIT_ROWS) for pc in row)


def pixel_prefix(loop, guarded):
    source = ''.join(guarded.get(pc,'') for pc in loop)
    if loop in LIT_ROWS:
        zbuf, light, digest = LIT_ROWS[loop]
        if sha256(source.encode()).hexdigest()!=digest:
            return ''
        # These two blitters do not write depth. Keep guest stack writes
        # in order, even when input, output and scratch space overlap.
        # Five blocks per token plus one for a visible pixel. Both wrap
        # branches have identical cost. Reserve an entire original iteration.
        return """
    const auto sp=local.r[4];
    auto &count=local.r[0], &height=local.r[1], &depth=local.r[3];
    auto &dst=local.r[5], &light=local.r[6];
    while(i<=8192-11-6 && int32_t(count)>1){
        const auto src=rd32(sp+44);
        const auto index=rd8(src);
        unsigned n=1;
        if(!index){
            if(src+1==sp+24 || src+1-(sp+44)<4)break;
            n=rd8(src+1);
            if(n>=count)break;
            wr8(sp+24,n);
            wr32(sp+44,src+2);
        }else{
            wr8(sp+24,index);
            wr32(sp+44,src+1);
            const auto h=rd32(sp+40)-uint32_t(int8_t(rd8(height)));
            const auto z=rd16(depth);
            wr32(sp+28,height+1);
            if(int32_t(h)<z){
                const auto shade=rd16(rd32(sp+60)+2*rd16(light));
                const auto palette=rd32(rd32(sp+16)+4);
                wr16(dst,rd16(palette+2*(shade|index)));
                ++i;
            }
        }
        i+=5;
        count-=n; height+=n; dst+=2*n; depth+=2*n; light+=2*n;
        const auto zring=rd32(@Z@),lring=rd32(@LIGHT@);
        if(depth>=rd32(zring+28))depth-=rd32(zring+32);
        if(light>=rd32(lring+28))light-=rd32(lring+32);
    }
""".replace('@Z@',hex(zbuf)).replace('@LIGHT@',hex(light))
    if loop in SPRITE_ROWS:
        digest, prefix = SPRITE_ROWS[loop]
        return prefix if sha256(source.encode()).hexdigest()==digest else ''
    if loop not in DEPTH_ROWS:
        return ''
    zbuf, light, digest = DEPTH_ROWS[loop]
    if sha256(source.encode()).hexdigest()!=digest:
        return ''
    # Each pixel costs four blocks, plus one when the Z test passes.
    # Allow for the longest pixel and reserve the full original loop.
    return """
    // Process a contiguous run before either circular buffer wraps.
    // The last pixel executes its original blocks to set flags, EAX,
    // EBX and the resume PC, even at the end of a slice.
    const auto sp=local.r[4],dst=local.r[7],capacity=guestCapacity;
    const auto count=sp<=capacity-45 ? rd32(sp+36) : 0u;
    if(count>=6 && count<=4096 && i<=8179 && dst>=4096 &&
       dst<=capacity-2*count && (dst+2*count<=sp+24 || dst>=sp+45)){
        const auto depth=local.r[2],light=local.r[6],zbuf=local.r[5];
        const auto input=rd32(sp+24),shades=rd32(sp+40);
        // The output and the deferred stack stores must not modify
        // any input, including the two lookup tables and their pointers.
        auto safe=[=](uint32_t p,uint32_t size){
            return p>=4096 && p<=capacity-size && (p+size<=sp+24 || p>=sp+45) &&
                   (p+size<=dst || p>=dst+2*count);
        };
        if(safe(@Z@,4) && safe(@LIGHT@,4) && safe(zbuf,32) && zbuf==rd32(@Z@) &&
           safe(rd32(@LIGHT@),32) && safe(local.r[1],8) && safe(rd32(local.r[1]+4),131072) &&
           safe(shades,131072) && safe(input,count) && safe(depth,2*count) && safe(light,2*count) &&
           depth+2*count<=rd32(zbuf+28) && light+2*count<=rd32(rd32(@LIGHT@)+28)){
            const auto palette=rd32(local.r[1]+4);
            const int32_t plane=rd32(sp+32);
            unsigned n=0;
            int lastIndex=-1;
            do{
                if(plane<rd16(depth+2*n)){
                    ++i;
                    lastIndex=rd8(input+n);
                    if(lastIndex){
                        const auto shade=rd16(shades+2*rd16(light+2*n));
                        wr16(dst+2*n,rd16(palette+2*(shade|lastIndex)));
                    }
                }
                i+=4;
                ++n;
            }while(n+1<count && i<=8179);
            if(lastIndex>=0)wr8(sp+44,lastIndex);
            wr32(sp+24,input+n);
            wr32(sp+36,count-n);
            local.r[2]+=2*n;local.r[6]+=2*n;local.r[7]+=2*n;
        }
    }
""".replace('@Z@',hex(zbuf)).replace('@LIGHT@',hex(light))


def pixel_function(loop, outgoing, prefix=''):
    # Keep each audited integer loop out of the large dispatch function.
    # Save its registers, flags and the last PC before returning to run().
    name = f'pixels_{loop[0]:08x}'
    body = prefix + '\n'.join(pixel_body(loop, outgoing, 'local', 'last'))
    function = f"""static __attribute__((noinline)) int {name}(X86 &state, int i, unsigned &last) {{
X86 local;
constexpr auto bytes=__builtin_offsetof(X86,eflags_df);
__builtin_memcpy(&local,&state,bytes);
{body}
__builtin_memcpy(&state,&local,bytes);
return i-1;
}}"""
    case = f'if (i <= {8192-len(loop)}) {{ i={name}(cpu,i,previous); continue; }}'
    return function, case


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
# A 16-bit pixel read locks a memory surface, queries its pitch and
# bytes per pixel, reads one sample and unlocks. Keep both calls to the
# format getter. It can change after any guest write, including a PUSH.
YURI_LOCK = (0x4115f0,0x411630,0x411604,0x411640,0x411540,0x411648,0x411612)
RA2_LOCK = (0x411370,0x4113b0,0x411384,0x4113c0,0x4112c0,0x4113c8,0x411392)
READ_PIXEL = (0x7bae60,*YURI_LOCK,0x7bae79,0x7bae7f,0x411630,0x7bae86,0x7bae8b,0x411570,0x7bae95)
BYTE_TAIL = (0x7bae9d,0x411570,0x7baea8)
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
    YURI_LOCK, READ_PIXEL,
    (0x7569f6,0x756a04,*READ_PIXEL,0x756a47,*READ_PIXEL,0x756a62),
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


# Only these passes operate on the entire CPU, including the x87 stack.
FULL_CONTEXT = {0x6f3270,0x6a29d0,0x6a8473,0x6a8477,0x7c5f00,0x70e140}


def path_bodies(src, parts, targets, candidates=OMEGA_PATHS):
    # Exclude hook sites, including private aliases, and custom dispatch.
    paths = [p for p in candidates if all(pc in targets and pc+0x5000000 not in targets for pc in p)]
    wanted = {pc for path in paths for pc in path}
    integer = {pc for path in paths if path[0] not in FULL_CONTEXT for pc in path}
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
            if pc in integer and set(re.findall(r'c->(\w+)',body)) - {'r','eip','eflags_cf','eflags_zf',
                                                      'eflags_sf','eflags_of','eflags_pf','eflags_af'}:
                raise ValueError(f'non-integer state in path at {pc:#x}')
            bodies[pc] = body
    return {p[0]:p for p in paths}, bodies


# A search visits opposite sides of a square in pairs. Predict the two
# complete inner loops for vacant cells. Each call, spill, return, bounds
# check and owner test still uses its translated body.
def search_pair(first, second, advance):
    def visit(row):
        start, valid, query, miss, check, owner, finish = row
        return (start, *OMEGA_CALLS[0], valid, query,
                0x6f8960, *OMEGA_CALLS[1], 0x6f8989,0x6f89bf,0x6f89cb,0x6f89d1,0x6f8a0f,0x6f8b4d,
                miss,check,owner,0x6f8c10,0x50b730,0x50b73f,0x50b743,0x50b74d,0x50b750,0x50b752,
                0x6f8c23,0x6f8c2b,0x6f8de3,finish)
    return (*visit(first), *visit(second), advance)


SEARCH_PAIRS = (
    search_pair((0x6f93de,0x6f9413,0x6f941b,0x6f9445,0x6f9563,0x6f956b,0x6f9577),
                (0x6f958f,0x6f95c4,0x6f95cc,0x6f95f2,0x6f9710,0x6f9718,0x6f9724),0x6f973c),
    search_pair((0x6f976d,0x6f979e,0x6f97a6,0x6f97d3,0x6f98f5,0x6f98fd,0x6f9909),
                (0x6f9921,0x6f9952,0x6f995a,0x6f9987,0x6f9aa9,0x6f9ab1,0x6f9abd),0x6f9ad5),
)
SEARCH_DIGEST = '162299702c0457f58e250b8f988167b83a76a2a0250fda746ef32f290eb1a014'


# Consecutive vacant pairs overwrite the same temporary stack slots. Scan
# only while BOTH cells follow the audited miss path, then replay the last
# such pair to reconstruct registers, flags, spill slots and the final PC.
SEARCH_PREFIX = """
extern "C" uint32_t guestCapacity();
template<bool vertical>
static inline unsigned vacant_pairs(X86 *c,unsigned available){
    const auto sp=c->r[4],actor=c->r[6],capacity=guestCapacity();
    if(available<41 || sp<60 || sp>capacity-120 ||
       (sp+120>0x87f7e8 && sp-60<0xa8b23c) || rd32(sp+60)!=0xffffffffu)return 0;
    auto separate=[=](uint32_t p,uint32_t size){
        return p<=capacity-size && (p+size<=sp-60 || p>=sp+120);
    };
    const int radius=rd32(sp+36),start=vertical?c->r[3]:rd32(sp+64);
    if(unsigned(radius)>512 || start < -512 || start>=radius-int(vertical) || !separate(actor,0x220) ||
       rd32(actor+0x11c))return 0;
    unsigned visit=20; // bounds, valid cell query and immediate miss
    if(!rd32(sp+32)){
        if(int32_t(rd32(sp+48))<0)return 0;
        const auto house=rd32(actor+0x21c);
        if(!separate(house,0x1ee))return 0;
        bool enabled=rd8(house+0x1ec)!=0;
        visit+=6;
        if(rd32(0xa8b238))++visit;
        else if(enabled)visit+=2;
        else{visit+=3;enabled=rd8(house+0x1ed)!=0;}
        if(!enabled){
            const uint32_t option=rd32(0x8871e0)+80u*rd32(house+0x184)+0x1581;
            if(!separate(option,1) || rd8(option))return 0;
            ++visit;
        }
    }
    const auto grid=rd32(0x87f7e8+0x13c);
    if(!grid || !separate(grid,0x100000))return 0;
    const int width=rd32(0x87f7e8+0xf4);
    const int extent=uint32_t(width)+2*rd32(0x87f7e8+0xf8);
    const int cx=int16_t(rd16(sp+88)),cy=int16_t(rd16(sp+90));
    const int low=int16_t(rd16(sp+(vertical?84:98)));
    auto empty=[=](int x,int y){
        if(x+y<=width || x-y>=width || y-x>=width || x+y>extent)return false;
        const unsigned index=512*y+x;
        if(index>=0x40000)return false;
        const auto cell=rd32(grid+4*index);
        return cell && separate(cell,0xec) && !rd32(cell+0xe8) && !rd32(cell+0xe4);
    };
    const unsigned cost=2*visit+1; // include the loop increment
    const int end=radius-int(vertical),limit=start+int(available/cost);
    int resume=start;
    for(int n=start;n<=end && n<=limit;n++){
        const int x=int16_t(cx+n),y=int16_t(cy+n);
        if(vertical){
            if(!empty(int16_t(cx+low),y) || !empty(int16_t(cx+radius),y))break;
        }else{
            if(!empty(x,int16_t(cy+low)) || !empty(x,int16_t(cy+radius)))break;
        }
        resume=n;
    }
    if(resume!=start){
        if(vertical)c->r[3]=resume;
        else wr32(sp+64,resume);
    }
    return (resume-start)*cost;
}
"""


def search_loops(text, pcs, paths, bodies):
    # Each step has its own expected successor, even when the two sides
    # share a callee. Only skip forward to a verified direct branch target.
    helpers = set()
    for head in sorted(set(pcs).intersection(paths)):
        path = paths[head]
        helpers.update(path)
        lines = [f'if (moBudget >= {len(path)-1}) {{',
                 'X86 local; constexpr auto bytes=__builtin_offsetof(X86,eflags_df);',
                 '__builtin_memcpy(&local,c,bytes);',
                 'unsigned remaining=moBudget+1, last;',
                 'do {',
                 f'remaining-=vacant_pairs<{"true" if head==0x6f976d else "false"}>(&local,remaining-{len(path)});']
        for i,pc in enumerate(path):
            lines.append(f'point_{i}: search_{pc:x}(&local); --remaining; last={pc}u;')
            if i+1<len(path):
                targets = chained_targets(bodies[pc],pc,False)
                if pc in (0x50b74d,0x50b750):
                    targets.add(0x6f8c23)  # shared return from the two early exits
                for dest in sorted(targets):
                    if dest!=path[i+1] and dest in path[i+2:]:
                        lines.append(f'if(local.eip=={dest}u) goto point_{path.index(dest,i+2)};')
                lines.append(f'if(local.eip!={path[i+1]}u) break;')
        lines += [f'}} while(remaining>={len(path)} && local.eip=={head}u);',
                  'moBudget=remaining; moLast=last;',
                  '__builtin_memcpy(c,&local,bytes); return; }']
        marker = f'void fn_{head:08x}(X86 *RECOMP_CTX c) {{'
        text = replace_once(text, marker, marker+'\n'+'\n'.join(lines)+'\n')
    if helpers:
        steps = ''.join(f'static inline __attribute__((always_inline)) void search_{pc:x}(X86 *c) {bodies[pc]}\n'
                        for pc in sorted(helpers))
        pos = text.index('\n',text.index('#define recomp_shim_call'))+1
        text = text[:pos]+SEARCH_PREFIX+steps+text[pos:]
    return text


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
        # A byte read takes the same three blocks as a word read. Keep
        # the format branch inside the trace, including the second pixel.
        # Check the real Unlock address and both returns on either path.
        alternate = {}
        if set(BYTE_TAIL)<=bodies.keys() and 0x7bae86 in path:
            alternate = dict(zip(READ_PIXEL[-3:], BYTE_TAIL))
            helpers.extend(BYTE_TAIL)
            lines.append('            unsigned pixelPC;')
        last = None
        for i,pc in enumerate(path):
            if pc in alternate and alternate[pc]!=pc:
                other=alternate[pc]
                lines.append(f'            if(state.eip=={other}u){{ step_{other:x}(&state); pixelPC={other}u; }}')
                lines.append(f'            else if(state.eip=={pc}u){{ step_{pc:x}(&state); pixelPC={pc}u; }}')
                lines.append(f'            else {{ moLast={last}; moBudget-={i-1}; break; }}')
                last='pixelPC'
                continue
            if i:
                lines.append(f'            if (state.eip != {pc}u) [[unlikely]] {{ moLast={last}; moBudget-={i-1}; break; }}')
            lines.append(f'            step_{pc:x}(&state);')
            last=f'{pc}u'
        lines.extend([f'            moLast={last}; moBudget-={len(path)-1};',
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


# SOV01T tests each terrain object against every damaged rectangle.
# The two final bounds blocks return to the intersection test. Place
# callees in execution order so a single iteration has a bounded cost.
TERRAIN_BOUNDS = (0x6e497c,0x6e498d,0x6e4994,0x6e49ad,0x6e49c6,0x6e49d1,0x6e49dc,0x6e49ff,
                  0x6e4a18,0x6e4a30,0x6e4a38,0x6e4a3c,0x6e4a40,0x6e4a50,0x6e4a5a,0x6e4a5e,
                  0x6e4a64,0x6e4a74,0x6e4a82,0x6e4a90,0x6e4a96,0x6e4a9c,0x6e4aa6,0x6e4aae)

# Shared virtual type getters. The terrain and building passes scan the
# same mixed vector in opposite directions and skip most entries.
OBJECT_TYPES = (0x6e4b00,0x453c40,0x423ec0,0x70a2d0,0x509800,0x60d010)
BUILDING_SCAN = (0x6a9fac,*OBJECT_TYPES,0x6a9fbc,0x6a9fc5,0x6a9fcf,0x6a9fdc,
                 0x450dd0,0x453c70,0x450de8,0x450e20,0x450e28,0x450e30,0x450e38,
                 0x450e40,0x450ee3,0x6a9ff7,0x6aa014,0x6aa022,0x6aa02c,0x6aa06b)
# Three diagonal tile passes call the same map bounds and cell helpers.
# The projection pass also runs the guest x87 conversion and rounding.
MAP_BOUNDS = (0x54aab0,0x54aaca,0x54aad4,0x54aada,0x54aae7)
MAP_CELL = (0x548070,0x548084,0x54808b,0x5480a5)
PROJECT_TILE = (0x6a29d0,0x6a2a6e,0x77f110,0x77f12b,0x6a2a87,0x6a2ac4,0x6a2adc,0x6a2aeb)
# After projection the renderer checks three adjacent cells. Fold only
# the normal in-bounds and border cases. Special tiles keep their exits.
TILE_NEIGHBORS = (*MAP_BOUNDS,0x6a865f,0x6a8667,*MAP_CELL,0x6a8680,0x6a869c,0x6a86a1,
                  0x6a86a3,0x6a86a7,0x6a86b2,0x6a86b8,0x6a870d,0x6a8713,0x6a8717,
                  0x6a8733,0x6a8786,0x6a885b)
RA2_TILES = (
    (0x6a74f2,*MAP_BOUNDS,0x6a7501,0x6a7509,*MAP_CELL,0x6a7518,0x6a7646),
    (0x6a76d4,*MAP_BOUNDS,0x6a76e3,0x6a76eb,*MAP_CELL,0x6a76fa,0x6a77e4),
    (0x6a8477,*MAP_BOUNDS,0x6a8486,0x6a848e,0x434820,0x6a84d6,
     *PROJECT_TILE,
     0x6a84fb,*MAP_CELL,0x6a851b,0x4755d0,0x4755e0,
     # Multi-frame tiles query the sprite through the +0x9c virtual slot.
     # Preserve the null, missing frame and alternate method exits.
     0x4755fa,0x52b730,0x5293d0,0x5293dd,0x5293f4,0x52b738,0x52b73e,
     0x52b755,0x52b761,0x475602,0x475614,0x47566e,0x6a8522),
    (0x43545c,0x435483,0x435495,0x43549d,0x4354ad,0x4354c9,0x4354db,0x4354f4,0x43541d),
    (0x48bee1,0x48bee8,0x48bef1,0x48bef2,0x48bef6,0x48bf17,0x48bf1a,0x48bf2c,0x48bf2f),
    (0x48a6e3,0x48a6ea,0x48a6f3,0x48a6f4,0x48a6f8,0x48a711,0x48a71a),
)
# Other entries also store the starting coordinate or loop counter
# immediately before the same call. Always use their own first block.
TILE_STARTS = {0x6a74ee:0x6a74f2,0x6a76d0:0x6a76d4,0x6a8473:0x6a8477}
RA2_DRAW_ROWS = (
    *RA2_TILES, RA2_LOCK, PROJECT_TILE,
    *((pc,*row[1:]) for row in RA2_TILES for pc,dest in TILE_STARTS.items() if row[0]==dest),
    (0x6a862a,*TILE_NEIGHBORS), (0x6a862c,*TILE_NEIGHBORS),
    (0x48bf3d,0x48bf4c,0x48bf7c,0x48bf8e,0x48bfdc,0x48bfec,0x48bfef,0x48bffa,0x48bffd,0x48c008,0x48c00b),
    (0x48a71e,0x48a725,0x48a743,0x48a755,0x48a77b,0x48a780,0x48a783,0x48a78e,0x48a791),
    (0x52d2c4,0x52d2db,0x52d324),
)
TERRAIN_SCAN = (0x6a9e5a,*OBJECT_TYPES,0x6a9e6a,0x6a9e73,0x5d4f10,0x6a9e7a,0x6a9e82,0x6a9e96,
                0x6a9ea4,0x6e4910,0x5d27b0,0x6e4900,0x5d27b8,0x41c300,0x6e4942,0x6e494c,
                *TERRAIN_BOUNDS,0x6a9ebf,0x6a9edc,0x6a9eea,0x6a9ef4,0x6a9f33)
RA2_DRAW_DIGESTS = {
    0x411370: 'ade284dde464e562e9d5b23d06467aa7dc320148c396ec890d49603ba071a75f',
    0x6a29d0: '54423d9bbec2053a8e987b71159837b342a0495e9f7b3c35109999389caa31a7',
    0x6a74ee: 'd20173087649a1ee4e0049933fa0d85eb4ba7415559199bd79770e1bfe94a8fb',
    0x6a76d0: '27317eab09f3808a863797163028a277095ce1a5e21588ac0db1519b102d5065',
    0x6a8473: '9a4398df4f41459862dc6f16aa81dfdc9fd3dd382030c192187b2d2e5410f0b7',
    0x6a862a: '1a0b482474baf43d4e42d18a4037dc9c164e9f39473e49bce3321f8ad6b0772b',
    0x6a862c: '090dfb1e62e058604f071d45df625efc7aa57f4c4b542d4f133d02530709c6ac',
    0x6a74f2: 'fb417f4ec957777be432c5b299e28d1e3117dfc9a6432c3357023626d46dcf18',
    0x6a76d4: 'c1e44f387202209b1f451617e7819c3f3b654afb44f627cb68f956b3e31c579d',
    0x6a8477: 'c9f87cfda1357b0679ca962e689c7a037c434640c041dc8f2d413298672affb8',
    0x43545c: '20aacdc41d91a9d734e58127602344237e51bf6fafc1337b424e4268b93396e0',
    0x48bee1: 'd225a6b8f8febbbc3dc0f5649b92d36b62173cac299751485af24112b4a3e9f7',
    0x48a6e3: '4dc6a7166a13be4eceb41ef7c8bc2259b0a6bb791bb3f2f334278a7c7fcb0d75',
    0x6a9e5a: 'e8c083f98db4192848b7716cf36a24b8e71fe44f931575ec2d48740ad94ae954',
    0x6a9fac: '746bf8047ec6275041fd7f5a37e396992771a9c0f7c3626647c4fed3829d54cb',
    0x48bf3d: '3653aa85944cf6a132695d39a6106b68cbbf71d263e5648772547b519e643490',
    0x48a71e: 'bb2bce109fdf174b0a5d84e3f4e566a2a15ac8142111947b67a20111aa43a2b2',
    0x52d2c4: '6fb4974cf0c76bc9a3b9494a77d87c7e4996e224bbbf39328b91cbed621d7daf',
}


# Ares calls two virtual getters for each candidate. Superweapon timers
# take a different path through an Ares callback, including the register
# snapshot on the guest stack. Retain both actual callback transitions.
OMEGA_TYPES = (0x31217d5,0x41c200,0x741490,0x51faf0,0x31217df,0x41cfd0,0x465db0,0x524d60,
               0x748180,0x31217e6,0x312180f)
OMEGA_COUNTS = (0x3121840,0x31218e2)
OMEGA_TIMERS = (0x4f8e34,0x6cbca0,0x6cbcaf,0x6cbcb3,0x6cbcd4,0x6cbcde,0x3135870,
                0x313587a,0x3135890,0x3135895,0x20520,0x6cbce3,0x6cbcfe,
                0x6cbd09,0x6cbd21,0x6cbe9d,0x4f8e4f,0x4f8e7b)

OMEGA_BRIDGE_DIGEST = '8993b90fcf2278cd176ca9707dd63dae0572092ce5793af8f69b2ebee7d19b36'


# Keep the x87 status test and the selected weapon lookup together. A
# return between the two would also unwind the chain of guest callers.
WEAPON_LOOKUP = (0x70e140,0x70e14d,0x70e154,0x750010,0x75001f,0x750025,0x70e15f,
                 0x70e17e,0x6f3270,0x459ee0,0x41c200,0x741490,0x51faf0,0x70e189,0x7177c0)
YURI_WEAPON = (*WEAPON_LOOKUP,0x70e190)
OMEGA_WEAPON = (0x70e17e,0x6f3270,0x459ee0,0x41c200,0x741490,0x51faf0,0x70e189,
                0x7177c0,0x3142510,0x314253b,0x20520,0x57177c0,0x70e190)
OMEGA_DETACH = (0x4d9978,0x4d998a,0x4d99aa,0x3148280,0x31482b4,0x31482bd,0x31482cb,
                0x20520,0x4d99d3,0x4d99f1,0x4d9a01,0x4d9a0f,0x4d9ac9,0x4d9b35,
                0x4d9b43,0x4d9b97,0x4d9beb)
YURI_ROWS = (
    # Type queries jump through the vtable a second time. Follow only
    # these exact methods. Unexpected jumps keep their original EIP.
    (0x6f3270,0x459ee0,0x41c200,0x741490,0x51faf0),
    # Occupied cells and early exits also reach this query independently.
    (0x6f8c10,0x50b730,0x50b73f,0x50b743,0x50b74d,0x50b750,0x50b752,0x6f8c23,0x6f8c2b,0x6f8de3),
    (0x4ec083,0x4ec087),
    (0x66154d,0x661551),
    (0x4914d5,0x4914e0,0x4914f1),
    (0x495120,0x495130,0x49513e,0x495181,0x495194,0x495197,0x4951a4,0x4951a7),
    (0x437e23,0x437e4e,0x437e60,0x437e63,0x437e72,0x437e82,0x437e9e,0x437eae,
     0x437ec4,0x437ec7,0x437d9d,0x437de9),
    (0x7c5f00,0x7c5f1b,0x7c5f26),
    YURI_WEAPON,
    (0x725947,0x425150,0x5f5230,0x5f524f,0x5f5257,0x5f5268,0x5f527a,0x425164,
     0x4251a3,0x4251b1,0x4251c9,0x4251e1,0x725957),
    (0x496880,0x496888,0x4968a6,0x4968bd,0x4968ce,0x4968d2,0x4968dc,0x4968df),
    (0x5ffc98,0x5ffdb0),
    (0x451b5e,0x451b62),
)


def extension_loops(src, parts, targets):
    # Keep the ordinary caller chain through virtual drawing and detach
    # calls in MO. Its extensions take different exits from vanilla YR.
    rows = YURI_ROWS
    if 'extension.cpp' in parts:
        rows = tuple(row for row in rows if row[0] not in (0x437e23,0x725947,0x70e140,0x7c5f00))
    paths, steps = path_bodies(src, parts, targets, rows)
    if 'extension.cpp' not in parts or 0x20520 not in targets:
        return paths, steps
    bridge = (src/'extension.cpp').read_bytes()
    if sha256(bridge).hexdigest() != OMEGA_BRIDGE_DIGEST:
        return paths, steps
    types, getters = path_bodies(src, parts, targets, (OMEGA_TYPES,OMEGA_COUNTS))
    paths.update(types)
    steps.update(getters)
    # Retain the original callback and its normal return helper. Each
    # alternate callback exit resumes at the actual PC in the snapshot.
    for group,site,index in ((OMEGA_TIMERS,0x6cbcde,1014),(OMEGA_WEAPON,0x7177c0,1225),
                             (OMEGA_DETACH,0x4d99aa,424)):
        entry = f'{{ omegaEnter(c,{index}); }}'
        if site not in targets:
            continue
        owner, = (name for name,pcs in parts.items() if site in pcs)
        if f'void fn_{site:08x}(X86 *c) {entry}' not in (src/owner).read_text().splitlines():
            continue
        plain = tuple(pc for pc in group if pc not in (site,0x20520))
        _, bodies = path_bodies(src, parts, targets, (plain,))
        if bodies:
            paths[group[0]] = group
            steps.update(bodies)
            steps[site] = entry
            steps[0x20520] = '{ fn_00020520(c); }'
    return paths, steps


# A common entry can still have different translated successors.
LOOP_DIGESTS = {
    0x6f3270: '7d4ef336b337d1bd0983da5e3873c051510ebb4add34caeafd86644145dbdfaf',
    0x6f8c10: '77f37997fdcd0f48bc87734a3515cf3594084046d3ab6506b8b617c6370ea3ef',
    0x4ec083: '0c66e1ee12a6a4c10a85f2fc5a41efa1763916ac02dae1d0a8209c410067b868',
    0x66154d: '33258f78d89e969eb4b171379ab640940b85ac6c4feb2665744e09f92dd7dde6',
    0x4914d5: '3598f9c7e63629e8958fe4e0c7522a4ec6b3be49808880d5df51ae16561fd803',
    0x495120: 'c276931f3ac905d316790045317485bb682d3b25220dcf3d38395991d85e0072',
    0x437e23: 'e227911d87bb195330f016697fddd06c472da4b8fb5c73a220f1b8d3f8b622f3',
    0x7c5f00: '8cefab4b35995485074f2f28098afecf47b2f837b4f6493b147fb900772d1d47',
    0x725947: 'fbd9cbccd507b31675273821da197c2132bfcb56c2c5bd960898305d1946a97d',
    0x31217d5: 'aa1343472e7223073d0d36594848d24ab328f22d3b8fdb0d19e6460b1c7e58c6',
    0x3121840: '51c585b1f5ef4926d97bb1cccb825431475e7db9380a44871c3ab6edbf76eed0',
    0x496880: 'e29869abd4311938227cb639a51463a3c9b2c3de120b38132fe6e7c267f0756b',
    0x5ffc98: '4ae21dcd43191774ddc2a8cbd61206b03f544891b4d55dad5e7c2bbc7f6e4919',
    0x451b5e: '0357f17c67ceb1f14c259bf2eb800a8915da6030a0f29e19e602aeeff1bad145',
    0x4f8e34: '806fba72174707f75fd46a7ad9270314aabf5872851d1e67833c685ae78042f8',
    0x4d9978: 'e818ec688b57e16760d5b3139f017f12dff9dc7c0cb1caee98d588274812b8c9',
    0x70e17e: '81b11c5046bcaafe6777e8cb6a22648d9312de35c71cd1e5bfb99897b162d630',
    0x70e140: '4d2988c033f64165888d8040db92dfc12773f9e41651051e2aac95ae8e9f8742',
}


# Predictions in addition to direct branches and the next listed block.
# Virtual calls and returns may have more than one common target. A
# prediction is only used if its destination occurs later in this region.
FORWARD_EXITS = {
    0x50b74d: (0x6f8c23,), 0x50b750: (0x6f8c23,),
    0x52b755: (0x475602,),
    0x6e494c: (0x6a9ebf,), 0x6e4aa6: (0x6a9ebf,),
    0x31217d5: (0x51faf0,0x741490), 0x741490: (0x31217df,0x70e189),
    0x31217df: (0x465db0,0x524d60,0x748180), 0x41cfd0: (0x31217e6,),
    0x465db0: (0x31217e6,), 0x524d60: (0x31217e6,), 0x75001f: (0x70e15f,),
    0x41c200: (0x31217df,0x70e189),
    0x3135890: (0x20520,), 0x20520: (0x6cbcfe,),
    0x6f3270: (0x41c200,0x741490,0x51faf0), 0x459ee0: (0x70e189,),
}



# Frequent loop entries in SOV01T and WITHERSHINS. Only the entry is a
# profile hint. Reconstruct the actual loop from each game's own blocks.
RA2_LOOPS = {
    0x41e3fc,0x41f123,0x42a095,0x453337,0x4744d9,0x4873b0,0x489df0,0x4e73a8,
    0x4f4e28,0x52cf63,0x52da69,0x52da7f,0x53e138,0x781f3c,0x785d30,0x787a5d,
}
YURI_LOOPS = {
    0x404298,0x40bba3,0x424b8b,0x42a07a,0x42a242,0x451fd0,0x45219d,0x4734d7,
    0x491756,0x493e43,0x4973ee,0x497956,0x498592,0x49878c,0x498982,0x49919d,
    0x4dddab,0x4ea023,0x4fa307,0x4fbc69,0x502d45,0x549529,0x54953f,0x556bcc,
    0x5b44a9,0x5b44d5,0x5fdd5a,0x63ec33,0x65c82e,0x6b7cae,0x6da569,0x704907,
    0x710824,0x71089f,0x7ba7af,0x7ca436,0x7cdaa0,0x7cf7cd,0x3114750,0x31281a0,
    0x3150030,
}


def local_loops(text, pcs, targets, heads):
    """Find short single-entry loops, without calls or internal backedges."""
    heads = heads.intersection(pcs, targets)
    if not heads:
        return {}
    # Whole blocks, with their original returns. A hook or an unsupported
    # successor ends the trace, even when its PC is inside the address span.
    bodies = {int(m[1],16):m[2] for m in re.finditer(
        r'void fn_([0-9a-f]{8})\(X86 \*RECOMP_CTX c\) (\{.*?\n\})',text,re.S)}
    loops = {}
    for head in sorted(heads):
        # Walk forward, then keep only nodes that lead back to this head.
        pending, edges = [head], {}
        while pending:
            pc = pending.pop()
            if pc in edges or pc not in targets or pc+0x5000000 in targets:
                continue
            body = bodies.get(pc,'')
            if 'recomp_call(' in body or 'recomp_shim_call(' in body:
                continue
            edges[pc] = chained_targets(body,pc,False)
            pending.extend(t for t in edges[pc] if pc<t<=head+512)
        cycle = set()
        for pc in sorted(edges,reverse=True):
            if head in edges[pc] or edges[pc] & cycle:
                cycle.add(pc)
        if head in cycle and 2<=len(cycle)<=16:
            loops[head] = {pc:bodies[pc] for pc in sorted(cycle)}
    return loops


# Consecutive negative intersection tests write the same scratch rectangle
# and the same stack slots. Replay the last complete terrain iteration to
# materialize them, including its incoming EBX saved by the bounds routine.
# All ordinary exits still run inside the digest-checked translated region.
TERRAIN_PREFIX = """
extern "C" uint32_t guestCapacity();
static inline unsigned terrain_prefix(X86 *c,unsigned available){
    const uint32_t sp=c->r[4],start=c->r[0],capacity=guestCapacity();
    if(!start || start>=0x100000 || sp<88 || sp>capacity-76 ||
       (sp+76>0x839630 && sp-88<0x8525b0) || rd32(sp+72)!=start)return 0;
    auto separate=[=](uint32_t addr,uint32_t bytes){
        return addr>=4096 && addr<=capacity-bytes && (addr+bytes<=sp-88 || addr>=sp+76);
    };
    const auto list=rd32(0x8525ac),camera=rd32(0x83996c);
    if(!separate(list,(start+1)*4) || !separate(camera,184))return 0;
    const uint32_t dx=rd32(0x839630)-rd32(camera+176),dy=rd32(0x839634)-rd32(camera+180);
    const uint32_t left=rd32(sp+16),top=rd32(sp+20),right=left+rd32(sp+24),bottom=top+rd32(sp+28);
    uint32_t index=start,saved=c->r[3],resume=start,ebx=saved,charge=0,prefix=0;
    while(charge<=available){
        const uint32_t obj=rd32(list+index*4);
        if(!separate(obj,200))break;
        const auto vt=rd32(obj);
        if(!separate(vt,296))break;
        const auto fn=rd32(vt+44);
        if(fn!=0x6e4b00){
            // Only look ahead from terrain. Otherwise every object in
            // a long non-terrain tail would rescan the remaining tail.
            if(index==start)break;
            if(fn!=0x453c40 && fn!=0x423ec0 && fn!=0x70a2d0 && fn!=0x509800 && fn!=0x60d010)break;
            charge+=4;
        }else{
            if(rd32(vt+0x44)!=0x5d4f10 || rd32(vt+0x124)!=0x6e4910 ||
               rd32(vt+0x84)!=0x6e4900 || !rd8(obj+0x7d) || rd8(obj+0xb5))break;
            const auto type=rd32(obj+0xb0);
            if(!separate(type,0x284) || rd8(type+0x283))break;
            const auto methods=rd32(type),sprite=rd32(type+0xa4);
            if(!separate(methods,0xa0) || rd32(methods+0x9c)!=0x41c300 || !separate(sprite,16))break;
            const int frames=int16_t(rd16(sprite+6));
            if(frames<=0 || !separate(sprite,16+24*(frames/2)))break;
            const auto a=sprite+8,b=a+24*(frames/2);
            const int ax=int16_t(rd16(a)),ay=int16_t(rd16(a+2)),aw=int16_t(rd16(a+4)),ah=int16_t(rd16(a+6));
            const int bx=int16_t(rd16(b)),by=int16_t(rd16(b+2)),bw=int16_t(rd16(b+4)),bh=int16_t(rd16(b+6));
            if(aw<=0 || ah<=0 || bw<=0 || bh<=0)break;
            // Expanding the far edge includes the guest's extra pixel.
            const int x0=ax<bx?ax:bx,y0=ay<by?ay:by;
            const int x1=ax+aw<bx+bw?bx+bw+1:ax+aw;
            const int y1=ay+ah<by+bh?by+bh+1:ay+ah;
            const uint32_t x=rd32(obj+192)+dx+x0-int16_t(rd16(sprite+2))/2;
            const uint32_t y=rd32(obj+196)+dy+y0-int16_t(rd16(sprite+4))/2;
            // Both positive frames visit 15 dispatch blocks, 16 bounds
            // blocks and the decrement, plus one to four comparisons.
            unsigned cost;
            if(int32_t(x)>=int32_t(right))cost=33;
            else if(int32_t(y)>=int32_t(bottom))cost=34;
            else if(int32_t(x+(x1-x0))<=int32_t(left))cost=35;
            else if(int32_t(y+(y1-y0))<=int32_t(top))cost=36;
            else break;
            resume=index; ebx=saved; prefix=charge;
            saved=cost==33?right:top;
            charge+=cost;
        }
        if(!index)break;
        --index;
    }
    if(prefix){
        c->r[0]=resume; c->r[3]=ebx; wr32(sp+72,resume);
    }
    return prefix;
}
"""


# The building pass walks the same vector forwards. Once a cached building
# rectangle is consumed, only another full lookup can replace its stack
# writes. Retain that lookup for the ordinary translated path.
BUILDING_PREFIX = """
extern "C" uint32_t guestCapacity();
static inline unsigned building_prefix(X86 *c,unsigned available){
    const uint32_t sp=c->r[4],start=c->r[0],capacity=guestCapacity();
    if(available<4 || sp<92 || sp>capacity-76 || rd32(sp+72)!=start ||
       (sp+76>0x839630 && sp-92<0x8525bc) || (sp+76>0xa40d13 && sp-92<=0xa40d13))return 0;
    auto separate=[=](uint32_t addr,uint32_t bytes){
        return addr>=4096 && addr<=capacity-bytes && (addr+bytes<=sp-92 || addr>=sp+76);
    };
    const auto list=rd32(0x8525ac),count=rd32(0x8525b8),camera=rd32(0x83996c);
    if(start>=count || count>0x100000 || !separate(list,count*4) || !separate(camera,184))return 0;
    const auto left=rd32(sp+16),top=rd32(sp+20),right=left+rd32(sp+24),bottom=top+rd32(sp+28);
    uint32_t saved=c->r[3],resume=start,ebx=saved,charge=0,prefix=0;
    bool bounds=false;
    for(unsigned i=start;i<count && charge<=available;++i){
        const auto obj=rd32(list+4*i);
        if(!separate(obj,4))break;
        const auto vt=rd32(obj);
        if(!separate(vt,0x128))break;
        const auto fn=rd32(vt+44);
        if(fn!=0x453c40){
            if(fn!=0x6e4b00 && fn!=0x423ec0 && fn!=0x70a2d0 && fn!=0x509800 && fn!=0x60d010)break;
            if(!bounds){resume=i;prefix=charge;}
            charge+=4;
            continue;
        }
        if(!separate(obj,0x5b8))break;
        const bool hidden=rd8(obj+0x5b7)!=0;
        if(hidden && !rd8(0xa40d13)){
            if(!bounds){resume=i;prefix=charge;}
            charge+=6;
            continue;
        }
        if(rd32(vt+0x124)!=0x450dd0 || rd32(vt+0xa8)!=0x453c70 ||
           rd32(obj+0x88)-128u!=rd32(obj+0x51c) || rd32(obj+0x8c)-128u!=rd32(obj+0x520) ||
           rd32(obj+0x90)!=rd32(obj+0x524) || rd32(camera+176)!=rd32(obj+0x528) ||
           rd32(camera+180)!=rd32(obj+0x52c))break;
        const auto x=rd32(0x839630)+rd32(obj+0x50c),y=rd32(0x839634)+rd32(obj+0x510);
        unsigned tests;
        if(int32_t(x)>=int32_t(right))tests=1;
        else if(int32_t(y)>=int32_t(bottom))tests=2;
        else if(int32_t(x+rd32(obj+0x514))<=int32_t(left))tests=3;
        else if(int32_t(y+rd32(obj+0x518))<=int32_t(top))tests=4;
        else break;
        bounds=true;resume=i;ebx=saved;prefix=charge;
        saved=tests==1?right:top;
        charge+=15+hidden+tests;
    }
    if(prefix){
        c->r[0]=resume;c->r[3]=ebx;wr32(sp+72,resume);
    }
    return prefix;
}
"""


# RA2's depth-writing variant has a different register layout and keeps
# the counter on the guest stack. A successful Z test costs one more block.
DEPTH_SPRITE_PREFIX = """
static inline unsigned depth_sprite_prefix(X86 *c,unsigned budget){
    const auto sp=c->r[4];
    auto &depth=c->r[0], &height=c->r[1], &src=c->r[3], &dst=c->r[5], &light=c->r[7];
    unsigned used=0;
    while(budget-used>=6){
        const auto count=rd32(sp+32);
        if(int32_t(count)<=1 || dst-(sp+31)<5)break;
        const auto index=rd8(src);
        unsigned n=1;
        if(!index){
            if(src+1==sp+24 || src+1-(sp+44)<4)break;
            n=rd8(src+1);
            if(n>=count)break;
            src+=2;
            wr8(sp+24,n);
            wr32(sp+44,src);
        }else{
            ++src;
            wr8(sp+24,index);
            wr32(sp+44,src);
            const auto plane=rd32(sp+40);
            if(int32_t(plane-uint32_t(int8_t(rd8(height))))<rd16(depth)){
                const auto shade=rd16(rd32(sp+28)+2*rd16(light));
                const auto palette=rd32(rd32(sp+16)+4);
                wr16(dst,rd16(palette+2*(shade|index)));
                wr16(depth,plane-uint32_t(int8_t(rd8(height))));
                ++used;
            }
        }
        wr32(sp+32,count-n);
        used+=5;
        height+=n; dst+=2*n; depth+=2*n; light+=2*n;
        const auto zring=rd32(0x839c6c),lring=rd32(0x8315b4);
        if(depth>=rd32(zring+28))depth-=rd32(zring+32);
        if(light>=rd32(lring+28))light-=rd32(lring+32);
    }
    return used;
}
"""


# In RA2 the terrain blitter stores five moving pointers in globals.
# Only defer those stores if the row and both tables miss the globals.
# Each iteration executes the comparison and exactly one of two tails.
TILE_PREFIX = """
extern "C" uint32_t guestCapacity();
static inline unsigned tile_prefix(X86 *c,unsigned available){
    const auto count=c->r[6],capacity=guestCapacity();
    if(count<5 || count>4096 || available<8)return 0;
    const auto depth=c->r[1],light=c->r[0],dst=rd32(0xa52f1c);
    const auto src=rd32(0xa52f08),heights=rd32(0xa52f0c);
    const auto palette=rd32(0xa52f10),shades=rd32(0xa52f20);
    auto safe=[=](uint32_t p,unsigned size){
        return p>=4096 && p<=capacity-size && (p+size<=0xa52f08 || p>=0xa52f58);
    };
    if(depth!=rd32(0xa52f14) || light!=rd32(0xa52f18) ||
       !safe(depth,2*count) || !safe(light,2*count) || !safe(dst,2*count) ||
       !safe(src,count) || !safe(heights,count) || !safe(palette,131072) ||
       !safe(shades,131072))return 0;
    const auto n=available/2<count?available/2:count-1;
    const auto plane=rd32(0xa52f54);
    for(unsigned i=0;i<n;i++){
        const uint16_t z=plane+rd8(heights+i);
        if(rd16(depth+2*i)<z)continue;
        wr16(depth+2*i,z);
        const auto shade=rd16(shades+2*rd16(light+2*i));
        wr16(dst+2*i,rd16(palette+2*(shade|rd8(src+i))));
        c->r[3]=rd32(0xa52f48);
    }
    c->r[6]-=n;c->r[0]+=2*n;c->r[1]+=2*n;
    wr32(0xa52f08,src+n);wr32(0xa52f0c,heights+n);wr32(0xa52f1c,dst+2*n);
    wr32(0xa52f14,c->r[1]);wr32(0xa52f18,c->r[0]);
    return n*2;
}
"""


# Both shadow blitters read a run length or test a signed height against
# a circular depth buffer. RA2 also writes the new depth. Preserve the
# order of guest accesses, including a second height read after painting.
SHADOW_PREFIX = """
template<bool ra2>
static inline unsigned shadow_prefix(X86 *c,unsigned budget){
    const auto sp=c->r[4];
    auto &src=c->r[ra2?1:5], &height=c->r[ra2?3:1], &count=c->r[ra2?5:3];
    auto &depth=c->r[ra2?0:2], &dst=c->r[6];
    unsigned used=0;
    // Leave the final token to the original blocks for flags, scratch
    // registers and last PC. A wrap replaces the last block.
    while(budget-used>=(ra2?5:4) && int32_t(count)>1){
        unsigned n=1;
        if(!rd8(src)){
            n=rd8(src+1);
            if(n>=count)break;
            wr8(sp+32,n);
            src+=2;
        }else{
            ++src;
            const auto h=rd32(sp+40)-uint32_t(int8_t(rd8(height)));
            if(int32_t(h)<rd16(depth)){
                const auto pixel=rd16(dst);
                const auto mask=rd16(rd32(sp+16)+4);
                const auto plane=ra2?rd32(sp+40):0;
                wr16(dst,(pixel>>1)&mask);
                if(ra2)wr16(depth,plane-uint32_t(int8_t(rd8(height))));
                if(ra2)++used;
            }
        }
        used+=4;
        height+=n; dst+=2*n; depth+=2*n; count-=n;
        const auto ring=rd32(ra2?0x839c6c:0x887644);
        if(depth>=rd32(ring+28))depth-=rd32(ring+32);
    }
    return used;
}
"""


# Two-block probes only. Reserve the final iteration for the translated
# comparison, flags and exit. All three loops are read-only.
PROBE_PREFIX = {
    0x4ec083: ('local.r[0]', 'local.r[2]', 'rd32(local.r[1]+4*n)==local.r[6]', 'local.r[1]+=4*n;'),
    0x451b5e: ('local.r[0]', '21u', 'rd32(local.r[1]+4*n)==local.r[2]', 'local.r[1]+=4*n;'),
    0x66154d: ('local.r[1]', 'local.r[7]', 'rd8(local.r[1]+local.r[2]+n+1)!=0', ''),
}


# For a standard weapon index the audited Ares callback pushes ESI,
# reads its argument and returns zero without editing the snapshot.
# Keep all guest stack writes, including the POPped word below it.
# The checks on both callers pin the bridge, handler and alias.
STANDARD_WEAPON = """
static inline void standard_weapon(X86 *c){
    const auto snapshot=c->r[4]-40,flags=x86_get_eflags(c);
    wr32(snapshot,0x7177c0);wr32(snapshot+4,flags);
    for(unsigned i=0;i<8;i++)wr32(snapshot+36-4*i,c->r[i]);
    wr32(snapshot-4,1225);wr32(snapshot-8,snapshot);
    wr32(snapshot-12,0x20520);wr32(snapshot-16,c->r[6]);
    x86_set_eflags(c,flags);
    c->eip=0x57177c0;
}
"""


def forward_region(text, pcs, bodies, digest=None):
    if digest is not None and (not set(pcs) <= bodies.keys() or
            sha256(''.join(bodies[p] for p in pcs).encode()).hexdigest()!=digest):
        return text
    # Only fuse a later entry if the actual PC matches, including virtual
    # calls and returns. Unexpected exits resume with the complete state
    # of the last executed block. Only the outer loop may branch back.
    steps = []
    lines = ['X86 local; constexpr auto bytes=__builtin_offsetof(X86,eflags_df);',
             '__builtin_memcpy(&local,c,bytes); local.backedge_count=c->backedge_count;', 'unsigned used=0;', 'do {']
    head = pcs[0]
    if digest is None or head in FULL_CONTEXT:
        # Use the complete context for discovered loops and x87 operations.
        # The restrict-qualified pointer keeps guest memory disjoint.
        lines[:2] = ['X86 &local=*c;']
    if pcs==BUILDING_SCAN and digest==RA2_DRAW_DIGESTS[0x6a9fac]:
        steps.append(BUILDING_PREFIX)
        lines.append(f'used+=building_prefix(&local,moBudget+1-used-{len(pcs)});')
    if pcs==TERRAIN_SCAN and digest==RA2_DRAW_DIGESTS[0x6a9e5a]:
        steps.append(TERRAIN_PREFIX)
        lines.append(f'used+=terrain_prefix(&local,moBudget+1-used-{len(pcs)});')
    if head==0x52d2c4 and digest==RA2_DRAW_DIGESTS[head]:
        steps.append(TILE_PREFIX)
        lines.insert(-1,f'used=tile_prefix(&local,moBudget+1-{len(pcs)});')
    if head==0x48bf3d and digest==RA2_DRAW_DIGESTS[head]:
        steps.append(DEPTH_SPRITE_PREFIX)
        lines.insert(-1,f'used=depth_sprite_prefix(&local,moBudget+1-{len(pcs)});')
    if head in PROBE_PREFIX and digest==LOOP_DIGESTS[head]:
        index,limit,match,advance = PROBE_PREFIX[head]
        lines.insert(-1,f"""
        if({index}<{limit} && {limit}<=0x7fffffffu){{
            unsigned count={limit}-{index}-1;
            if(count>(moBudget-1)/2)count=(moBudget-1)/2;
            unsigned n=0;
            while(n<count && !({match}))++n;
            {index}+=n; {advance} used=2*n;
        }}""")
    if head==0x4914d5 and digest==LOOP_DIGESTS[head]:
        # Transparent pixels leave EBX and the upper bytes of EAX intact.
        lines.insert(-1,"""
        while(moBudget-used>=4 && local.r[7]>1){
            const auto index=rd8(local.r[6]++);
            wr8(local.r[4]+24,index);
            if(index){
                local.r[3]=rd32(local.r[1]+4);
                local.r[0]=rd8(local.r[3]+index);
                wr8(local.r[2],local.r[0]);
            }
            ++local.r[2]; --local.r[7]; used+=2;
        }""")
    if ((head==0x48a71e and digest==RA2_DRAW_DIGESTS[head]) or
            (head==0x496880 and digest==LOOP_DIGESTS[head])):
        steps.append(SHADOW_PREFIX)
        ra2 = 'true' if head==0x48a71e else 'false'
        lines.append(f'used+=shadow_prefix<{ra2}>(&local,moBudget+1-used-{len(pcs)});')
    if 0x20520 in pcs:
        # The extension bridge also reads and restores DF and miscellaneous flags.
        if head not in FULL_CONTEXT:
            lines[0] = 'X86 local; constexpr auto bytes=__builtin_offsetof(X86,st);'
        steps.append('void omegaEnter(X86*,unsigned); void fn_00020520(X86*);')
    for i,pc in enumerate(pcs):
        steps.append(f'static inline __attribute__((always_inline)) void part_{head:x}_{pc:x}(X86 *c) {bodies[pc]}')
        if pc==0x7177c0 and pcs==OMEGA_WEAPON and digest==LOOP_DIGESTS[head]:
            steps.append(STANDARD_WEAPON)
            lines.append(f'forward_{pc:x}:')
            lines.append('if(int32_t(rd32(local.r[4]+4))<18){standard_weapon(&local); used+=4; goto forward_57177c0;}')
            lines.append(f'part_{head:x}_{pc:x}(&local); ++used;')
        else:
            lines.append(f'forward_{pc:x}: part_{head:x}_{pc:x}(&local); ++used;')
        dests = chained_targets(bodies[pc],pc,False)
        if pc in (0x6a9e5a,0x6a9fac):
            dests.update(OBJECT_TYPES)
        elif pc in OBJECT_TYPES:
            dests.add(0x6a9e6a if head==0x6a9e5a else 0x6a9fbc)
        elif i+1<len(pcs):
            dests.add(pcs[i+1])
        dests.update(FORWARD_EXITS.get(pc, ()))
        for dest in sorted(dests):
            if dest in pcs[i+1:]:
                lines.append(f'if(local.eip=={dest}u) goto forward_{dest:x};')
        lines.append(f'moLast={pc}u;')
        if head in dests:
            lines.append(f'if(local.eip=={head}u) continue;')
        lines.append('break;')
    lines += [f'}} while(moBudget+1-used>={len(pcs)});',
              'c->backedge_count=local.backedge_count; __builtin_memcpy(c,&local,bytes); moBudget-=used-1; return;']
    if digest is None or head in FULL_CONTEXT:
        lines[-1]='moBudget-=used-1; return;'
    marker = f'void fn_{pcs[0]:08x}(X86 *RECOMP_CTX c) {{'
    return replace_once(text, marker, '\n'.join(steps)+'\n'+marker+
                        f'\n    if (moBudget >= {len(pcs)-1}) {{\n'+'\n'.join(lines)+'\n    }')


REFERENCE_SCAN_DIGEST = '5e96656f05098d45c89292a603e648882a644ca9f55881b57b9204bb979e0960'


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
        # Detaching an object checks eight consecutive references. Each
        # comparison and its taken or untaken store cost two blocks. Keep
        # the final pair (or partial pair) for the original flags and EIP.
        if region[0] == 0x707acd:
            raw = ''.join(text[text.index(f'void fn_{pc:08x}('):end+1]
                          for _, end, pc in spans[:3])
            if sha256(raw.encode()).hexdigest() == REFERENCE_SCAN_DIGEST:
                parts.insert(0, '''
    while (moBudget >= 2 && c->r[1] > 1 && c->r[1] <= 8) {
        if (rd32(c->r[0]) == c->r[5]) wr32(c->r[0],c->r[3]);
        c->r[0]+=4;
        --c->r[1];
        moBudget-=2;
    }''')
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
BASE_MISS = BUILDING_MISS[1:BUILDING_MISS.index(0x44e904)]
# Optional reference lists visited by the two callbacks. A miss walks
# the list backwards, dereferencing each entry once before comparing.
LINK_BLOCKS = (0x707b13,0x471f90,0x471fe6,0x471f9a,0x471f9f,0x471fdb,0x471fde,
               0x314a921,0x314a932,0x707b23,0x6b7c60,0x6b7c8d,0x6b7ca2,
               0x6b7ca8,0x6b7cae,0x6b7cb4,0x6b7cbc,0x6b7ccf)
BUILDING_DIGEST = 'b96ee08c2d1c9eaae7f48a4445a22cf7954b698a764bba31b79c3dafa6107d8d'


# The target scorer asks the virtual weapon getter three times per
# nonempty slot. Only the last call's stack frame survives. Check the
# complete read-only path, including all return sites and the MO bridge.
SCORE_BLOCKS = (0x6f3970,0x6f3984,0x6f398e,0x717880,0x6f3995,0x6f39f4,0x6f3a00,
                0x6f3a05,0x6f3a11,0x6f3a25,0x6f3a3e,0x6f3a43,0x6f3a4f,0x6f3a65,
                0x6f3a70,0x6f3a78)
SCORE_BUILDING = (0x4526f0,0x452734,0x458dd0,0x458de0,0x458dfc,0x45273e,0x4527b4,0x4527bc)
SCORE_GETTERS = (0x459ee0,0x41c200,0x741490,0x51faf0)
SCORE_LOOKUP = (0x70e140,0x70e154,0x750010,0x750025,0x70e15f,0x70e17e,0x6f3270,0x70e189,
                0x7177c0,0x70e190)
SCORE_HOOK = (0x3142510,0x314253b,0x20520,0x57177c0)
SCORE_DIGESTS = {True:'846eee606f36a19dab59fb7d03af52a2888f2479e5a83807b2869e9609305ded',False:'082526b5f69c630a10936affa5fcad9e7a9adc8ed373a2ccce6788abaa3c3a9e'}


def score_blocks(src, parts, targets):
    omega = 'extension.cpp' in parts
    required = set(SCORE_BLOCKS + SCORE_BUILDING + SCORE_GETTERS + SCORE_LOOKUP +
                   (SCORE_HOOK if omega else ()))
    if not required <= targets or any(pc+0x5000000 in targets for pc in required
                                     if not (omega and pc==0x7177c0)):
        return {}
    bodies = {}
    if omega:
        if sha256((src/'extension.cpp').read_bytes()).hexdigest()!=OMEGA_BRIDGE_DIGEST:
            return {}
        bodies[0x20520] = '{ fn_00020520(c); }'
    for name, pcs in parts.items():
        selected = required.intersection(pcs)-{0x20520}
        if not selected:
            continue
        text = (src/name).read_text()
        for pc in selected:
            start = text.index('{',text.index(f'void fn_{pc:08x}('))
            end = text.index('\n',start) if omega and pc==0x7177c0 else text.index('\n}',start)+2
            bodies[pc] = text[start:end]
    digest = sha256(''.join(bodies[pc] for pc in sorted(bodies)).encode()).hexdigest()
    return bodies if digest==SCORE_DIGESTS[omega] else {}


def weapon_score(bodies):
    if not bodies:
        return ''
    omega = 0x20520 in bodies
    # Compile the real final lookup, including the guest x87 operation,
    # callback stack and epilogue. Earlier identical FLD/FCOMP pairs
    # overwrite the same x87 slot and produce the same status bits.
    calls = set()
    def step(*pcs):
        calls.update(pcs)
        return ' '.join(f'score_{pc:x}(c);' for pc in pcs)

    code = f"""
extern "C" uint32_t guestCapacity();
static inline unsigned weapon_score(X86 *c){{
    const uint32_t obj=c->r[1],sp=c->r[4],capacity=guestCapacity();
    // Nothing read by any elided call may alias the guest stack writes.
    if(sp<128 || sp>capacity-8 || rd32(sp+4)!=0xffffffffu)return 0;
    auto separate=[=](uint32_t p,uint32_t bytes){{
        return p>=0x10000 && p<=capacity-bytes && (p+bytes<=sp-128 || p>=sp+8);
    }};
    if(!separate(obj,0x703) || !separate(0x7e37b4,4))return 0;
    const auto vt=rd32(obj);
    if(!separate(vt,0x404) || rd32(vt+0x84)!=0x6f3270)return 0;
    const auto method=rd32(vt+0x3f8),kind=rd32(vt+0x88);
    const bool building=method==0x4526f0;
    if(!building && method!=0x70e140)return 0;
    uint32_t type;
    if(kind==0x459ee0)type=rd32(obj+0x520);
    else if(kind==0x51faf0)type=rd32(obj+0x6c0);
    else if(kind==0x41c200 || kind==0x741490)type=rd32(obj+0x6c4);
    else return 0;
    if(!separate(type,0x900) || int32_t(rd32(type+0x808))>0 ||
       !(rdf32(obj+0x150)<rdf32(0x7e37b4)))return 0;
    bool extra=false;
    unsigned cost={15 if omega else 11};
    if(building){{
        if(kind!=0x459ee0 || rd8(obj+0x702) || rd32(vt+0x400)!=0x458dd0 ||
           !separate(type,0x157d))return 0;
        extra=rd8(type+0x157b)!=0;
        if(extra && rd8(type+0x157c))return 0;
        cost+=7+extra;
    }}
    const auto primary=rd32(type+0x898),secondary=rd32(type+0x8b4);
    if(!separate(primary,0xa8) || (secondary && !separate(secondary,0xa8)))return 0;
    {step(0x6f3970)}
    c->r[7]=rd32(primary+0xa4);
    if(secondary){{
        c->r[7]+=rd32(primary+0x98);
        c->r[3]=1; c->r[0]=type+0x8b4;
        {step(0x6f3a4f)}
    }}else{{
        c->r[0]=type+0x898;
        {step(0x6f3a25)}
    }}
    if(building){{
        {step(0x4526f0,0x452734,0x458dd0)}
        if(extra){step(0x458de0)}
        {step(0x458dfc,0x45273e,0x4527b4)}
    }}
    {step(*SCORE_LOOKUP[:7])}
    if(kind==0x459ee0){step(0x459ee0)}
    else if(kind==0x51faf0){step(0x51faf0)}
    else {step(0x41c200)}
    {step(0x70e189)}
    {('standard_weapon(c); '+step(0x57177c0)) if omega else step(0x7177c0)}
    {step(0x70e190)}
    if(building){step(0x4527bc)}
    if(secondary){{ {step(0x6f3a65)} }}
    else{{ {step(0x6f3a3e,0x6f3a70)} }}
    {step(0x6f3a78)}
    return secondary ? 17+6*cost : 15+4*cost;
}}
"""
    declarations = STANDARD_WEAPON if omega else ''
    return declarations + ''.join(f'static inline __attribute__((always_inline)) void score_{pc:x}(X86 *c) {bodies[pc]}\n'
                                 for pc in sorted(calls)) + code


def reference_blocks_match(src, parts, targets, blocks, hooks, expected, *, bridge=False):
    required = set(blocks) - {0x20520}
    if not targets.issuperset(blocks) or any(pc+0x5000000 in targets for pc in required-hooks):
        return False
    digest = sha256()
    if bridge:
        if 'extension.cpp' not in parts:
            return False
        digest.update((src/'extension.cpp').read_bytes())
    for name, pcs in sorted(parts.items()):
        selected = required.intersection(pcs)
        if not selected:
            continue
        text = (src/name).read_text()
        for pc in sorted(selected):
            pos = text.index(f'void fn_{pc:08x}(')
            end = text.index('\n',pos) if pc in hooks else text.index('\n}',pos)+2
            digest.update(text[pos:end].encode())
    return digest.hexdigest()==expected


def building_miss(src, parts, targets):
    if (len(BUILDING_MISS),len(BUILDING_OTHER)) != (122,105):
        return ''
    if not reference_blocks_match(src, parts, targets, BUILDING_MISS+BUILDING_OTHER+LINK_BLOCKS,
                                  {0x707b09,0x707b19}, BUILDING_DIGEST, bridge=True):
        return ''
    return """
extern "C" uint32_t guestCapacity();
void fn_00707ca4(X86*);
template<bool building,unsigned frame=12,unsigned below=108>
static inline unsigned reference_cost(uint32_t sp,uint32_t obj,uint32_t target,
                                      unsigned *snapshot=nullptr) {
    // MO allocates objects above the core header's default 256 MiB.
    const uint32_t capacity=guestCapacity();
    // A temporary stack write must never be observed through any pointer.
    auto separate=[sp,capacity](uint32_t a,uint32_t len){
        return a>=0x10000 && a<=capacity-len && (a>=sp+frame || a+len<=sp-below);
    };
    if(!separate(obj,0x680) || !separate(target,0x119) ||
       !separate(0xa8e7ac,4) || rd32(0xa8e7ac))return 0;
    auto slot=[&](uint32_t a,uint32_t off,uint32_t pc){
        return separate(a,off+4) && rd32(a+off)==pc;
    };
    // Verify virtual targets, object type and vector lengths before committing.
    const uint32_t members=rd32(obj+0xe4), count=rd32(obj+0xe8);
    if(count>1 || (count && (!separate(members,4) || rd32(members)==target)) ||
       !slot(rd32(obj),0xc4,0x41c010) || !slot(rd32(obj+0x470),0x10,0x4e0550))return 0;
    uint32_t kind=0;
    if constexpr(building){
        const auto type=rd32(obj+0x520);
        if(!count || !separate(type,0x16ae) || rd8(type+0x16ad) ||
           !slot(rd32(obj+0x66c),0x10,0x45a610) || !slot(rd32(target+4),0xc,0x410210) ||
           !separate(rd32(target),0x30) || rd32(obj+0x67c))return 0;
        kind=rd32(rd32(target)+0x2c);
        if(kind!=0x426580 && kind!=0x46b550)return 0;
        if(kind==0x426580 && rd8(target+0x118))return 0;
    }
    if(rd32(obj+0x118) || rd8(obj+0x1d8) || rd32(obj+0x274) ||
       rd32(obj+0x294) || rd32(obj+0x468) ||
       rd32(obj+0x480))return 0;
    auto ref=[=](unsigned i){return rd32(obj+i)==target;};
    if(ref(0x34)||ref(0x30)||ref(0x88)||ref(0x2d4)||ref(0x2e0)||ref(0x2cc)||
       ref(0x278)||ref(0x428)||ref(0x2e4)||ref(0x1cc)||ref(0x11c)||ref(0x1d0)||
       ref(0x1d4)||ref(0x2c8)||ref(0x130)||ref(0x2b4)||ref(0x2b8)||ref(0x21c)||
       ref(0x324)||ref(0x500)||ref(0x218)||ref(0x2c0)||ref(0x2a8)||ref(0x2ac)||
       ref(0x2b0)||ref(0x434)||ref(0x12c))return 0;
    if(building && (ref(0x540)||ref(0x548)||ref(0x524)||
       ref(0x600)||ref(0x614)||ref(0x57c)||ref(0x520)))return 0;
    for(unsigned i=0;i<8;i++)if(ref(0x304+4*i))return 0;
    if(kind==0x426580)for(unsigned i=0;i<8;i++)if(ref(0x5c8+4*i))return 0;
    if(building)for(unsigned i=0;i<3;i++)if(ref(0x5ec+4*i))return 0;

    unsigned cost=building ? (kind==0x426580 ? @FULL@ : @OTHER@) : @BASE@ - (count ? 0 : 2);
    const auto first=rd32(obj+0x2bc),second=rd32(obj+0x2d0);
    if(!(first|second))return cost;
    // Only the read-only exits may be combined. The snapshot for the
    // second callback includes the flags left by the first traversal.
    auto misses=[&](uint32_t p,unsigned offset,unsigned &carry){
        const auto n=rd32(p+offset+12),items=rd32(p+offset);
        if(n>32 || (n && !separate(items,4*n)))return false;
        for(unsigned i=n;i;--i){
            const auto item=rd32(items+4*(i-1));
            if(!separate(item,4) || rd32(item)==target)return false;
            carry=rd32(item)<target;
        }
        cost+=2*n;
        return true;
    };
    unsigned carry=0;
    if(first){
        if(!separate(first,0x38) || !misses(first,0x28,carry))return 0;
        cost+=3;
        // DEC EDI produced -1. CF survives from the final CMP.
        if(snapshot)*snapshot=0x94u|carry;
    }
    if(second){
        if(!separate(second,0x70) || rd32(second+0x68)==target ||
           rd32(second+0x6c)==target || rd32(second+0x24)==target ||
           !misses(second,0x3c,carry))return 0;
        cost+=7;
    }
    return cost;
}
template<bool building>
static inline unsigned reference_miss(X86 *c,unsigned available) {
    const uint32_t sp=c->r[4], obj=c->r[1];
    if(sp<108 || sp>guestCapacity()-12 || !rd8(sp+8))return 0;
    const uint32_t target=rd32(sp+4);
    unsigned snapshot=0x44;
    const unsigned cost=reference_cost<building>(sp,obj,target,&snapshot);
    if(!cost || cost>available)return 0;
    // 6b7c60 saves EBX over the callback's saved EBP.
    const auto saved=rd32(obj+0x2d0) ? 0u : target;
    // The final CMP 0,0 leaves ZF and PF set.
    c->eflags_cf=c->eflags_of=c->eflags_sf=c->eflags_af=0;
    c->eflags_zf=c->eflags_pf=1;
    const auto flags=x86_get_eflags(c);
    x86_set_eflags(c,flags);
    const auto hookFlags=(flags&~0x44u)|snapshot;
    // Preserve popped stack words, including the second hook frame partly
    // overwritten by the final vector calls. The local gap stays untouched.
    wr32(sp+8,target);
    if constexpr(!building){
        // At 707ca4 the final ADD ESP still has to produce its flags.
        // Use the original epilogue with the exact saved words and registers.
        wr8(sp+4,1);
        wr32(sp-20,c->r[3]); wr32(sp-24,c->r[5]); wr32(sp-28,c->r[6]); wr32(sp-32,c->r[7]);
        wr32(sp-36,sp+8); wr32(sp-40,0x707c7e); wr32(sp-44,obj+0x470); wr32(sp-48,0);
        wr32(sp-52,sp-32); wr32(sp-56,saved); wr32(sp-60,obj); wr32(sp-64,rd32(obj+0x1d0));
        wr32(sp-68,hookFlags); wr32(sp-72,0x707b19); wr32(sp-76,1174);
        wr32(sp-80,sp-72); wr32(sp-84,0x20520);
        c->r[0]=0xffffffffu; c->r[1]=obj+0x470; c->r[2]=0;
        c->r[4]=sp-32; c->eip=0x707ca4;
        fn_00707ca4(c);
        return cost;
    }
    wr32(sp-4,c->r[3]); wr32(sp-8,c->r[5]); wr32(sp-12,c->r[6]); wr32(sp-16,c->r[7]);
    wr32(sp-20,sp+8); wr32(sp-24,0x44ea92); wr32(sp-28,obj);
    wr32(sp-44,c->r[3]); wr32(sp-48,target); wr32(sp-52,obj); wr32(sp-56,c->r[7]);
    wr32(sp-60,sp-16); wr32(sp-64,0x707c7e); wr32(sp-68,obj+0x470); wr32(sp-72,0);
    wr32(sp-76,sp-56); wr32(sp-80,saved); wr32(sp-84,obj); wr32(sp-88,rd32(obj+0x1d0));
    wr32(sp-92,hookFlags); wr32(sp-96,0x707b19); wr32(sp-100,1174);
    wr32(sp-104,sp-96); wr32(sp-108,0x20520);
    c->r[0]=c->r[2]=0; c->r[1]=obj+0x66c;
    c->eip=rd32(sp); c->r[4]=sp+12;
    return cost;
}
static inline unsigned building_miss(X86 *c,unsigned available=8192) { return reference_miss<true>(c,available); }
static inline unsigned base_miss(X86 *c,unsigned available=8192) { return reference_miss<false>(c,available); }
""".replace('@BASE@',str(len(BASE_MISS))).replace('@FULL@',str(len(BUILDING_MISS))).replace('@OTHER@',str(len(BUILDING_OTHER)))


# A building pass can visit hundreds of objects for the same removed
# target. Only the last miss leaves visible scratch words. Reserve that
# iteration in full, including its real CALL, both hooks and the index CMP.
DETACH_LOOP = (0x725a2e,0x725a3d)
DETACH_LOOP_DIGEST = 'e5e22ca0caa36943995e9b89d90e715e8233964fc5f7b1abcb34a97fe9b35ae8'


def detach_loop(text, targets):
    digest = sha256()
    for pc in DETACH_LOOP:
        if pc not in targets or pc+0x5000000 in targets:
            return ''
        start = text.find(f'void fn_{pc:08x}(')
        if start<0:
            return ''
        digest.update(text[start:text.index('\n}',start)+2].encode())
    if digest.hexdigest()!=DETACH_LOOP_DIGEST:
        return ''
    return """
static inline unsigned detach_prefix(X86 *c,unsigned available){
    const uint32_t capacity=guestCapacity(),top=c->r[4],start=c->r[3];
    if(available<@SHORT@+@FULL@ || top<120 || top>capacity || !uint8_t(c->r[7]) ||
       (top>0xb0f5bc && top-120<0xb0f5cc))return 0;
    const uint32_t count=rd32(0xb0f5c8),list=rd32(0xb0f5bc);
    if(count>0x100000 || start>=count || list<0x10000 || list>capacity-4*count ||
       (list<top && list+4*count>top-120))return 0;
    unsigned used=0,resume=start,charge=0;
    for(unsigned i=start;i<count && available-used>=@FULL@;i++){
        const auto obj=rd32(list+4*i);
        const auto cost=reference_cost<true>(top-12,obj,c->r[6]);
        // reference_cost has checked the object and its vtable through +0xc4.
        if(!cost || cost+2>available-used || rd32(rd32(obj)+0x28)!=0x44e8f0)break;
        resume=i;
        charge=used;
        used+=cost+2;
    }
    c->r[3]=resume;
    return charge;
}
""".replace('@SHORT@',str(len(BUILDING_OTHER)+2)).replace('@FULL@',str(len(BUILDING_MISS)+2))


# The mixed removal list dispatches through +0x28. Mobile objects share
# the 4d9960 base and Ares callback, but have different final checks.
MIXED_LOOP = (0x725947,0x725957)
MOBILE_WRAPPERS = (
    (0x41b660,0x41b673,0x41b685,0x41b693),
    (0x51aa10,0x51aa23,0x51aa35),
    (0x7446e0,0x7446f3,0x744705,0x744713),
)
ANIMATION_WRAPPER = (0x425150,0x425164,0x4251a3,0x4251b1,0x4251c9,0x4251e1)
MIXED_BLOCKS = (*MIXED_LOOP,0x4d9960,*OMEGA_DETACH,*ANIMATION_WRAPPER,
                *(pc for path in MOBILE_WRAPPERS for pc in path))
MIXED_DIGEST = '847dcab2a599f16c105b2f78654819772e612535be97773e20eacd58ffa49bd8'


def mixed_detach(src, parts, targets):
    # building_miss already pins the shared base, animation parent,
    # callback bridge and building paths. Also pin the mixed loop, its
    # wrappers and the third callback, including its overridden entry.
    if not reference_blocks_match(src, parts, targets, MIXED_BLOCKS, {0x4d99aa}, MIXED_DIGEST):
        return ''
    return """
static inline unsigned mixed_prefix(X86 *c,unsigned available){
    const auto top=c->r[4],start=c->r[5],target=c->r[6],capacity=guestCapacity();
    // The two wrappers enter the shared base with ESP at top-72.
    // Protect the entire scratch range, including outer saved registers.
    if(available<26 || !uint8_t(c->r[7]) || top<180 || top>capacity ||
       (top>0xb0f724 && top-180<0xb0f734))return 0;
    auto separate=[=](uint32_t p,uint32_t size){
        return p>=0x10000 && p<=capacity-size && (p>=top || p+size<=top-180);
    };
    const auto count=rd32(0xb0f730),list=rd32(0xb0f724);
    if(!target || count>0x100000 || start>=count || count-start<2 ||
       !separate(list,4*count))return 0;
    // An animation writes the top 36 bytes. A building covers them
    // and writes through top-120. All three mobile wrappers cover the
    // building writes except for two words in their local stack gap.
    // Replay the last deepest frame, saving those two words if needed.
    unsigned used=0,resume=start,charge=0,depth=0;
    uint32_t link=0,building=0,savedLink=0,savedBuilding=0;
    for(unsigned i=start;i<count;i++){
        const auto obj=rd32(list+4*i);
        if(!separate(obj,0x184))break;
        const auto vt=rd32(obj);
        if(!separate(vt,0x2c))break;
        const auto entry=rd32(vt+0x28);
        auto ref=[=](unsigned offset){return rd32(obj+offset)==target;};
        unsigned cost;
        if(entry==0x425150){
            if(ref(0x34)||ref(0x30)||ref(0x88)||ref(0xcc)||ref(0xc8)||ref(0x17c)||ref(0x180))break;
            cost=13;
        }else if(entry==0x44e8f0){
            // Earlier mobile calls can write below the building frame.
            cost=reference_cost<true,12,168>(top-12,obj,target);
            if(!cost)break;
            cost+=2;
        }else{
            if(entry!=0x41b660 && entry!=0x51aa10 && entry!=0x7446e0)break;
            if(!separate(obj,0x6d0) || obj==target || rd32(obj+0x694) ||
               rd32(obj+0x5bc) || rd32(obj+0x598) || ref(0x5d4) || ref(0x5d8) ||
               ref(0x5a8) || ref(0x5a4) || ref(0x5cc) || ref(0x5c8))break;
            if(entry==0x51aa10 ? ref(0x6c0) : (ref(0x6c4) || ref(entry==0x41b660?0x6cc:0x6c8)))break;
            cost=reference_cost<false,72>(top-72,obj,target);
            if(!cost)break;
            // Two loop blocks, wrapper, base call site and 17 post-call blocks.
            cost+=2+(entry==0x51aa10?3:4)+1+17;
        }
        if(cost>available-used)break;
        const unsigned frame=entry==0x425150 ? 1 : entry==0x44e8f0 ? 2 : 3;
        if(frame>=depth){
            depth=frame;
            resume=i;
            charge=used;
            savedLink=link;
            savedBuilding=building;
        }
        if(frame==1)link=0x425164;
        if(frame==2){link=0x44ea92;building=obj;}
        used+=cost;
    }
    if(depth==3){
        if(savedLink)wr32(top-36,savedLink);
        if(savedBuilding)wr32(top-40,savedBuilding);
    }
    c->r[5]=resume;
    return charge;
}
"""


SHORT_HANDLERS = (
    (0x3115310,0x3115320,0x3115332),
    (0x31152d0,0x31152e1,0x31152f3,0x31152fc,0x31152fd,0x3115307),
    (0x315ce70,),
    (0x315d300,0x315d312,0x315d31c),
    (0x314a910,0x314a921,0x314a92a,0x314a932,0x314a93b),
)


def short_handlers(src, parts, targets):
    bridge = (src/'extension.cpp').read_text()
    if sha256(bridge.encode()).hexdigest()!=OMEGA_BRIDGE_DIGEST:
        return {}
    paths, bodies = path_bodies(src,parts,targets,SHORT_HANDLERS)
    # Only acyclic guest handlers with direct internal jumps and returns.
    # Use their actual translated instructions, including register edits
    # through the snapshot pointer. No assumptions about the returned PC.
    result = {}
    for entry,path in paths.items():
        lines = ['unsigned used=0;']
        for i,pc in enumerate(path):
            body = bodies[pc]
            exits = chained_targets(body,pc,False)
            if not exits.issubset(path[i+1:]) or any(t in body for t in ('recomp_call(', 'recomp_shim_call(', 'setjmp')):
                break
            lines.append(f'handler_{pc:x}: [&]() {body}(); ++used;')
            for dest in sorted(exits):
                lines.append(f'if(c->eip=={dest}u)goto handler_{dest:x};')
            lines.append(f'moBudget-=used; moLast={pc}u; goto restore;')
        else:
            result[entry] = (len(path),'\n'.join(lines))
    return result


def inline_handlers(text, bridge, handlers):
    """Insert after chain_transfers so handler jumps stay local."""
    if not handlers or 'omegaEnter(c,' not in text:
        return text
    bindings = re.findall(r'^\{(\d+),(\d+)\},',bridge,re.M)
    start = bridge.index('struct OmegaBinding')
    stop = bridge.index('const OmegaBinding omegaBindings[]={')
    helpers = bridge[start:stop].replace('void omegaEnter(X86 *c, unsigned index)',
        'static inline __attribute__((always_inline)) void local_enter(X86 *c, unsigned index, unsigned site, unsigned entry)')
    helpers = helpers.replace('omegaBindings[index].site','site').replace('omegaBindings[index].entry','entry')
    helpers = helpers.replace('void fn_00020520(', 'static inline __attribute__((always_inline)) void local_restore(')
    def fold(m):
        site,index = int(m['site'],16),int(m['index'])
        bound,entry = map(int,bindings[index])
        if site!=bound or entry not in handlers:
            return m[0]
        length,body = handlers[entry]
        return m['signature']+f"""
    if(moDepth<12 && moBudget>={length+1}u){{
        local_enter(c,{index},{site}u,{entry}u);
        {body}
        restore:
        if(c->eip!=0x20520)return;
        --moBudget; moLast=0x20520; local_restore(c);
    }}else{{{m['fallback']}
    }}"""
    pattern = (r'(?P<signature>void fn_(?P<site>[0-9a-f]{8})\(X86 \*c\) \{)'
               r'(?P<fallback>\n    omegaEnter\(c,(?P<index>\d+)\);[^}]*?fn_00020520\(c\);)')
    updated = re.sub(pattern,fold,text)
    if updated==text:
        return text
    return replace_once(updated,'void omegaEnter(X86*,unsigned);','void omegaEnter(X86*,unsigned);\n'+helpers)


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


# Entries selected from SOV01T redraws and WITHERSHINS object updates.
RA2_BRANCHES = {
    0x4070f0,0x40aad2,0x411250,0x41b390,0x41e3e0,0x41e510,0x41fdf0,0x41fe42,0x41feb6,
    0x429e76,0x429eaa,0x429eda,0x429f79,0x434fb4,0x435166,0x4351cf,0x435219,0x4353c0,
    0x4353f9,0x4382c0,0x438410,0x449e82,0x449f02,0x449f7e,0x454360,0x458940,0x4706e8,
    0x4742ff,0x4744f2,0x474eb0,0x475022,0x4750a3,0x475100,0x475131,0x4751f3,0x475259,
    0x475452,0x4755d0,0x475614,0x485d60,0x485dcf,0x485e4d,0x4864f0,0x486539,0x4888a2,
    0x489d90,0x489e42,0x48a6c0,0x48a755,0x48a77b,0x48a783,0x48bec5,0x49eea0,0x49ef39,
    0x49f0d9,0x49f229,0x49f26b,0x49f2e6,0x49fc70,0x4aac80,0x4aacac,0x4aad49,0x4aae40,
    0x4aae63,0x4b8c90,0x4d5b53,0x4d5b57,0x4d6d73,0x4e5540,0x4f52b0,0x5293d0,0x52b698,
    0x52b738,0x52c230,0x52c2da,0x52c491,0x52c4fa,0x52c620,0x52c69c,0x52c701,0x52c746,
    0x52ce33,0x52cf48,0x52d667,0x534966,0x5349d4,0x548036,0x54aab0,0x559daa,0x55a660,
    0x568238,0x56825a,0x568377,0x59479c,0x594c50,0x5d4843,0x5dc050,0x5dd150,0x630ff9,
    0x632000,0x632028,0x6320e8,0x632104,0x6323ec,0x63241d,0x633818,0x63cc80,0x63ccfb,
    0x63cd63,0x6a2970,0x6a2ac4,0x6a7518,0x6a7567,0x6a7646,0x6a76fa,0x6a7749,0x6a77e4,
    0x6a8486,0x6a8522,0x6a865f,0x6a8680,0x6a870d,0x6a8761,0x6a885b,0x6a8f3e,0x6a9579,
    0x6a97be,0x6a9a4c,0x6a9c0d,0x6a9e6a,0x6a9e82,0x6a9ebf,0x6a9f2f,0x6a9f33,0x6a9fbc,
    0x6aa1d2,0x6b4040,0x6c7735,0x6c7abc,0x6c7be9,0x6c7e51,0x6d81ea,0x6d8bc0,0x6d8ce0,
    0x6d8d25,0x6d8d7c,0x6e39ca,0x6e3a36,0x6e3ae8,0x6e4430,0x6e44c3,0x6e4519,0x6e4942,
    0x6e4a38,0x6ecd76,0x6ecdbe,0x6ed900,0x707a40,0x707ea3,0x7133a0,0x719eb8,0x774236,
    0x775190,0x775293,0x776360,0x785d20,0x787e98,
}
OMEGA_BRANCHES = {
    0x40362e,0x406060,0x4060f0,0x406130,0x406170,0x4071c0,0x4073e0,0x4114d0,0x41b673,
    0x41bf40,0x41c610,0x421b60,0x421bc6,0x421c3e,0x422c70,0x423ac0,0x423b23,0x4242b0,
    0x424322,0x4243ae,0x42449b,0x4244c4,0x42465d,0x4246e4,0x425164,0x426630,0x42f946,
    0x42f955,0x433d46,0x433e3f,0x433f9b,0x434426,0x434472,0x434475,0x434482,0x4344c1,
    0x434840,0x437ab6,0x437b26,0x437b70,0x437cd4,0x437d36,0x437d72,0x437e23,0x43ad00,
    0x43ae50,0x43b178,0x43cea0,0x43cf3c,0x43fb31,0x43fb4e,0x43fc39,0x43fc6b,0x43fce2,
    0x43fd12,0x43fdd6,0x43fe31,0x43fe49,0x43fec8,0x43ffb4,0x4400f9,0x4401bb,0x447f10,
    0x447f4c,0x447f79,0x447f8c,0x447f9f,0x44ea52,0x44ea60,0x44ea6b,0x44ea71,0x44eab8,
    0x450630,0x450663,0x450676,0x4509eb,0x450a86,0x450d96,0x45114f,0x45115d,0x45116c,
    0x451250,0x451296,0x451b40,0x451b62,0x451f60,0x451fe2,0x452170,0x4521a9,0x452630,
    0x45265c,0x4526f0,0x4527d0,0x454db0,0x454dd9,0x454ea9,0x455012,0x455049,0x4555e4,
    0x4555f0,0x45562e,0x4556a4,0x4556b3,0x455c38,0x456f80,0x456fd3,0x457020,0x457054,
    0x45777e,0x4579c9,0x45824e,0x458dbb,0x458dd0,0x45a610,0x465d40,0x471a50,0x471f90,
    0x472640,0x4734b0,0x47b3a0,0x47bb32,0x47c40f,0x47c520,0x47c53b,0x4802a0,0x481810,
    0x484ab0,0x487e00,0x487e1e,0x490e50,0x490ebf,0x490f3d,0x4914c0,0x4914f1,0x491820,
    0x496820,0x4968d2,0x49801a,0x4a5150,0x4a51d0,0x4a5360,0x4a9cae,0x4a9d0e,0x4a9d46,
    0x4aed70,0x4aee1f,0x4aeefb,0x4af064,0x4af101,0x4af12b,0x4af1c4,0x4af737,0x4af97f,
    0x4afb80,0x4afc33,0x4afc43,0x4afcc0,0x4b0516,0x4b066c,0x4b0795,0x4b0828,0x4b0896,
    0x4bad80,0x4badac,0x4baf40,0x4baf63,0x4be5e1,0x4be692,0x4be6d9,0x4be7e9,0x4be89a,
    0x4be930,0x4be93a,0x4be9fc,0x4bea07,0x4bea51,0x4bea53,0x4bf382,0x4c9220,0x4c93d0,
    0x4c9480,0x4cac40,0x4cacbf,0x4cad0f,0x4cc770,0x4da4e0,0x4da54e,0x4da63b,0x4da64d,
    0x4da7b0,0x4da806,0x4da87a,0x4da895,0x4da8d3,0x4da94a,0x4da9c1,0x4daa2a,0x4daafa,
    0x4dacdd,0x4dadf5,0x4dae80,0x4daed6,0x4dafc0,0x4db072,0x4db0a0,0x4db7e0,0x4dbda8,
    0x4dbdf0,0x4dbe6b,0x4de770,0x4f42f0,0x4f9a50,0x4f9a90,0x4f9aa0,0x4fce30,0x502d30,
    0x50b6f0,0x50b730,0x51aa23,0x51bab0,0x51baf2,0x51bb95,0x51bbdb,0x51bc57,0x51bde7,
    0x51bec5,0x51bf10,0x51bf5e,0x51bf6f,0x5201dc,0x520ae0,0x520e52,0x520f50,0x521144,
    0x5212af,0x521b60,0x521bb6,0x544cb0,0x54715e,0x5471fe,0x551ae0,0x551ae4,0x55a98d,
    0x55a9b0,0x55a9f0,0x55afe6,0x55b0fa,0x55b114,0x55b118,0x55b613,0x565730,0x568388,
    0x56c61f,0x56ce4b,0x56cf89,0x56d230,0x56d33f,0x5780bb,0x578237,0x578290,0x578460,
    0x5863d3,0x586458,0x58647a,0x5b3040,0x5b306c,0x5b3570,0x5f3e8e,0x5f3e9c,0x5f4b10,
    0x5f4b7a,0x5f4bf1,0x5f4c9b,0x5f4d10,0x5f5850,0x5f5f73,0x5f6b90,0x5f6b9f,0x5fdd2e,
    0x5ffd33,0x6372ae,0x6373de,0x65584d,0x65aad4,0x65aae0,0x65aafa,0x65c7e0,0x661530,
    0x661551,0x661590,0x689a00,0x69e740,0x69e7a5,0x69e905,0x6b7c60,0x6c8a8f,0x6d20e0,
    0x6d2234,0x6d4725,0x6d4793,0x6d48fa,0x6d6550,0x6d6751,0x6d69c4,0x6d6ed8,0x6d7006,
    0x6d70ba,0x6d71a4,0x6d7a6c,0x6d7ee2,0x6d8718,0x6d88fe,0x6d8903,0x6d8ab9,0x6d8abf,
    0x6d8f39,0x6d8fc3,0x6d900c,0x6d90b5,0x6d917e,0x6d9196,0x6d9408,0x6d940c,0x6d9444,
    0x6d94f1,0x6d9587,0x6d95cd,0x6d9726,0x6d9a7f,0x6d9aa5,0x6d9ba2,0x6d9c8c,0x6d9caa,
    0x6d9d38,0x6d9e1a,0x6e53a0,0x6e5419,0x6e54e1,0x6f3383,0x6f3397,0x6f3970,0x6f39be,
    0x6f3a65,0x6f3a70,0x6f7cd5,0x6f7cee,0x6f8989,0x6f89b2,0x6f89bf,0x6f8a9c,0x6f8ad7,
    0x6f8b6a,0x6f8b77,0x6f8b86,0x6f8b95,0x6f8ba1,0x6f8bc6,0x6f8c23,0x6f93c1,0x6f9413,
    0x6f9445,0x6f9563,0x6f9577,0x6f95c4,0x6f95f2,0x6f9710,0x6f9724,0x6f973c,0x6f979e,
    0x6f97d3,0x6f98f5,0x6f9909,0x6f9987,0x6f9aa9,0x6f9abd,0x6f9ad5,0x6f9e1b,0x6f9ebb,
    0x6f9fb7,0x6fa14b,0x6fa23c,0x6fa2a2,0x6fa2b3,0x6fa2da,0x6fa472,0x6fa5cb,0x6fa65a,
    0x6fa687,0x6fa7a2,0x6fa7b9,0x6fa7cc,0x6fa8a9,0x6fa8b5,0x6fa8c8,0x6fa94c,0x6fa9ef,
    0x6faa6f,0x6faaf6,0x6fabbf,0x6fac62,0x6fb01c,0x6fb75f,0x6fb76d,0x6fb77b,0x6fb789,
    0x6fb797,0x6fb83a,0x6fb883,0x70112c,0x701148,0x70115b,0x70116f,0x703891,0x703b3d,
    0x703c3c,0x703ced,0x703dec,0x703ead,0x703eb8,0x704020,0x7040be,0x704102,0x70426e,
    0x7042c3,0x70431c,0x7043a1,0x7047b0,0x70483e,0x70486b,0x704884,0x704925,0x70497c,
    0x705d7c,0x705db1,0x707550,0x7077d8,0x7077ee,0x707ac2,0x707acd,0x7091dc,0x7091fc,
    0x70920d,0x709253,0x709274,0x709290,0x7092af,0x7092f9,0x70b570,0x70b700,0x70b921,
    0x70b9af,0x70bbe1,0x70c5d0,0x70d190,0x70d1e1,0x70d28b,0x70d4cc,0x70d7e0,0x70d990,
    0x70d9d3,0x70da5a,0x70db66,0x70dba4,0x70e140,0x70e179,0x70e240,0x70e5af,0x70e920,
    0x70e934,0x70ee30,0x70eecc,0x710860,0x71cfe3,0x71ec33,0x725a3d,0x725ad3,0x7264c0,
    0x726545,0x7360ce,0x7361e9,0x7362bf,0x73631d,0x73646b,0x736480,0x7365bb,0x7365f7,
    0x736703,0x73681d,0x736990,0x736ad5,0x736af7,0x736b92,0x736be2,0x736ca0,0x737108,
    0x737125,0x744270,0x7442e5,0x744334,0x7443bd,0x7446f3,0x746c90,0x746c9e,0x74ff90,
    0x750010,0x750d40,0x750d65,0x7569f6,0x75868d,0x7586c4,0x758806,0x75880e,0x75884a,
    0x75ab4b,0x75ac00,0x75aec0,0x75bce3,0x75c807,0x75c8ef,0x7bae79,0x7bae86,0x7bbe20,
    0x7bbf23,0x7bd150,0x7c5f00,0x7c8bde,0x7c8cba,0x7c8cea,0x7cace0,0x7cacf8,0x7cad91,
    0x7cda90,0x3105386,0x3109f55,0x310d610,0x310d671,0x310d675,0x31140b0,0x3114690,0x311479a,
    0x3114b40,0x3114c12,0x31152d0,0x3115310,0x31169a0,0x3116e30,0x312172e,0x3134b12,0x3138e42,
    0x31424e0,0x314399a,0x3143a51,0x3143b04,0x3143b34,0x3143b46,0x3144e95,0x3144ec2,0x3144f34,
    0x31453b0,0x3146af0,0x3147694,0x31476c0,0x31478e0,0x3147980,0x31493f5,0x3149405,0x3149970,
    0x314a910,0x314b338,0x314b439,0x314b457,0x314b47a,0x314b52b,0x314b64b,0x314b760,0x314b820,
    0x314b846,0x314cc80,0x314f7a0,0x314fd30,0x3150406,0x3153df0,0x3157490,0x3157cd7,0x3158e00,
    0x3158e44,0x3158f82,0x315d300,0x315da98,0x315db19,0x3168db8,0x3168e92,0x3168f1b,0x3169049,
    0x3169480,0x3169680,0x31696e9,0x3169830,0x316bb70,0x317677b,0x31772b0,0x3183b1f,0x3187fbb,
}


# Only plain, forward, direct jumps can form the interior of a region.
# Calls and indirect exits run exactly as before at its boundary.
_LINEAR_JUMP = re.compile(r'c->eip = 0x[0-9a-f]+u; recomp_jump\(c, 0x([0-9a-f]+)u\); return;')


def branch_regions(text, pcs, targets, hints):
    """Grow a forward-only subgraph from each frequently taken entry."""
    heads = hints.intersection(pcs,targets)
    if not heads:
        return {}
    blocks = {}
    for m in re.finditer(r'void fn_([0-9a-f]{8})\(X86 \*RECOMP_CTX c\) (\{.*?\n\})',text,re.S):
        pc, body = int(m[1],16),m[2]
        if pc not in targets or pc+0x5000000 in targets or len(body)>3200:
            continue
        if any(t in body for t in ('moBudget','moLast','setjmp','omegaEnter','goto ')):
            continue
        # A non-jump block can only be the final block. At a call we have
        # to commit the current PC before following the ordinary call chain.
        # Discard the incoming EIP only if there is no read before the
        # first transfer. An exit with its own call must set EIP first.
        first = re.search(r'c->eip|recomp_(?:jump|call|shim_call)\(', body)
        if not first or (first[0]=='c->eip' and not body.startswith('c->eip = ',first.start())):
            continue
        residue = _LINEAR_JUMP.sub('',body)
        plain = (_LINEAR_JUMP.match(body.splitlines()[-2].strip()) and
                 not any(t in residue for t in ('return;', 'c->eip', 'recomp_jump(',
                                                 'recomp_call(', 'recomp_shim_call(')))
        exits = set()
        if plain:
            for jump in _LINEAR_JUMP.finditer(body):
                # Replacing a jump with several statements needs a full
                # statement block, including for a conditional side exit.
                prefix = body[body.rfind('\n',0,jump.start())+1:jump.start()].strip()
                if prefix and not prefix.endswith('{'):
                    exits.clear()
                    break
                exits.add(int(jump[1],16))
        blocks[pc] = body, exits
    groups = {}
    for head in sorted(heads):
        pending = [head]
        group = {}
        while pending and len(group)<12:
            pc = min(pending)
            pending.remove(pc)
            if pc in group or pc not in blocks:
                continue
            body, exits = blocks[pc]
            group[pc] = body, exits
            pending.extend(k for k in exits if pc<k<=head+256)
        if len(group)>1:
            groups[head] = group
    return groups


def widen_branches(text, groups):
    for head,group in groups.items():
        # All paths are strictly increasing. With enough budget, even
        # visiting every node cannot cross the scheduler's next boundary.
        lines = [f'if(moBudget>={len(group)-1}u) {{', 'unsigned extra=0;']
        for pc,(body,exits) in group.items():
            commit = f'moBudget-=extra; moLast={pc}u; '
            if pc!=head:
                lines.append(f'edge_{pc:x}:')
            if exits:
                def follow(m):
                    dest = int(m[1],16)
                    if pc < dest and dest in group:
                        return f'++extra; goto edge_{dest:x};'
                    return commit+m[0]
                lines.append(_LINEAR_JUMP.sub(follow,body))
            else:
                lines.append(commit+body)
            lines.append('return;')
        lines.append('}')
        marker=f'void fn_{head:08x}(X86 *RECOMP_CTX c) {{'
        text=replace_once(text,marker,marker+'\n    '+'\n    '.join(lines))
    return text


def deferred_flags(text):
    """Keep sign in bit 31 and parity in the low byte of one result.

    Sign extension preserves all eight parity bits. A raw 1 represents
    cleared SF and PF. For instructions restoring explicit flags, synthesize
    an equivalent result. ZF stays independent (e.g. BSF and SAHF).
    """
    # Keep AF in bit 4 of the unmasked carry vector until PUSHFD/LAHF.
    text = text.replace('c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;',
                        'c->eflags_af = a_ ^ b_ ^ r_;')
    # A plain 32-bit subtraction borrows iff a < b. Signed less-than
    # equals SF xor OF, allowing JL/JGE to reuse the comparison directly.
    text = text.replace('''uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;''',
                        '''uint32_t r_ = a_ - b_;
        c->eflags_cf = a_ < b_;
        c->eflags_of = (int32_t(a_) < int32_t(b_)) ^ (r_ >> 31);''')
    if 'eflags_sf' not in text and 'eflags_pf' not in text:
        return text
    for bit, cast in ((31,''),(15,'(int16_t)'),(7,'(int8_t)')):
        for r in ('r_', 'r'):
            text = text.replace(
                f'c->eflags_sf = ({r} >> {bit}) & 1u;\n        c->eflags_pf = parity8({r});',
                f'c->eflags_sp = {cast}{r};')
            text = text.replace(
                f'c->eflags_sf = ({r} >> {bit}) & 1u;\n    c->eflags_pf = parity8({r});',
                f'c->eflags_sp = {cast}{r};')
    # Pair explicit writes, so a future instruction changing just SF or
    # PF cannot accidentally clobber the other. Reject unrecognized writes.
    text = text.replace(
        'c->eflags_sf=n<16;\n        c->eflags_zf=m<16; c->eflags_af=c->eflags_pf=0;',
        'c->eflags_sp=(uint32_t(n<16)<<31)|1u;\n        c->eflags_zf=m<16; c->eflags_af=0;')
    text = text.replace(
        'c->eflags_sf=c->eflags_af=0;\n    c->eflags_zf=c->eflags_pf=1;',
        'c->eflags_sp=c->eflags_af=0;\n    c->eflags_zf=1;')
    if re.search(r'eflags_[sp]f\s*=(?!=)',text):
        raise ValueError('unrecognized sign or parity assignment')
    return text.replace('c->eflags_sf','(c->eflags_sp >> 31)').replace('c->eflags_pf','parity8(c->eflags_sp)')


def deferred_header(header):
    header = replace_once(header,'(c->eflags_af << 4)', '(c->eflags_af & 16u)')
    header = header.replace('c->eflags_af = ((a ^ b ^ r) >> 4) & 1u;', 'c->eflags_af = a ^ b ^ r;')
    header = replace_once(header,'eflags_sf, eflags_of, eflags_pf,','eflags_sp, eflags_of,')
    header = header.replace('c->eflags_sf = (uint32_t)(r >> (BITS - 1)) & 1u;', 'c->eflags_sp = (int##BITS##_t)r;')
    header = header.replace('c->eflags_pf = parity8((uint32_t)r);','')
    for reg in ('v','ah'):
        header = replace_once(header, f'c->eflags_af = ({reg} >> 4) & 1u;', f'c->eflags_af = {reg};')
        header = replace_once(header, f'c->eflags_pf = ({reg} >> 2) & 1u;',
                              f'c->eflags_sp = (uint32_t({reg} & 128u)<<24) | ((~{reg} >> 2) & 1u);')
        header = replace_once(header, f'c->eflags_sf = ({reg} >> 7) & 1u;', '')
    # COMIS and FCOMI clear SF and set PF only for unordered comparisons.
    header = replace_once(header,'c->eflags_sf = 0;', 'c->eflags_sp = 0;')
    header = replace_once(header,'c->eflags_sf = c->eflags_af = 0;', 'c->eflags_sp = c->eflags_af = 0;')
    header = header.replace('c->eflags_zf = c->eflags_pf = c->eflags_cf = 1;', 'c->eflags_zf = c->eflags_cf = 1;')
    header = header.replace('c->eflags_pf = 0;', 'c->eflags_sp = 1;')
    return deferred_flags(header)


def specialize(src, parts, main, kit, work, hot=HOT, path_queries=False, scans=False, audio=False, pixels=False, lookahead=False, chains=None, yuri=False):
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
    if chains is not None:
        header = deferred_header(header)
        main = replace_once(main,'    *active = {};','    *active = {};\n    cpu.eflags_sp = 1;')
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
    # MO and Yuri share a block layout. RA2 only shares the chaining
    # implementation, never their address-based specializations.
    omega_audio = yuri and hot.issuperset(OMEGA_AUDIO_PCS)
    audio_pcs = OMEGA_AUDIO_PCS if omega_audio else AUDIO_PCS
    calls = tuple(t for t in OMEGA_CALLS if yuri and hot.issuperset(t))
    pixel_loops = PIXEL_LOOPS
    if yuri and hot.issuperset(OMEGA_PIXEL_PCS):
        pixel_loops += OMEGA_PIXEL_LOOPS
    loops = pixel_loops
    if yuri:
        loops += ((0x47f226,0x47f233,0x47f236), (0x4e0563,0x4e0567))
    if hot.issuperset(HOT | ARMY_HOT):
        available = set().union(*parts.values())
        rows = tuple(loop for loop in RA2_PIXEL_LOOPS if available.issuperset(loop))
        loops += rows
        hot = hot.union(*rows)
    cost = cost_blocks(parts) if path_queries and hot.issuperset(HOT | ARMY_HOT) else set()
    hot = hot | cost
    if chains is not None:
        # Inline cases and hooks have no ordinary function-table entry.
        # A direct call must return to run() to enter these cases too.
        chains = chains - hot
    use_region = path_queries and hot.issuperset(NEIGHBOR)
    traces = ARMY_TRACES
    if path_queries:
        # A partial translation can still use the shorter linear trace.
        traces = ARMY_TRACES[1:] + (PATH_TRACES[:1] if use_region else PATH_TRACES)
    guarded = {}
    paths, bodies = {}, {}
    if yuri:
        paths, bodies = path_bodies(src, parts, chains)
        if 'extension.cpp' in parts:
            _, byte_steps = path_bodies(src, parts, chains, (BYTE_TAIL,))
            bodies.update(byte_steps)
        search, cells = path_bodies(src, parts, chains | (hot & YURI_HOT), SEARCH_PAIRS)
        if sha256(''.join(cells[pc] for pc in sorted(cells)).encode()).hexdigest()!=SEARCH_DIGEST:
            search = {}
        if 'extension.cpp' not in parts:
            # The cell lookup is already in the hot dispatcher. Its original
            # blocks are safe to inline here, but never replace their entries.
            movement, steps = path_bodies(src, parts, chains | (hot & YURI_HOT), YURI_MOVEMENT)
            source = ''.join(steps[pc] for pc in sorted(steps))
            if sha256(source.encode()).hexdigest() == YURI_MOVEMENT_DIGEST:
                paths.update(movement)
                bodies.update(steps)
    bindings = []
    handlers = {}
    miss = ''
    if yuri and 'extension.cpp' in parts:
        miss = building_miss(src, parts, chains)
        bridge = (src/'extension.cpp').read_text()
        bindings = [int(n) for n in re.findall(r'^\{\d+,(\d+)\},', bridge, re.M)]
        handlers = short_handlers(src,parts,chains)
    regions = {}
    digests = RA2_DRAW_DIGESTS
    if yuri and chains is not None:
        score = weapon_score(score_blocks(src,parts,chains))
        regions, region_steps = extension_loops(src, parts, chains | (hot & set(OMEGA_TIMERS)))
        digests = LOOP_DIGESTS
    elif chains is not None and not yuri:
        regions, region_steps = path_bodies(src, parts, chains | (hot & set((*OBJECT_TYPES,*MAP_CELL,*MAP_BOUNDS,0x77f110,0x77f12b))),
                                       (TERRAIN_SCAN, BUILDING_SCAN, *RA2_DRAW_ROWS))
    # Both redraw passes ask each object for its virtual type. Inline
    # copies of the four common leaf methods only at these call sites.
    # Other callers retain their original direct table entries.
    draws = {0x6d9816:0x6d982a,0x6d981a:0x6d982a,0x6d9968:0x6d997c,0x6d996c:0x6d997c}
    kinds = {}
    if bindings:
        _, kinds = path_bodies(src,parts,chains,((0x459ec0,0x426580,0x746e20,0x523340),))
    for name, pcs in parts.items():
        text = (src/name).read_text()
        # The Ares callback bridge has no translated blocks or jump macros.
        if name == 'extension.cpp':
            (work/name).write_text(text)
            continue
        unit = replace_once(text,'#include <setjmp.h>', '\n'.join(helpers))
        if yuri:
            unit = fuse_regions(unit, pcs, chains)
            if bindings:
                unit = chain_hooks(unit, chains, bindings)
        if chains is not None:
            if not yuri or bindings:
                seeds = OMEGA_BRANCHES if bindings else RA2_BRANCHES
                groups = branch_regions(unit, pcs, chains, seeds)
                unit = widen_branches(unit, groups)
            unit = chain_transfers(unit, chains, calls)
            if handlers:
                unit = inline_handlers(unit,bridge,handlers)
            if paths:
                unit = add_paths(unit, pcs, paths, bodies)
            if yuri and search:
                unit = search_loops(unit, pcs, search, cells)
            for head in sorted(regions.keys() & set(pcs)):
                unit = forward_region(unit, regions[head], region_steps, digests[head])
            discovered = local_loops(text, pcs, chains, YURI_LOOPS if yuri else RA2_LOOPS)
            for loop in discovered.values():
                unit = forward_region(unit, tuple(loop), loop)
            if yuri and score and 0x6f3970 in pcs:
                # The longest eligible path is a building with two weapons.
                limit = 17+6*(23 if bindings else 19)-1
                marker = 'void fn_006f3970(X86 *RECOMP_CTX c) {'
                unit = replace_once(unit, marker, score + marker +
                    f'\n    if(moBudget>={limit}) if(auto n=weapon_score(c)) {{'
                    ' moBudget-=n-1; moLast=0x6f3a78; return; }')
            if bindings and miss and (MIXED_LOOP[0] in pcs or DETACH_LOOP[0] in pcs):
                header = miss
                for head, prefix, helper in (
                    (MIXED_LOOP[0],mixed_detach(src,parts,chains),'mixed_prefix'),
                    (DETACH_LOOP[0],detach_loop(text,chains),'detach_prefix'),
                ):
                    if prefix and head in pcs:
                        marker = f'void fn_{head:08x}(X86 *RECOMP_CTX c) {{'
                        unit = replace_once(unit, marker, header + prefix + marker +
                            f'\n    moBudget-={helper}(c,moBudget+1);')
                        header = ''
            if bindings and miss and BASE_MISS[0] in pcs:
                marker = 'void fn_007077c0(X86 *RECOMP_CTX c) {'
                charge = len(BASE_MISS)-1
                unit = replace_once(unit, marker, miss + marker +
                    f'\n    if(moBudget>={charge}) if(auto n=base_miss(c,moBudget+1)) {{'
                    ' moBudget-=n-1; moLast=0x707ca4; return; }')
            if bindings and miss and BUILDING_MISS[0] in pcs:
                marker = 'void fn_0044e8f0(X86 *RECOMP_CTX c) {'
                charge = len(BUILDING_MISS)-1
                unit = replace_once(unit, marker, miss + marker +
                    f'\n    if(moBudget>={charge}) if(auto n=building_miss(c,moBudget+1)) {{'
                    ' moBudget-=n-1; moLast=0x44eb02; return; }')
        (work/name).write_text(deferred_flags(unit) if chains is not None else unit)
        for pc in sorted(hot.intersection(pcs)):
            signature = f'void fn_{pc:08x}('
            start = text.index(signature)
            body = text[start:text.index('\n}',start)+2]
            if pc in ROW_PCS or (chains is not None and pc in OMEGA_FIND) or (pixels and (pc in PIXEL_PCS or pc in OMEGA_PIXEL_PCS)) or pc in audio_pcs or pc in INFANTRY_PCS or pc in DETACH_MISS or pc in ARMY_TRACES[0] or pc == 0x59477b or pc in SCAN_BLOCKS or pc in cost:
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
            if bindings and pc in draws and draws[pc] in hot and kinds:
                dest=draws[pc]
                cases.append('if(i<8191){switch(cpu.eip){')
                for method in sorted(kinds):
                    cases.append(f'case {method}: ++i; kind_{method:x}(&cpu); previous={method}; break;')
                cases.append(f'}} if(i<8191 && cpu.eip=={dest}){{++i; goto L{dest};}} }}')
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
    for pc,body in kinds.items():
        functions.append(f'static inline __attribute__((always_inline)) void kind_{pc:x}(X86 *c) {body}')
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
        (work/'main.cpp').write_text(deferred_flags(main) if chains is not None else main)
        return
    for index, loop in enumerate(cases):
        if not isinstance(loop, tuple):
            continue
        # SOV04DMD did not sustain an improvement with the row shortcuts.
        # Keep the retail Yuri pixel dispatcher and share weapon scoring.
        use_prefix = chains is not None and (not yuri or (pixels and (bindings or loop in LIT_ROWS)))
        prefix = pixel_prefix(loop,guarded) if use_prefix else ''
        if prefix or (pixels and loop in pixel_loops):
            function, cases[index] = pixel_function(loop, outgoing, prefix)
            functions.append(function)
        else:
            cases[index] = '\n'.join(pixel_cases(loop, outgoing))
    if yuri:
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
    if scans or (chains is not None and not yuri):
        for pc, prefix in reference_scans(guarded).items():
            if not scans and pc!=0x4ce273:
                continue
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
    if yuri and hot.issuperset(OMEGA_DIAGONAL):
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
        main = '#ifdef __wasm_simd128__\n#include <wasm_simd128.h>\n#endif\n' + main
        main = replace_once(main, 'unsigned moBudget,moLast;',
                            'unsigned __attribute__((address_space(1))) moBudget,moLast,moDepth;')
        main = replace_once(main, 'static Entry direct[0x400000];', 'auto &direct=omegaIndex;')
        main = replace_once(main, '#define cpu ', 'void (*omegaIndex[0x400000])(X86*);\n#define cpu ')
        if bindings:
            main = replace_once(main, """            direct[offset](&cpu);
            FINISH_BLOCK();""", """            auto next=direct[offset];
            for (;;) {
                next(&cpu);
                const auto target=cpu.eip-0x400000u;
                if (!moBudget || target>=0x400000u || !(next=direct[target])) break;
                --moBudget;
                moLast=cpu.eip;
            }
            FINISH_BLOCK();""")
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
    (work/'main.cpp').write_text(deferred_flags(main) if chains is not None else main)
