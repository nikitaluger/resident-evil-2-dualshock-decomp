/**
 * Triggers the PSX break trap 0x406 (break 1,6) and returns.
 */
void raiseBreakTrap406(void)
{
    trap(0x406);
}
