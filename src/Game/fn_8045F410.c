// BaseF destructor: forwards to the root's with the in-charge flag (docs/versus.md section 5). Names are guesses.
extern void RefBase_Destroy(void *self, int a);

void fn_8045F410(register void *self, register int inChrg)
{
    RefBase_Destroy(self, inChrg);
}
