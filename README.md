使用 Zig 作为包管理和构建系统，包装 GD32F30x_Firmware_Library_V3.0.1 标准库


```zig
const gd32f30x = @import("gd32f30x");

const options_gd32f30x = gd32f30x.Options {
    .optimize = optimize,
    .target = target,
    .device = .HD,
    .use_stdperiph_driver = true,
    .hxtal_value = 8_000_000,
    // 8MHz Debug 模式时，基于 systick 的延时不准 1s -> 3s
    .system_clock = .hxtal_108m,
};
const dep_gd32f30x = b.dependency("gd32f30x", options_gd32f30x);
const lib_gd32f30x = dep_gd32f30x.artifact("gd32f30x");
const lib_gd32f30x_it = dep_gd32f30x.artifact("gd32f30x_it");
```