// bin: pc
// va: 0x00495C80
// what: Console get function for the 2-byte resource-id type: turns the id at the pointer given into its text.
// how: written from the game's own disassembly
// tool: claude-opus-5-5

extern "C" const char* __cdecl sub_0047E7A0(unsigned short id);
const char* __cdecl TypeResourceId_getData(void* dptr, void* tbl, int flag)
{
    unsigned short id = *(unsigned short*)dptr;
    return sub_0047E7A0(id);
}
