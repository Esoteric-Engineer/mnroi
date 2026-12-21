// Forwards its argument to a list-broadcast call on self (first function of a pair-carrying file).

extern "C" void HandleList_Invoke(void *self, int v);

extern "C" void fn_80435238(register void *self, register int v)
{
    HandleList_Invoke(self, v);
}
