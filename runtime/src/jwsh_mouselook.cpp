// Stranglehold: native mouse look through Unreal's own input.
//
// The Xbox viewport's input pass (sub_82C40100, UXenonViewport::ProcessInput,
// f1 = DeltaTime) reads each controller and hands the engine every button and
// axis by key name: the viewport client's InputKey (vtable +12) and InputAxis
// (vtable +16: r4 = the FViewport at this + 4, r5 = controller, r6 = the key's
// FName, f1 = delta, f2 = DeltaTime). The PC key names are still registered
// (sub_829C0B90 stores each FName in a global: MouseX at 0x8335B2E4, MouseY at
// 0x8335B2EC) and the cooked PlayerInput still binds MouseX / MouseY to
// aMouseX / aMouseY. So after the controllers, the mouse movement is handed to
// the engine as MouseX / MouseY for player 1, the way the PC build gets it,
// rather than as a right stick (no stick acceleration or dead zone).
//
// JWSH_MOUSELOOK_TEST=<x per frame> (diagnostics): turn as if the mouse moved
// that much every frame, to check the game reacts.
#include "game.h"

#if GAME_JWSH
#include "input.h"
#include "log.h"
#include "memory.h"
#include "options.h"

#include "ppc_context.h"

#include <atomic>
#include <cstdlib>

extern "C" void __imp__sub_82C40100(PPCContext& ctx, uint8_t* base);

namespace
{
    constexpr uint32_t kKeyMouseX = 0x8335B2E4;
    constexpr uint32_t kKeyMouseY = 0x8335B2EC;

    void InputAxis(PPCContext& ctx, uint8_t* base, uint32_t viewport, uint32_t key, double delta, double deltaTime)
    {
        uint32_t client = PPC_LOAD_U32(viewport + 56);
        if (!client)
            return;
        uint32_t vtable = PPC_LOAD_U32(client);
        uint32_t fn = PPC_LOAD_U32(vtable + 16);
        ctx.r3.u64 = client;
        ctx.r4.u64 = viewport + 4;
        ctx.r5.u64 = 0;   // player 1
        ctx.r6.u64 = PPC_LOAD_U64(key);
        ctx.f1.f64 = double(float(delta));
        ctx.f2.f64 = double(float(deltaTime));
        PPC_CALL_INDIRECT_FUNC(fn);
    }
}

PPC_FUNC(sub_82C40100)
{
    uint32_t viewport = ctx.r3.u32;
    double deltaTime = ctx.f1.f64;
    __imp__sub_82C40100(ctx, base);

    static const double s_test = [] {
        const char* v = std::getenv("JWSH_MOUSELOOK_TEST");
        return v ? std::atof(v) : 0.0;
    }();
    static const double s_testY = [] {
        const char* v = std::getenv("JWSH_MOUSELOOK_TEST_Y");
        return v ? std::atof(v) : 0.0;
    }();
    double dx = 0, dy = 0;
    if (s_test != 0 || s_testY != 0)
    {
        dx = s_test;
        dy = s_testY;
    }
    else if (!jwsh::options::MouseNative() || !jwsh::TakeLookDelta(dx, dy))
        return;
    if (dx == 0 && dy == 0)
        return;

    // The game's script turns about 4.5 degrees per count (measured: 1 a frame
    // turned a half circle a second at 40 FPS), far more than a desktop mouse
    // wants. mouse_sensitivity 50 gives about 0.07 degrees per pixel, a usual
    // PC shooter feel; 1-200 scales it.
    double scale = jwsh::options::MouseSensitivity() / 50.0 / 64.0;
    if (jwsh::options::MouseInvertY())
        dy = -dy;
    PPCContext saved = ctx;
    if (dx != 0)
        InputAxis(ctx, base, viewport, kKeyMouseX, dx * scale, deltaTime);
    if (dy != 0)
        InputAxis(ctx, base, viewport, kKeyMouseY, -dy * scale, deltaTime);
    ctx = saved;

    static std::atomic<int> s_logged{ 0 };
    if (s_logged.fetch_add(1) == 0)
        jwsh::Log("Mouse: native look through Unreal's MouseX / MouseY (first move %.1f, %.1f)", dx, dy);
}
#endif
