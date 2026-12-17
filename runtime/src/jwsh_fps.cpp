// Stranglehold: frame rates above the game's 30.
//
// Unreal Engine 3's main loop (sub_823F78F8, FEngineLoop::Tick) ends with the
// frame limiter: it takes a maximum tick rate - the constant 30.0 at 0x82002BB8
// on this path, otherwise the engine's GetMaxTickRate (vtable +232) - and sleeps
// (sub_82893978, appSleep(seconds) in f1) for 1 / rate minus the time the frame
// took. A profile of the menu showed the game thread asleep there 85% of the time.
// The 30.0 constant is shared with other code, so it isn't changed; instead the
// sleep from that one call site is shortened by (1/30 - 1/fps), which gives the
// fps option's rate. The engine steps the world by the real time between
// frames, so game speed stays the same. 30 (and video mode, which holds 30)
// leave the game's own wait untouched.
#include "game.h"

#if GAME_JWSH
#include "log.h"
#include "options.h"

#include "ppc_context.h"

#include <atomic>

extern "C" void __imp__sub_82893978(PPCContext& ctx, uint8_t* base);

PPC_FUNC(sub_82893978)
{
    constexpr uint32_t kLimiterReturn = 0x823F7E90;   // the main loop's frame-limiter call
    if (uint32_t(ctx.lr) == kLimiterReturn)
    {
        int fps = jwsh::options::Fps();
        double want = fps > 30 ? double(fps) : 30.0;
        // Paced to the display: its exact rate (39.96 rather than 40 at 119.88 Hz).
        if (float paced = jwsh::options::PacedFps(); paced > 0)
            want = paced;
        if (want > 30.0)
        {
            static std::atomic<int> s_logged{ 0 };
            int last = s_logged.exchange(int(want * 1000));
            if (last != int(want * 1000))
                jwsh::Log("Frame rate: game's frame limiter now %.3f FPS", want);
            double wait = ctx.f1.f64 - (1.0 / 30.0 - 1.0 / want);
            if (wait <= 0)
                return;
            ctx.f1.f64 = wait;
        }
    }
    __imp__sub_82893978(ctx, base);
}
#endif
