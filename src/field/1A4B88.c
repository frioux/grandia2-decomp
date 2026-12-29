#include "common.h"
#include "field_member.h"

extern void *gMenuTextTexList;

void TextDrawSjisProportional(u8 *text, void **texList, s32 line, s32 flags);

void MenuDrawMemberName(s32 member, s32 line) {
    TextDrawSjisProportional(gMembers[member].name, &gMenuTextTexList, line, 0x100);
}
