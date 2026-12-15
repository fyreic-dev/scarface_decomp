// bin: pc
// va: 0x00630C00
// verify: --match '??1EffectCollectionTemplate@@'
// PARKED at 101/115 bytes (/G7; 19 of 33 instructions in place), research swarm study "destructors and constructors
// (T4)", 15 December 2026, re-checked for this archive the same day. EffectCollectionTemplate's destructor.
// Left: `this` and the container swapped: the game keeps `this` in ESI and the container in EDI, ours the other way
// round.
// Exact difference (jumps whose targets only shift left out):
//   +0x16 game: push esi; mov esi,ecx; mov [esp+4],esi; mov dword ptr [esi],0x7635fc; ...
//         ours: push edi; mov edi,ecx; mov [esp+4],edi; mov dword ptr [edi],0x7635fc; ...
//   +0x31 game: push edi
//         ours: push esi
//   +0x37 game: mov edi,eax; test edi,edi
//         ours: mov esi,eax; test esi,esi
//   (5 more place(s) like these)
// Tried, do not repeat: the container read through an if-init, an inline member, a static helper, a getter as member,
// early returns, `!= 0`: the container wins ESI in every spelling; permuter 150; autosteer.
// what: EffectCollectionTemplate's destructor: when the flag at +0x22 is set, asks the current effect container (0x0067BA30) to refresh (0x0067CF20) and drop its entry (0x0067BFD0 with 0), then runs Template's and ScriptObject's destructors.
// tool: Claude Opus 5.5

struct Class_0067CF20
{
    void sub_0067CF20();
    void sub_0067BFD0(int a1);
};

Class_0067CF20* __cdecl sub_0067BA30();

class ScriptObject
{
public:
    virtual ~ScriptObject();        // 0x00445550
};

class Template : public ::ScriptObject
{
public:
    virtual ~Template() {}          // expanded here: only its vtable (0x0073716C) is stored
};

class EffectCollectionTemplate : public ::Template
{
public:
    virtual ~EffectCollectionTemplate();
    char m_pad04[0x1E];
    bool m_Field22;                 // +0x22
};

EffectCollectionTemplate::~EffectCollectionTemplate()
{
    if (m_Field22) {
        Class_0067CF20* container = sub_0067BA30();
        if (container) {
            container->sub_0067CF20();
            container->sub_0067BFD0(0);
        }
    }
}
