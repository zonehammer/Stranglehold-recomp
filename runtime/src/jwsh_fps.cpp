// Stranglehold: frame rates above the game's 30.
//
// Unreal Engine 3's main loop (sub_823F78F8, FEngineLoop::Tick) ends with the
// frame limiter: it takes a maximum tick rate - the constant 30.0 at 0x82002BB8
// on this path, otherwise the engine's GetMaxTickRate (vtable +232) - and sleeps
// (sub_82893978, appSleep(seconds) in f1) for 1 / rate minus the time the frame
// took. A profile of the menu showed the game thread asleep there 85% of the time.
// The 30.0 constant is shared with other code, so it isn't changed; instead the
// wait from that one call site is replaced (below) to give the fps option's
// rate. The engine steps the world by the real time between frames, so game
// speed stays the same.
#include "game.h"

#if GAME_JWSH
#include "log.h"
#include "options.h"

#include "ppc_context.h"

#include <algorithm>
#include <atomic>

#include "os.h"

#include <thread>

extern "C" void __imp__sub_82893978(PPCContext& ctx, uint8_t* base);

// The game's own wait is Sleep(whole milliseconds), truncated, measured from a
// time taken part-way through the frame: it came out about 2 ms short (32 FPS
// at its 30, 43-44 at 40). From this call site the wait is replaced by a paced
// deadline on the host clock: frames leave the limiter exactly 1 / fps apart
// (30 included), sleeping to about 1 ms before and spinning the rest. A frame
// that ran long starts a new schedule instead of rushing to catch up.
PPC_FUNC(sub_82893978)
{
    constexpr uint32_t kLimiterReturn = 0x823F7E90;   // the main loop's frame-limiter call
    if (uint32_t(ctx.lr) != kLimiterReturn)
    {
        __imp__sub_82893978(ctx, base);
        return;
    }
    int fps = jwsh::options::Fps();
    double want = fps > 30 ? double(fps) : 30.0;
    // Paced to the display: its exact rate (39.96 rather than 40 at 119.88 Hz).
    if (float paced = jwsh::options::PacedFps(); paced > 0)
        want = paced;
    static std::atomic<int> s_logged{ 0 };
    if (s_logged.exchange(int(want * 1000)) != int(want * 1000))
        jwsh::Log("Frame rate: game's frame limiter now %.3f FPS", want);

    static uint64_t s_next = 0;   // game thread only
    // A hair faster than the rate, so the frame is always ready and the guest
    // vblank (2 per frame at fps x 2 Hz) sets the exact pace; otherwise the two
    // clocks drift and now and then a frame shows for 1 or 3 vblanks (judder).
    uint64_t period = uint64_t(1e9 / (want * 1.004));
    uint64_t now = jwsh::os::MonotonicNs();
    s_next += period;
    if (s_next < now || s_next > now + period * 2)
    {
        // Late (or the first frame / a rate change): start again from now, with
        // the wait the game asked for as the guide.
        s_next = now + std::min<uint64_t>(period, uint64_t(std::max(0.0, ctx.f1.f64) * 1e9));
    }
    if (s_next > now + 1500000)
        jwsh::os::SleepNs(s_next - now - 1000000);
    while (jwsh::os::MonotonicNs() < s_next)
        std::this_thread::yield();
}

// Field of view. UE3's FPerspectiveMatrix(HalfFOV f1, Width f2, Height f3, MinZ f4)
// (sub_82712F28) builds every camera projection; the game camera's come from
// sub_82AA0400 (calls returning to 0x82AA0880 and 0x82AA0990). A scan of the
// menus and the first level saw 90 degrees (horizontal) there, with the game's
// own changes (aiming, cut-scenes) around it. Those projections get their
// tan(HalfFOV) scaled by tan(fov / 2) / tan(45), so the game's own zoom stays
// relative to the slider; at 90 nothing changes.
#include <cmath>
extern "C" void __imp__sub_82712F28(PPCContext& ctx, uint8_t* base);
PPC_FUNC(sub_82712F28)
{
    uint32_t lr = uint32_t(ctx.lr);
    int fov = jwsh::options::CameraFov();
    if ((lr == 0x82AA0880 || lr == 0x82AA0990) && fov != 90 && ctx.f1.f64 > 0 && ctx.f1.f64 < 1.55)
    {
        constexpr double kPi = 3.14159265358979;
        double scale = std::tan(fov * kPi / 360.0);   // tan(45) is 1
        double half = std::atan(std::tan(ctx.f1.f64) * scale);
        static std::atomic<int> s_logged{ 0 };
        static std::atomic<int> s_last{ 0 };
        int key = int(ctx.f1.f64 * 100000) ^ (fov << 20);
        if (s_last.exchange(key) != key && s_logged.fetch_add(1) < 20)
            jwsh::Log("FOV: camera %.1f degrees widened to %.1f (slider %d)", ctx.f1.f64 * 360 / kPi, half * 360 / kPi, fov);
        ctx.f1.f64 = half;
    }
    __imp__sub_82712F28(ctx, base);
}
#endif
