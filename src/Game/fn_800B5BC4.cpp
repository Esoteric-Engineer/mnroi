// GameFlow: the debug-menu command dispatcher, the per-frame update, the overlays, the command
// queue, the level-load entry points and the pad hooks. The class and its fields are in
// docs/versus.md section 6; the unit owns the .rodata pool at 0x8048BDE0-0x8048BE78.

// Offsets are all that is known of the class; its real size is unknown.
class GameFlow
{
public:
    char unk0[0x14];
    int unk14;              // +0x14
    char unk18[0x4];
    unsigned char flags1C;  // +0x1C, single-bit flags
    char unk1D[0x3];
    unsigned int command;   // +0x20
    char unk24[0x4];
    int pendingScreen;      // +0x28
    char levelName[0x100];  // +0x2C
    int unk12C;             // +0x12C
    char unk130[0x4];
    int unk134;             // +0x134
    void *unk138;           // +0x138
    char unk13C[0x1C];
    int unk158;             // +0x158
    char unk15C[0x24];
    int unk180;             // +0x180
    char unk184[0x1C];
    int history[5];         // +0x1A0, most recent command first
    char unk1B4[0x8];
    int unk1BC;             // +0x1BC
    char unk1C0[0x20];
    int unk1E0;             // +0x1E0
    char unk1E4[0x14];
    int unk1F8[0x22];       // +0x1F8
    int unk280;             // +0x280

    void RunCommand();
    void Update();
    void DrawFrameRate();
    void SetLoadProgress(float progress, int redraw);
    void DrawLoadProgress(int a, int b);
    void BeginLoad();
    void EndLoad();
    void ClearPendingScreen();
    void OpenScreen(int screen, int keep);
    void LoadLevel(char *name);
    void LoadFrontend();
    void EndLevel(int a);
    int Stub6CFC(int index, void *table);
    void Stub6D48();
    void ClearCommandHistory();
    void Stub6E1C();
    int SetCommand(int command);
    int SetCommandBlocking(int command);
    int GetHistory(unsigned char index);
};

// The pad or input object; only its flags word at +0x7E is known.
typedef struct Unk7E
{
    char unk0[0x7E];
    unsigned short flags7E;
} Unk7E;

extern char lbl_80552110[]; // the game-state object G (docs/versus.md section 4.1)
extern GameFlow lbl_80552920; // the single GameFlow instance
extern char lbl_8052F060[]; // the level/world object
extern char lbl_80593BE8[]; // the globals object of Game/fn_80443908.cpp
extern char lbl_805722E8[];
extern char lbl_8057E430[];
extern const char lbl_8048BEA8[]; // "LATER", in the pool after this unit's claimed .rodata
extern void *lbl_8066BE10;
extern void *lbl_8066D6DC; // the overlay text object (docs/versus.md section 6)

extern "C" {

extern int fn_8012D470(void);
extern int fn_8005287C(void);
extern void fn_8011C008(void *obj, int a);
extern void fn_8002DB78(char *level);
extern void fn_8002D7A8(char *level, const char *name, int a, int b, int c, int d);
extern void fn_80128C3C(const char *name);
extern void *fn_8009543C(char *g, int a, const char *name);
extern int gameThing_IsPlayerChar(void *entity);
extern void *fn_80085AF0(void *entity);
extern int fn_80430050(char *level);
extern void fn_80096268(void *actor, int a, int b);
extern void fn_80446094(GameFlow *p, int a);
extern int fn_80431DDC(GameFlow *p);
extern int fn_80431E08(char *level);
extern int fn_80196BF0(void *p);
extern float Clock_GetRealDelta(char *globals);
extern void *fn_80432BC4(void);
extern int fn_804460BC(void *p);
extern int fn_8016732C(void *p);
extern void fn_8021A5FC(int a);
extern void fn_801284D4(void);
extern int fn_800B5124(GameFlow *p);
extern void fn_800B47C0(GameFlow *p);

extern int sprintf(char *dst, const char *fmt, ...);
extern unsigned int fn_804324EC(char *globals);
extern int fn_800FE284(int index);
extern int Text_SetFont(void *text, int font);
extern void fn_80101188(void *text, float height);
extern void fn_80100C08(void *text, int a);
extern int fn_800B92DC(void **text, const char *s, float x, float y);

extern void Pad_Reset(void);
extern void fn_8044606C(GameFlow *p);
extern void fn_804325CC(char *globals);
extern void Clock_PauseGame(char *globals);
extern int fn_80432D74(GameFlow *p);
extern void fn_8002F884(char *level, int a);
extern void fn_8012D400(int a);
extern void fn_8002D90C(char *level, const char *when);
extern void fn_8012873C(void);
extern void fn_8043323C(char *p, int a);
extern char *strcpy(char *dst, const char *src);
extern void fn_800B7204(GameFlow *p);
extern void fn_800B7268(GameFlow *p);
extern void fn_800B72B4(GameFlow *p);
extern void fn_800B73C4(GameFlow *p);
extern void fn_800B743C(GameFlow *p);
extern void fn_800B74C4(GameFlow *p);
extern void fn_800B7514(GameFlow *p);
extern void fn_800B7584(GameFlow *p);
extern void fn_800B7654(GameFlow *p);
extern void fn_800B76C0(GameFlow *p);
extern void fn_800B7894(GameFlow *p);
extern void fn_800B7918(GameFlow *p);
extern void fn_800B797C(GameFlow *p);
extern void fn_800B7A0C(GameFlow *p);
extern void fn_800B7AA4(GameFlow *p);
extern void fn_800B7B34(GameFlow *p);
extern void fn_800B7B98(GameFlow *p);
extern void fn_800B7BD4(GameFlow *p);
extern void fn_800B7C50(GameFlow *p);
extern void fn_800B7D28(GameFlow *p);
extern void fn_800B7D6C(GameFlow *p);
extern void fn_800B7DB0(GameFlow *p);
extern void fn_800B7DF4(GameFlow *p);
extern void fn_800B7E38(GameFlow *p);
extern void fn_800B7EA4(GameFlow *p);
extern void fn_800B7F04(GameFlow *p);
extern void fn_800B7F64(GameFlow *p);
extern void fn_800B7FC4(GameFlow *p);
extern void fn_800B8024(GameFlow *p);
extern void fn_800B8084(GameFlow *p);
extern void fn_800B80E0(GameFlow *p);
extern void fn_800B8174(GameFlow *p, int a);
extern void fn_800B81D0(GameFlow *p);
extern void fn_800B8210(GameFlow *p);
extern int fn_800B8290(GameFlow *p);
extern void fn_800B831C(GameFlow *p);
extern void fn_800B8408(GameFlow *p);
extern void fn_800B84F4(GameFlow *p);
extern void fn_800B8544(GameFlow *p);

extern void fn_800B4AB8(GameFlow *p, unsigned short port);
extern void fn_800B4CF8(GameFlow *p, unsigned short port);

}

void GameFlow::RunCommand()
{
    void *entity;
    register void *actor;

    unk12C = 0;

    if (fn_8012D470() == 0 || unk158 != 0) {
        return;
    }

    if (command > 0x33 && command <= 0x38) {
        fn_800B7204(this);
        return;
    }

    if (command > 0x38 && command <= 0x3D) {
        unk1BC = command - 5;
        OpenScreen(4, 1);
        SetCommand(0);
        return;
    } else if (command > 0x2E && command <= 0x33) {
        fn_800B7268(this);
    } else if (command > 0x560 && command <= 0x661) {
        fn_800B73C4(this);
    } else if (command > 0x35E && command <= 0x45F) {
        fn_800B743C(this);
    } else if (command > 0x45F && command <= 0x560) {
        fn_800B74C4(this);
    } else if (command > 0x25D && command <= 0x35E) {
        fn_800B7584(this);
    }

    switch (command) {
    case 0x0:
        break;
    case 0x13:
        OpenScreen(0x21, 1);
        SetCommand(4);
        break;
    case 0x15:
        fn_800B7C50(this);
        break;
    case 0x16:
        break;
    case 0x19:
        SetCommand(0x4A);
        break;
    case 0x8:
        fn_800B7E38(this);
        fn_8011C008(lbl_8066BE10, 1);
        break;
    case 0x2:
        fn_800B7DB0(this);
        break;
    case 0x1:
        fn_800B7D6C(this);
        break;
    case 0x4:
        fn_800B7D28(this);
        break;
    case 0x5:
        fn_800B7DF4(this);
        break;
    case 0x26:
        SetCommand(0);
        OpenScreen(0xC, 1);
        break;
    case 0x27:
        fn_800B81D0(this);
        SetCommand(0x26);
        unk1BC = 0x10;
        break;
    case 0x2E:
        fn_800B7514(this);
        break;
    case 0x1C:
        fn_800B7EA4(this);
        break;
    case 0x1D:
        fn_800B7F04(this);
        break;
    case 0x1E:
        fn_800B80E0(this);
        break;
    case 0x1F:
        fn_800B7F64(this);
        break;
    case 0x20:
        fn_800B7FC4(this);
        break;
    case 0x21:
        fn_800B8024(this);
        break;
    case 0x22:
        fn_800B8084(this);
        break;
    case 0x59:
        fn_800B8174(this, 0);
        break;
    case 0x5A:
        fn_800B8174(this, 1);
        break;
    case 0x5B:
        fn_800B8174(this, 2);
        break;
    case 0x9:
        OpenScreen(0x11, 1);
        SetCommand(0);
        break;
    case 0x28:
        fn_800B8210(this);
        break;
    case 0x2B:
        if (fn_800B8290(this) == 0) {
            return;
        }
    case 0x2C:
        fn_800B831C(this);
        break;
    case 0x29:
        if (fn_800B8290(this) == 0) {
            return;
        }
    case 0x2A:
        fn_800B8408(this);
        break;
    case 0xA:
        OpenScreen(0x15, 1);
        SetCommand(0);
        break;
    case 0x2D:
        fn_800B7BD4(this);
        break;
    case 0x23:
        OpenScreen(0x1B, 1);
        SetCommand(0);
        break;
    case 0x24:
        OpenScreen(0x1D, 1);
        SetCommand(0);
        break;
    case 0x25:
        OpenScreen(0x1E, 1);
        SetCommand(0);
        break;
    case 0xB:
        OpenScreen(0x17, 1);
        SetCommand(0);
        break;
    case 0xD:
        OpenScreen(0x18, 1);
        SetCommand(0);
        break;
    case 0x4F:
        fn_800B8544(this);
        break;
    case 0x6:
        fn_800B84F4(this);
        break;
    case 0xE:
        OpenScreen(0x19, 1);
        SetCommand(0);
        break;
    case 0xF:
        OpenScreen(0x1A, 1);
        SetCommand(0);
        break;
    case 0x11:
        OpenScreen(0x1F, 1);
        SetCommand(0);
        break;
    case 0x12:
        OpenScreen(0x20, 1);
        SetCommand(0);
        break;
    case 0x17:
        SetCommand(0x18);
        break;
    case 0x10:
        fn_800B72B4(this);
        break;
    case 0x18:
        fn_800B7654(this);
        break;
    case 0x14:
        fn_800B76C0(this);
        break;
    case 0x3E:
        if (fn_8005287C() == 0) {
            SetCommand(0);
            EndLoad();
            break;
        }
        unk14 = 1;
        if ((((Unk7E *)lbl_8057E430)->flags7E & 4) != 0) {
        }
        fn_80446094(this, 0);
        fn_800B7894(this);
        break;
    case 0x3F:
        fn_80446094(this, 1);
        fn_800B7894(this);
        break;
    case 0x42:
        fn_80446094(this, 2);
        fn_800B7894(this);
        break;
    case 0x41:
        OpenScreen(0x6, 1);
        SetCommand(0);
        break;
    case 0x40:
        OpenScreen(0x1, 1);
        SetCommand(0);
        break;
    case 0x43:
        unk14 = 0;
        fn_800B7918(this);
        break;
    case 0x46:
        fn_800B797C(this);
        break;
    case 0x44:
        OpenScreen(0x8, 1);
        SetCommand(0);
        break;
    case 0x45:
        fn_800B7A0C(this);
        break;
    case 0x47:
        OpenScreen(0x2, 1);
        SetCommand(0);
        break;
    case 0x48:
        OpenScreen(0x3, 1);
        SetCommand(0);
        break;
    case 0x49:
        OpenScreen(0x5, 1);
        SetCommand(0);
        break;
    case 0x4A:
        unk14 = 0;
        fn_800B7AA4(this);
        break;
    case 0x58:
        fn_8002DB78(lbl_8052F060);
        break;
    case 0x4B:
        fn_800B7B34(this);
        break;
    case 0x4C:
        OpenScreen(0xA, 1);
        SetCommand(0);
        break;
    case 0x50:
        entity = fn_8009543C(lbl_80552110, unk280, "plr_wolverine");
        if (entity != 0 && gameThing_IsPlayerChar(entity) != 0) {
            actor = fn_80085AF0(entity);
            fn_80096268(actor, fn_80430050(lbl_8052F060), 0);
        }
        SetCommand(0);
        break;
    case 0x51:
        entity = fn_8009543C(lbl_80552110, unk280, "plr_ironman");
        if (entity != 0 && gameThing_IsPlayerChar(entity) != 0) {
            actor = fn_80085AF0(entity);
            fn_80096268(actor, fn_80430050(lbl_8052F060), 0);
        }
        SetCommand(0);
        break;
    case 0x52:
        fn_8002D7A8(lbl_8052F060, "powerplant", 8, 0, 0, 0);
        SetCommand(0);
        break;
    case 0x53:
        fn_8002D7A8(lbl_8052F060, "0_Test_Clash", 8, 0, 0, 0);
        SetCommand(0);
        break;
    case 0x54:
        fn_8002D7A8(lbl_8052F060, "0_Test_Arena", 8, 0, 0, 0);
        SetCommand(0);
        break;
    case 0x55:
        fn_8002D7A8(lbl_8052F060, "0_Test_Look", 8, 0, 0, 0);
        SetCommand(0);
        break;
    case 0x56:
        fn_80128C3C("example1");
        SetCommand(0);
        break;
    case 0x57:
        fn_80128C3C("example2");
        SetCommand(0);
        break;
    case 0x4D:
        fn_800B7B98(this);
        break;
    case 0x4E:
        OpenScreen(0xB, 1);
        SetCommand(0);
        break;
    default:
        break;
    }
}

void GameFlow::Update()
{
    float dt;

    if (fn_80431DDC(this) != 0 && fn_80431E08(lbl_8052F060) == 0) {
        return;
    }

    fn_80196BF0(unk138);
    dt = Clock_GetRealDelta(lbl_80593BE8);

    if ((flags1C & 1) && fn_804460BC(fn_80432BC4()) == 0) {
        if (unk134 != 0) {
            fn_8021A5FC(-1);
        }
        fn_801284D4();
    }

    fn_8016732C(fn_80432BC4());

    if (fn_800B5124(this) != 0) {
        return;
    }

    if (unk1E0 == 1) {
        DrawFrameRate();
    }
    fn_800B47C0(this);
}

void GameFlow::DrawFrameRate()
{
    float frameTime;
    float fps;
    char unk10[0x18];       // dead locals; only their stack slots survive in the release build
    int oldFont;
    int unk2C;
    char text[0x80];

    frameTime = fn_804324EC(lbl_80593BE8) * 0.001f;
    fps = 1.0f / frameTime;

    oldFont = Text_SetFont(lbl_8066D6DC, fn_800FE284(5));
    if (unk1E0 == 1) {
        fn_80101188(lbl_8066D6DC, 32.0f);
    } else {
        fn_80101188(lbl_8066D6DC, 16.0f);
    }
    fn_80100C08(lbl_8066D6DC, 0);
    sprintf(text, "%.0f", fps);
    fn_800B92DC(&lbl_8066D6DC, text, 555.0f, 30.0f);
    Text_SetFont(lbl_8066D6DC, oldFont);
}

// The loader calls this with a fraction in [0,1]; the drawing itself is stripped in the release.
void GameFlow::SetLoadProgress(float progress, int redraw)
{
    if (redraw != 0) {
        DrawLoadProgress(1, 0);
    }
}

void GameFlow::DrawLoadProgress(int a, int b)
{
}

// Called at the head of every level load; EndLoad() undoes it when the load finishes.
void GameFlow::BeginLoad()
{
    flags1C = 3;
    Pad_Reset();
}

void GameFlow::EndLoad()
{
    fn_8044606C(this);
    flags1C = 4;
    fn_804325CC(lbl_80593BE8);
}

void GameFlow::ClearPendingScreen()
{
    if (pendingScreen != 0) {
        pendingScreen = 0;
    }
}

void GameFlow::OpenScreen(int screen, int keep)
{
    pendingScreen = screen;
    if (fn_80432D74(this) != 0 || keep == 0) {
        ClearPendingScreen();
    }
}

void GameFlow::LoadLevel(char *name)
{
    BeginLoad();
    Clock_PauseGame(lbl_80593BE8);
    fn_8002F884(lbl_8052F060, 5);
    if (name != 0) {
        strcpy(levelName, name);
    } else {
        levelName[0] = 0;
    }
    SetCommand(0x42);
}

void GameFlow::LoadFrontend()
{
    BeginLoad();
    Clock_PauseGame(lbl_80593BE8);
    fn_8002F884(lbl_8052F060, 5);
    SetCommand(8);
    fn_8012D400(0);
}

void GameFlow::EndLevel(int a)
{
    fn_8002D90C(lbl_8052F060, lbl_8048BEA8);
}

int GameFlow::Stub6CFC(int index, void *table)
{
    if (index < 0) {
        return 0;
    }
    return 1;
}

void GameFlow::Stub6D48()
{
    return;
}

void GameFlow::ClearCommandHistory()
{
    unsigned int i;

    i = 0;
    while (i <= 4) {
        history[i] = 0;
        i++;
    }
    i = 0;
    while (i <= 0x21) {
        unk1F8[i] = 0;
        i++;
    }
}

void GameFlow::Stub6E1C()
{
}

// Queues a command for RunCommand() and pushes it onto the five-deep history.
int GameFlow::SetCommand(int command)
{
    int i;

    unk180 = 0xFF;
    Stub6E1C();
    fn_8012873C();
    fn_801284D4();
    this->command = command;
    if (this->command == 0) {
        return 0;
    }
    if (this->command != 6) {
        i = 4;
        while (i != 0) {
            history[i] = history[i - 1];
            i--;
        }
        history[0] = this->command;
    }
    return 1;
}

// Blocks RunCommand() through +0x158 until the transition on lbl_805722E8 is done.
int GameFlow::SetCommandBlocking(int command)
{
    unk158 = 1;
    fn_8043323C(lbl_805722E8, 1);
    return SetCommand(command);
}

int GameFlow::GetHistory(unsigned char index)
{
    return history[index];
}

// The two pad hooks fn_801AA5E4 registers (fn_80445F28 / fn_80445F4C); the port is the SI channel.
void OnPadRemoved(unsigned short port)
{
    fn_800B4AB8(&lbl_80552920, port);
}

void OnPadInserted(unsigned short port)
{
    fn_800B4CF8(&lbl_80552920, port);
}
