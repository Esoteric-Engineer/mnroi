// RealCore glue: the audio library's bank loader, stream and channel queries (docs/core.md row 24).
// .rodata 0x804BF474-0x804BF48C: the pools of fn_80413C7C and fn_80413D88.

typedef struct Bank
{
    char unk0[6];
    unsigned short count;
    int dataOffset;
    int sampleSize; // bytes copied to audio memory
    int dataSize;
    int patches[1]; // each relative to itself, 0 if none
} Bank;

typedef struct BankSlot
{
    Bank *bank;
    int samples; // audio memory
    unsigned char loading;
} BankSlot;

typedef struct Channel
{
    char unk0[0x14];
    int length;
    int unk18;
    char unk1C[4];
    unsigned short rate;
    char unk22[0x38 - 0x22];
    float level;
    char unk3C[0x6E - 0x3C];
    unsigned short unk6E;
    char unk70[0x8E - 0x70];
    unsigned short unk8E;
} Channel;

typedef struct Sound
{
    char unk0[0x168];
    unsigned char started;
    char unk169[0x1C4 - 0x169];
    void (*unk1C4)(void);
    char unk1C8[0x1D4 - 0x1C8];
    Channel *channels;
    BankSlot *banks;
} Sound;

typedef struct BankLoad
{
    unsigned char busy;
    unsigned short slot;
    int transfer;
    char unk8[8];
    int done; // bytes
} BankLoad;

typedef struct Request
{
    char unk0[0xC];
    int id;
    int rate; // bytes per second
    char unk14[0xC];
    int unk20;
} Request;

typedef struct Stream
{
    int file;
    int channel;
    int unk8;
    char unkC[8];
    unsigned short rate;
    char unk16[0x120 - 0x16];
    Request *current;
    char unk124[4];
    int queued;
    char unk12C[0x144 - 0x12C];
    float level;
} Stream;

typedef struct StreamStatus
{
    int queued;
    int id;
    int ms;
} StreamStatus;

typedef struct PatchInfo
{
    char unk0[2];
    unsigned char count;
} PatchInfo;

typedef struct PatchVoices
{
    char unk0[0x18];
    int unk18[6];
    int unk30[6];
} PatchVoices;

extern void fn_8024D258(void); // lock
extern void fn_8024D298(void); // unlock
extern int fn_8024B47C(int h);
extern int fn_8024B5A0(void);
extern void *fn_8024B5E4(Bank *bank, int patch);
extern void fn_8024C348(void);
extern int fn_8024C4DC(int slot);
extern void fn_8024C564(void (*fn)(void));
extern void fn_8024C59C(void (*fn)(void));
extern void fn_8024CBE0(int p);
extern void fn_8024CEC8(int heap, void *patch, int samples, int *state);
extern Stream *fn_8024D790(int h);
extern int fn_8024DF80(int a, int b, int c, int d, int e, int f, int g);
extern int fn_8024E2E0(int h, int a, int b, int c, int kind);
extern Request *fn_8024ECC8(int id);
extern int fn_802542D8(void);
extern int fn_802549B4(int channel);
extern int fn_80254C58(int heap, int size);
extern int fn_80254CE8(int heap, void *src, int dst, int size);
extern int fn_80254D3C(int transfer);
extern void fn_80258188(Bank *bank, void *patch, PatchInfo *info, PatchVoices *voices, void *a, int b);
extern int fn_802586A4(int voice, int *channel);
extern int fn_80258F40(int a);
extern unsigned int fn_804118FC(int h);

extern Sound lbl_80635AF0;
extern BankLoad lbl_8066A118;

static inline int Round(float f)
{
    return !(f < 0.0f) ? (int)(f + 0.5f) : (int)(f - 0.5f);
}

void fn_80413900(void)
{
    BankSlot *slot = &lbl_80635AF0.banks[lbl_8066A118.slot];
    Bank *bank = slot->bank;
    int state;
    int i;

    if (bank->sampleSize) {
        state = 0;
        for (i = 0; i < bank->count; i++) {
            if (bank->patches[i]) {
                fn_8024CEC8(0x200, (char *)&bank->patches[i] + bank->patches[i], slot->samples, &state);
            }
        }
    }
    slot->loading = 0;
    lbl_8066A118.busy = 0;
}

void fn_804139B4(void)
{
    BankSlot *slot;
    Bank *bank;
    int size;

    if (fn_80254D3C(lbl_8066A118.transfer) || lbl_8066A118.transfer <= 0) {
        slot = &lbl_80635AF0.banks[lbl_8066A118.slot];
        bank = slot->bank;
        if (slot->samples && (size = bank->sampleSize - lbl_8066A118.done)) {
            if (size > 0x10000) {
                size = 0x10000;
            }
            lbl_8066A118.transfer = fn_80254CE8(0x200, (char *)bank + bank->dataOffset + bank->dataSize + lbl_8066A118.done, slot->samples + lbl_8066A118.done, size);
            lbl_8066A118.done += size;
        } else {
            fn_80413900();
            fn_8024C59C(fn_804139B4);
        }
    }
}

int fn_80413A88(int *h, Bank *bank)
{
    BankSlot *slot;
    int result = 0;

    lbl_80635AF0.unk1C4 = fn_8024C348;
    fn_8024D258();
    *h = fn_8024B5A0();
    lbl_8066A118.slot = *h;
    slot = &lbl_80635AF0.banks[*h];
    slot->bank = bank;
    slot->samples = 0;
    if (bank->sampleSize) {
        slot->samples = fn_80254C58(0x200, bank->sampleSize + 0x30);
        if (!slot->samples) {
            slot->bank = 0;
            result = -6;
            goto done;
        }
    }
    if (bank->sampleSize || bank->dataSize) {
        slot->loading = 1;
        lbl_8066A118.busy = 1;
        lbl_8066A118.done = 0;
        result = 7;
        fn_8024C564(fn_804139B4);
    } else {
        fn_80413900();
        result = 8;
    }
done:
    fn_8024D298();
    return result;
}

int fn_80413B84(void)
{
    return !lbl_8066A118.busy;
}

int fn_80413B98(int slot, int patch, PatchInfo *info, PatchVoices *voices, void *a)
{
    void *p;
    int i;

    if (fn_8024C4DC(slot) < 0) {
        return -8;
    }
    p = fn_8024B5E4(lbl_80635AF0.banks[slot].bank, patch);
    if (!p) {
        return -8;
    }
    fn_8024D258();
    fn_80258188(lbl_80635AF0.banks[slot].bank, p, info, voices, a, 0);
    for (i = 0; i < info->count; i++) {
        if (voices->unk18[i]) {
            fn_8024CBE0(voices->unk18[i]);
            voices->unk18[i] = 0;
            voices->unk30[i] = 0;
        }
    }
    fn_8024D298();
    return 0;
}

int fn_80413C7C(int h)
{
    int channel = fn_8024B47C(h);

    if (channel < 0) {
        return -8;
    }
    return Round(lbl_80635AF0.channels[channel].level * 127.0f);
}

int fn_80413D10(void)
{
    if (!lbl_80635AF0.started) {
        return 0;
    }
    return fn_802542D8();
}

int fn_80413D48(int a, int b, int c, int d, int e, int f)
{
    return fn_8024DF80(b, c, d, e, f, a, 1);
}

int fn_80413D88(int h)
{
    Stream *s = fn_8024D790(h);
    int level;

    if (!s) {
        return -8;
    }
    level = fn_80413C7C(s->channel);
    if (level >= 0) {
        return level;
    }
    return Round(s->level * 127.0f);
}

int fn_80413E20(int id, int a)
{
    int result;
    Request *r;

    fn_8024D258();
    result = -8;
    r = fn_8024ECC8(id);
    if (r) {
        result = 0;
        r->unk20 = (short)a;
    }
    fn_8024D298();
    return result;
}

int fn_80413E78(int h, int a, int b, int c)
{
    return fn_8024E2E0(h, a, b + c, 0, 1);
}

int fn_80413EA4(int h, int a, int b)
{
    return fn_8024E2E0(h, a, 0, b, 2);
}

int fn_80413ED0(int h, StreamStatus *status)
{
    Stream *s;
    Request *r;
    unsigned int bytes;

    status->ms = 0;
    status->id = 0;
    status->queued = 0;
    s = fn_8024D790(h);
    if (!s) {
        return -8;
    }
    status->queued = s->queued;
    if (status->queued) {
        r = s->current;
        status->id = r->id;
        if (s->rate) {
            status->ms = (unsigned int)(fn_80258F40(s->unk8) * 1000) / s->rate;
            if (status->ms == 0) {
                r = fn_8024ECC8(status->id);
                if (r->rate) {
                    bytes = fn_804118FC(s->file);
                    if (bytes > 4000000) {
                        bytes = 4000000;
                    }
                    status->ms = bytes * 1000 / r->rate;
                }
            }
        }
    }
    return 0;
}

int fn_80413FB0(int h)
{
    int voice = fn_8024B47C(h);
    int best = -7;
    int channel;
    int pos;
    int left;
    Channel *c;

    if (voice >= 0) {
        channel = -1;
        while (fn_802586A4(voice, &channel)) {
            c = &lbl_80635AF0.channels[channel];
            if (c->unk18 > 0) {
                pos = -7;
            } else {
                pos = fn_802549B4(channel);
            }
            if (pos >= 0) {
                left = (c->length - pos) * 100 / c->rate;
                if (c->unk8E > 0x10) {
                    left = (left << 12) / c->unk8E;
                    left = (left << 12) / c->unk6E;
                } else {
                    left = 0x7FFFFFFF;
                }
                if (left > best) {
                    best = left;
                }
            }
        }
    }
    return best;
}
