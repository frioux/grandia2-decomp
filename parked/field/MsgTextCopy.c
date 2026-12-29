/* PARKED at score 75 (same length): the registers of out and boxed are swapped, as are a few temporaries. */
#include "common.h"
#include "field_msg.h"
#include "slots.h"

u8 *EvtScnrFind(u16 id);
u8 *MsgSkipLeadOps(u8 *script);

s32 MsgTextCopy(u16 id, char *out, s32 boxed)
{
  s32 count = 0;
  s32 length;
  u8 *message;
  u8 *script;
  u8 *start;
  u8 code;
  message = EvtScnrFind(id);
  start = (u8 *) (-1);
  if (message != start)
  {
    gMsgWindow.flags &= ~0x0008;
    script = MsgSkipLeadOps(message);
    if ((*script) < 3)
    {
      out[0] = 0;
      return 0;
    }
    start = script;
 do { length = 0; while (1) { code = *script; do { } while (0); length++; if (code >= 0x20) { count++; } script++; if (code == 0x17) { if (boxed == 0) { if ((*(script++)) == 0) { break; } } else { if ((*script) == 0) { break; } if ((*script) == 0x80) { script += 2; } else { script++; } } } } } while (0);
    if (count > 0)
    {
      {
        s32 n = length - 1;
        if (boxed == (length * 0))
        {
          n = length - 2;
        }
        (*((void *(**)(void *, void *, s32)) memcpySlot))(out, start + 4, n - 1);
        out[n - 1] = 0;
      }
    }
    else
    {
      out[0] = 0;
    }
  }
  else
  {
    out[0] = 0;
  }
  return count;
}
