/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* The kernel's system calls: the number goes in v1, negative for the form an
 * interrupt handler uses. */

void func_002A4640(void) {
    __asm__ volatile("addiu $3,$0,0x0\n\tsyscall");
}

void func_002A4650(void) {
    __asm__ volatile("addiu $3,$0,0x1\n\tsyscall");
}

void SetGsCrt(void) {
    __asm__ volatile("addiu $3,$0,0x2\n\tsyscall");
}

void func_002A4670(void) {
    __asm__ volatile("addiu $3,$0,0x3\n\tsyscall");
}

void Exit(void) {
    __asm__ volatile("addiu $3,$0,0x4\n\tsyscall");
}

void func_002A4690(void) {
    __asm__ volatile("addiu $3,$0,0x5\n\tsyscall");
}

void LoadExecPS2(void) {
    __asm__ volatile("addiu $3,$0,0x6\n\tsyscall");
}

void ExecPS2(void) {
    __asm__ volatile("addiu $3,$0,0x7\n\tsyscall");
}

void func_002A46C0(void) {
    __asm__ volatile("addiu $3,$0,0x8\n\tsyscall");
}

void func_002A46D0(void) {
    __asm__ volatile("addiu $3,$0,0x9\n\tsyscall");
}

void func_002A46E0(void) {
    __asm__ volatile("addiu $3,$0,0xA\n\tsyscall");
}

void func_002A46F0(void) {
    __asm__ volatile("addiu $3,$0,0xB\n\tsyscall");
}

void func_002A4700(void) {
    __asm__ volatile("addiu $3,$0,0xC\n\tsyscall");
}

void func_002A4710(void) {
    __asm__ volatile("addiu $3,$0,0xD\n\tsyscall");
}

void func_002A4720(void) {
    __asm__ volatile("addiu $3,$0,0xE\n\tsyscall");
}

void func_002A4730(void) {
    __asm__ volatile("addiu $3,$0,0xF\n\tsyscall");
}

void func_002A4740(void) {
    __asm__ volatile("addiu $3,$0,0x10\n\tsyscall");
}

void func_002A4750(void) {
    __asm__ volatile("addiu $3,$0,0x10\n\tsyscall");
}

void RemoveIntcHandler(void) {
    __asm__ volatile("addiu $3,$0,0x11\n\tsyscall");
}

void AddDmacHandler(void) {
    __asm__ volatile("addiu $3,$0,0x12\n\tsyscall");
}

void func_002A4780(void) {
    __asm__ volatile("addiu $3,$0,0x12\n\tsyscall");
}

void RemoveDmacHandler(void) {
    __asm__ volatile("addiu $3,$0,0x13\n\tsyscall");
}

void _EnableIntc(void) {
    __asm__ volatile("addiu $3,$0,0x14\n\tsyscall");
}

void _DisableIntc(void) {
    __asm__ volatile("addiu $3,$0,0x15\n\tsyscall");
}

void _EnableDmac(void) {
    __asm__ volatile("addiu $3,$0,0x16\n\tsyscall");
}

void _DisableDmac(void) {
    __asm__ volatile("addiu $3,$0,0x17\n\tsyscall");
}

void _SetAlarm(void) {
    __asm__ volatile("addiu $3,$0,0x18\n\tsyscall");
}

void _ReleaseAlarm(void) {
    __asm__ volatile("addiu $3,$0,0x19\n\tsyscall");
}

void _iEnableIntc(void) {
    __asm__ volatile("addiu $3,$0,-0x1A\n\tsyscall");
}

void _iDisableIntc(void) {
    __asm__ volatile("addiu $3,$0,-0x1B\n\tsyscall");
}

void _iEnableDmac(void) {
    __asm__ volatile("addiu $3,$0,-0x1C\n\tsyscall");
}

void _iDisableDmac(void) {
    __asm__ volatile("addiu $3,$0,-0x1D\n\tsyscall");
}

void _iSetAlarm(void) {
    __asm__ volatile("addiu $3,$0,-0x1E\n\tsyscall");
}

void _iReleaseAlarm(void) {
    __asm__ volatile("addiu $3,$0,-0x1F\n\tsyscall");
}

void CreateThread(void) {
    __asm__ volatile("addiu $3,$0,0x20\n\tsyscall");
}

void DeleteThread(void) {
    __asm__ volatile("addiu $3,$0,0x21\n\tsyscall");
}

void StartThread(void) {
    __asm__ volatile("addiu $3,$0,0x22\n\tsyscall");
}

void ExitThread(void) {
    __asm__ volatile("addiu $3,$0,0x23\n\tsyscall");
}

void ExitDeleteThread(void) {
    __asm__ volatile("addiu $3,$0,0x24\n\tsyscall");
}

void TerminateThread(void) {
    __asm__ volatile("addiu $3,$0,0x25\n\tsyscall");
}

void func_002A48C0(void) {
    __asm__ volatile("addiu $3,$0,-0x26\n\tsyscall");
}

void func_002A48D0(void) {
    __asm__ volatile("addiu $3,$0,0x27\n\tsyscall");
}

void func_002A48E0(void) {
    __asm__ volatile("addiu $3,$0,0x28\n\tsyscall");
}

void ChangeThreadPriority(void) {
    __asm__ volatile("addiu $3,$0,0x29\n\tsyscall");
}

void func_002A4900(void) {
    __asm__ volatile("addiu $3,$0,-0x2A\n\tsyscall");
}

void RotateThreadReadyQueue(void) {
    __asm__ volatile("addiu $3,$0,0x2B\n\tsyscall");
}

void func_002A4920(void) {
    __asm__ volatile("addiu $3,$0,-0x2C\n\tsyscall");
}

void ReleaseWaitThread(void) {
    __asm__ volatile("addiu $3,$0,0x2D\n\tsyscall");
}

void func_002A4940(void) {
    __asm__ volatile("addiu $3,$0,-0x2E\n\tsyscall");
}

void GetThreadId(void) {
    __asm__ volatile("addiu $3,$0,0x2F\n\tsyscall");
}

void ReferThreadStatus(void) {
    __asm__ volatile("addiu $3,$0,0x30\n\tsyscall");
}

void func_002A4970(void) {
    __asm__ volatile("addiu $3,$0,-0x31\n\tsyscall");
}

void SleepThread(void) {
    __asm__ volatile("addiu $3,$0,0x32\n\tsyscall");
}

void WakeupThread(void) {
    __asm__ volatile("addiu $3,$0,0x33\n\tsyscall");
}

void func_002A49A0(void) {
    __asm__ volatile("addiu $3,$0,-0x34\n\tsyscall");
}

void func_002A49B0(void) {
    __asm__ volatile("addiu $3,$0,0x35\n\tsyscall");
}

void func_002A49C0(void) {
    __asm__ volatile("addiu $3,$0,-0x36\n\tsyscall");
}

void SuspendThread(void) {
    __asm__ volatile("addiu $3,$0,0x37\n\tsyscall");
}

void func_002A49E0(void) {
    __asm__ volatile("addiu $3,$0,-0x38\n\tsyscall");
}

void ResumeThread(void) {
    __asm__ volatile("addiu $3,$0,0x39\n\tsyscall");
}

void func_002A4A00(void) {
    __asm__ volatile("addiu $3,$0,-0x3A\n\tsyscall");
}

void func_002A4A10(void) {
    __asm__ volatile("addiu $3,$0,0x3B\n\tsyscall");
}

void SetupThread(void) {
    __asm__ volatile("addiu $3,$0,0x3C\n\tsyscall");
}

void SetupHeap(void) {
    __asm__ volatile("addiu $3,$0,0x3D\n\tsyscall");
}

void EndOfHeap(void) {
    __asm__ volatile("addiu $3,$0,0x3E\n\tsyscall");
}

void func_002A4A50(void) {
    __asm__ volatile("addiu $3,$0,0x3F\n\tsyscall");
}

void CreateSema(void) {
    __asm__ volatile("addiu $3,$0,0x40\n\tsyscall");
}

void DeleteSema(void) {
    __asm__ volatile("addiu $3,$0,0x41\n\tsyscall");
}

void SignalSema(void) {
    __asm__ volatile("addiu $3,$0,0x42\n\tsyscall");
}

void iSignalSema(void) {
    __asm__ volatile("addiu $3,$0,-0x43\n\tsyscall");
}

void WaitSema(void) {
    __asm__ volatile("addiu $3,$0,0x44\n\tsyscall");
}

void PollSema(void) {
    __asm__ volatile("addiu $3,$0,0x45\n\tsyscall");
}

void func_002A4AC0(void) {
    __asm__ volatile("addiu $3,$0,-0x46\n\tsyscall");
}

void ReferSemaStatus(void) {
    __asm__ volatile("addiu $3,$0,0x47\n\tsyscall");
}

void func_002A4AE0(void) {
    __asm__ volatile("addiu $3,$0,-0x48\n\tsyscall");
}

void func_002A4AF0(void) {
    __asm__ volatile("addiu $3,$0,0x49\n\tsyscall");
}

void func_002A4B00(void) {
    __asm__ volatile("addiu $3,$0,0x4A\n\tsyscall");
}

void func_002A4B10(void) {
    __asm__ volatile("addiu $3,$0,0x4B\n\tsyscall");
}

void func_002A4B20(void) {
    __asm__ volatile("addiu $3,$0,0x4C\n\tsyscall");
}

void func_002A4B30(void) {
    __asm__ volatile("addiu $3,$0,0x4D\n\tsyscall");
}

void func_002A4B40(void) {
    __asm__ volatile("addiu $3,$0,0x4E\n\tsyscall");
}

void func_002A4B50(void) {
    __asm__ volatile("addiu $3,$0,0x4F\n\tsyscall");
}

void func_002A4B60(void) {
    __asm__ volatile("addiu $3,$0,0x50\n\tsyscall");
}

void func_002A4B70(void) {
    __asm__ volatile("addiu $3,$0,0x51\n\tsyscall");
}

void func_002A4B80(void) {
    __asm__ volatile("addiu $3,$0,0x52\n\tsyscall");
}

void func_002A4B90(void) {
    __asm__ volatile("addiu $3,$0,-0x53\n\tsyscall");
}

void func_002A4BA0(void) {
    __asm__ volatile("addiu $3,$0,0x54\n\tsyscall");
}

void func_002A4BB0(void) {
    __asm__ volatile("addiu $3,$0,-0x55\n\tsyscall");
}

void func_002A4BC0(void) {
    __asm__ volatile("addiu $3,$0,0x56\n\tsyscall");
}

void func_002A4BD0(void) {
    __asm__ volatile("addiu $3,$0,0x57\n\tsyscall");
}

void func_002A4BE0(void) {
    __asm__ volatile("addiu $3,$0,-0x58\n\tsyscall");
}

void func_002A4BF0(void) {
    __asm__ volatile("addiu $3,$0,0x59\n\tsyscall");
}

void func_002A4C00(void) {
    __asm__ volatile("addiu $3,$0,-0x5A\n\tsyscall");
}

void func_002A4C10(void) {
    __asm__ volatile("addiu $3,$0,0x5B\n\tsyscall");
}

void func_002A4C20(void) {
    __asm__ volatile("addiu $3,$0,0x5C\n\tsyscall");
}

void func_002A4C30(void) {
    __asm__ volatile("addiu $3,$0,-0x5C\n\tsyscall");
}

void func_002A4C40(void) {
    __asm__ volatile("addiu $3,$0,0x5D\n\tsyscall");
}

void func_002A4C50(void) {
    __asm__ volatile("addiu $3,$0,-0x5D\n\tsyscall");
}

void func_002A4C60(void) {
    __asm__ volatile("addiu $3,$0,0x5E\n\tsyscall");
}

void func_002A4C70(void) {
    __asm__ volatile("addiu $3,$0,-0x5E\n\tsyscall");
}

void func_002A4C80(void) {
    __asm__ volatile("addiu $3,$0,0x5F\n\tsyscall");
}

void func_002A4C90(void) {
    __asm__ volatile("addiu $3,$0,-0x5F\n\tsyscall");
}

void func_002A4CA0(void) {
    __asm__ volatile("addiu $3,$0,0x60\n\tsyscall");
}

void func_002A4CB0(void) {
    __asm__ volatile("addiu $3,$0,0x61\n\tsyscall");
}

void func_002A4CC0(void) {
    __asm__ volatile("addiu $3,$0,0x62\n\tsyscall");
}

void func_002A4CD0(void) {
    __asm__ volatile("addiu $3,$0,0x63\n\tsyscall");
}

void FlushCache(void) {
    __asm__ volatile("addiu $3,$0,0x64\n\tsyscall");
}

void func_002A4CF0(void) {
    __asm__ volatile("addiu $3,$0,0x66\n\tsyscall");
}

void func_002A4D00(void) {
    __asm__ volatile("addiu $3,$0,-0x67\n\tsyscall");
}

void iFlushCache(void) {
    __asm__ volatile("addiu $3,$0,-0x68\n\tsyscall");
}

void func_002A4D20(void) {
    __asm__ volatile("addiu $3,$0,-0x6A\n\tsyscall");
}

void sceSifStopDma(void) {
    __asm__ volatile("addiu $3,$0,0x6B\n\tsyscall");
}

void func_002A4D40(void) {
    __asm__ volatile("addiu $3,$0,0x6C\n\tsyscall");
}

void func_002A4D50(void) {
    __asm__ volatile("addiu $3,$0,0x6D\n\tsyscall");
}

void func_002A4D60(void) {
    __asm__ volatile("addiu $3,$0,0x6E\n\tsyscall");
}

void func_002A4D70(void) {
    __asm__ volatile("addiu $3,$0,0x6F\n\tsyscall");
}

void GsGetIMR(void) {
    __asm__ volatile("addiu $3,$0,0x70\n\tsyscall");
}

void func_002A4D90(void) {
    __asm__ volatile("addiu $3,$0,-0x70\n\tsyscall");
}

void GsPutIMR(void) {
    __asm__ volatile("addiu $3,$0,0x71\n\tsyscall");
}

void func_002A4DB0(void) {
    __asm__ volatile("addiu $3,$0,-0x71\n\tsyscall");
}

void func_002A4DC0(void) {
    __asm__ volatile("addiu $3,$0,0x72\n\tsyscall");
}

void SetVSyncFlag(volatile s32 *flag, volatile s64 *csr) {
    __asm__ volatile("addiu $3,$0,0x73\n\tsyscall");
}

void SetSyscall(void) {
    __asm__ volatile("addiu $3,$0,0x74\n\tsyscall");
}

void _print(void) {
    __asm__ volatile("addiu $3,$0,0x75\n\tsyscall");
}

void SifDmaStat(void) {
    __asm__ volatile("addiu $3,$0,0x76\n\tsyscall");
}

void iSifDmaStat(void) {
    __asm__ volatile("addiu $3,$0,-0x76\n\tsyscall");
}

void SifSetDma(void) {
    __asm__ volatile("addiu $3,$0,0x77\n\tsyscall");
}

void iSifSetDma(void) {
    __asm__ volatile("addiu $3,$0,-0x77\n\tsyscall");
}

void SifSetDChain(void) {
    __asm__ volatile("addiu $3,$0,0x78\n\tsyscall");
}

void iSifSetDChain(void) {
    __asm__ volatile("addiu $3,$0,-0x78\n\tsyscall");
}

void SifSetReg(void) {
    __asm__ volatile("addiu $3,$0,0x79\n\tsyscall");
}

void SifGetReg(void) {
    __asm__ volatile("addiu $3,$0,0x7A\n\tsyscall");
}

void func_002A4E80(void) {
    __asm__ volatile("addiu $3,$0,0x7B\n\tsyscall");
}

void Deci2Call(void) {
    __asm__ volatile("addiu $3,$0,0x7C\n\tsyscall");
}

void func_002A4EA0(void) {
    __asm__ volatile("addiu $3,$0,0x7D\n\tsyscall");
}

void func_002A4EB0(void) {
    __asm__ volatile("addiu $3,$0,0x7E\n\tsyscall");
}

void func_002A4EC0(void) {
    __asm__ volatile("addiu $3,$0,0x7F\n\tsyscall");
}

extern s32 _sceTtyInitDone;
void sceTtyInit(void);

void func_002A4ED0(void) {
    _sceTtyInitDone = 0;
    sceTtyInit();
}

/* volatile in delay slots */

void _sceWaitVSync(void) {
    volatile u32 *status = (volatile u32 *) 0x1000F000;

    *status = 4;
    while (!(*status & 4)) {
    }
    *status = 4;
}

/* Wait for the next vertical blank; the GS status it starts with. */
s64 _sceWaitVSyncCsr(void) {
    volatile s32 flag;
    volatile s64 csr;
    volatile u32 *status = (volatile u32 *) 0x1000F000;

    SetVSyncFlag(&flag, &csr);
    flag = 0;
    *status = 4;
    while (!(*status & 4) && flag == 0) {
    }
    *status = 4;
    return csr;
}
