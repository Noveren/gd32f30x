
const std = @import("std");

pub const Options = struct {
    optimize: ?std.builtin.OptimizeMode = null,
    target: ?std.Build.ResolvedTarget = null,
    device: ?Device,                        // gd32f30x.h
    // use_fpu: ?bool = null,                  // gd32f30x.h, core_cm4.h
    use_stdperiph_driver: ?bool = null,     // gd32f30x.h
    hxtal_value: ?u32 = null,               // gd32f30x.h
    system_clock: ?SystemClock = null,      // system_gd32f30x.c

    const Device = enum { HD, XD, CL, };
    const SystemClock = enum {
        irc8m, irc8m_48m, irc8m_72m, irc8m_108m, irc8m_120m,
        hxtal, hxtal_48m, hxtal_108m, hxtal_120m,
    };

    pub fn addCMacro(self: Options, b: *std.Build, m: *std.Build.Module) void {
        if (self.device) |device| {
            const macro = switch (device) {
                .HD => "GD32F30X_HD",
                .XD => "GD32F30X_XD",
                .CL => "GD32F30X_CL",
            };
            m.addCMacro(macro, "1");
        }
        // if (self.use_fpu) |use_fpu| {
        //     if (use_fpu) {
        //         m.addCMacro("__FPU_PRESENT", "1");
        //         // __GNUC__ __VFP_FP__ !__SOFTFP__
        //         // core_cm4.h
        //     }
        // }
        if (self.use_stdperiph_driver) |use_stdperiph_driver| {
            if (use_stdperiph_driver) {
                m.addCMacro("USE_STDPERIPH_DRIVER", "1");
            }
        }
        if (self.hxtal_value) |hxtal_value| {
            std.debug.assert((4_000_000 <= hxtal_value) and (hxtal_value <= 32_000_000));
            m.addCMacro("HXTAL_VALUE", b.fmt("{d}", .{ hxtal_value }));
        }
        // HXTAL_STARTUP_TIMEOUT 0xFFFF
        // IRC48M_VALUE 48_000_000
        // IRC8M_VALUE 8_000_000 
        // IRC8M_STARTUP_TIMEOUT 0x0500
        // IRC40K_VALUE 40_000
        // LXTAL_VALUE 32_768
        // __MPU_PRESENT 1
        // __NVIC_PRIO_BITS 4
    }

    fn setup(b: *std.Build, m: *std.Build.Module) Options {
        const options = Options {
            .device = b.option(Device,
                "device", "Select the target GD32F30x device in gd32f30x.h."
            ),
            // .use_fpu = b.option(bool,
            //     "use_fpu", "Use FPU."
            // ),
            .use_stdperiph_driver = b.option(bool,
                "use_stdperiph_driver", "Use stdandard peripheral driver."
            ),
            .hxtal_value = b.option(u32,
                "hxtal_value", "Value of the external oscillator from 4M to 32M in Hz."
            ),
            .system_clock = b.option(SystemClock,
                "system_clock", "Select system"
            ),
        };
        options.addCMacro(b, m);
        return options;
    }
};

pub fn build(b: *std.Build) void {
    const optimize = b.standardOptimizeOption(.{});
    const target = b.standardTargetOptions(.{});
    if (checkTargetInvalid(&target)) {
        @panic("Unsupport target");
    }

    const mod_gd32f30x = b.createModule(.{
        .target = target,
        .optimize = optimize,
        .sanitize_c = .off,
        .single_threaded = true,
        .error_tracing = false,
        .stack_check = false,
        .stack_protector = false,
    });
    const lib_gd32f30x = b.addLibrary(.{
        .name = "gd32f30x",
        .root_module = mod_gd32f30x,
        .linkage = .static,
    });
    const options = Options.setup(b, mod_gd32f30x);

    mod_gd32f30x.addIncludePath(b.path("cmsis"));
    lib_gd32f30x.installHeadersDirectory(b.path("cmsis"), "", .{ });
    // 已手动添加 gd32f30x_libopt.h
    mod_gd32f30x.addIncludePath(b.path("cmsis/GD/GD32F30x/Include"));
    lib_gd32f30x.installHeadersDirectory(b.path("cmsis/GD/GD32F30x/Include"), "", .{ });

    if (options.use_stdperiph_driver) |v| {
        if (v) {
            const system_clock_flag: []const u8 = if (options.system_clock) |system_clock| switch (system_clock) {
                .irc8m => "-D__SYSTEM_CLOCK_IRC8M=(uint32_t)(__IRC8M)",
                .irc8m_48m => "-D__SYSTEM_CLOCK_48M_PLL_IRC8M=(uint32_t)(48000000)",
                .irc8m_72m => "-D__SYSTEM_CLOCK_72M_PLL_IRC8M=(uint32_t)(72000000)",
                .irc8m_108m => "-D__SYSTEM_CLOCK_108M_PLL_IRC8M=(uint32_t)(108000000)",
                .irc8m_120m => "-D__SYSTEM_CLOCK_120M_PLL_IRC8M=(uint32_t)(120000000)",
                .hxtal => "-D__SYSTEM_CLOCK_HXTAL=(uint32_t)(__HXTAL)",
                .hxtal_48m => "-D__SYSTEM_CLOCK_48M_PLL_HXTAL=(uint32_t)(48000000)",
                .hxtal_108m => "-D__SYSTEM_CLOCK_108M_PLL_HXTAL=(uint32_t)(108000000)",
                .hxtal_120m => "-D__SYSTEM_CLOCK_120M_PLL_HXTAL=(uint32_t)(120000000)",
            } else "-D__SYSTEM_CLOCK_UNDEFINED";

            mod_gd32f30x.addCSourceFile(.{
                .flags = &.{ system_clock_flag },
                .file = b.path("cmsis/GD/GD32F30x/Source/system_gd32f30x.c"),
            });
            mod_gd32f30x.addIncludePath(b.path("std/Include"));
            lib_gd32f30x.installHeadersDirectory(b.path("std/Include"), "", .{ });
            mod_gd32f30x.addCSourceFiles(.{
                .root = b.path("std/Source"),
                .flags = &.{},
                .files = &.{
                    "gd32f30x_dma.c",
                    "gd32f30x_exti.c",
                    "gd32f30x_fmc.c",
                    "gd32f30x_fwdgt.c",
                    "gd32f30x_gpio.c",
                    "gd32f30x_i2c.c",
                    "gd32f30x_misc.c",
                    "gd32f30x_rcu.c",
                    "gd32f30x_spi.c",
                    "gd32f30x_timer.c",
                    "gd32f30x_usart.c",
                },
            });
        }
    }
    b.installArtifact(lib_gd32f30x);

    const mod_gd32f30x_it = b.createModule(.{
        .target = target,
        .optimize = optimize,
        .sanitize_c = .off,
        .single_threaded = true,
        .error_tracing = false,
        .stack_check = false,
        .stack_protector = false,
    });
    options.addCMacro(b, mod_gd32f30x_it);
    mod_gd32f30x_it.addCSourceFile(.{
        .flags = &.{},
        .file = b.path("it_vector_table.c"),
    });
    const lib_gd32f30x_it = b.addLibrary(.{
        .name = "gd32f30x_it",
        .root_module = mod_gd32f30x_it,
        .linkage = .static,
    });
    b.installArtifact(lib_gd32f30x_it);
}

fn checkTargetInvalid(target: *const std.Build.ResolvedTarget) bool {
    var valid = true;
    valid = valid and target.result.cpu.arch.isThumb();
    valid = valid and switch (target.result.os.tag) { .freestanding => true, else => false};
    valid = valid and switch (target.result.abi) { .eabihf => true, else => false};
    valid = valid and std.mem.eql(u8, target.result.cpu.model.name, "cortex_m4");
    return !valid;
}