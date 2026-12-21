/* Debug breakpoint trap that emits `break 1, 6` (code 0x406) then returns; no direct callers, likely a debug assert/breakpoint target. */ void debugBreak0x406(void)
{
    trap(0x406);
}
