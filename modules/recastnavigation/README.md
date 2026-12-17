# Recast & Detour

[Recast Navigation 1.6.0](../../upstreams/recastnavigation/upstream.toml) 通过 [`compat.recastnavigation`](../../mcpp/index/pkgs/compat/recastnavigation.lua) 编译。Recast 用场景三角形生成导航网格，Detour 在网格上寻路。

## 接入

假设应用目录与本仓库并列，在应用的 `mcpp.toml` 里加入以下配置。

```toml
[dependencies]
mcpplibs.mwrap = { path = "../mwrap", features = ["recastnavigation"] }

[indices]
compat = { path = "../mwrap/mcpp/index" }
```

`import mcpplibs.mwrap.recastnavigation;` 会导出已启用的组件。下面的程序计算一块 20 米 × 10 米的地面需要多少个网格单元。

```cpp
import std;
import mcpplibs.mwrap.recastnavigation;

int main() {
    const float low[] = {0, 0, 0}, high[] = {20, 2, 10};
    int width, depth;
    rcCalcGridSize(low, high, 0.5f, &width, &depth);
    std::println("{} × {}", width, depth);  // 40 × 20
}
```

[绕墙示例](../../templates/recastnavigation/src/main.cpp.in) 展示了从生成网格到查询拐点的完整流程。在仓库根目录运行 `python3 tools/test_template.py recastnavigation` 即可查看路径。

## 按需开启组件

| `features` 中的名称 | 可单独导入的模块 | 用途 |
| --- | --- | --- |
| `recastnavigation` | `mcpplibs.mwrap.recastnavigation.core` | Recast 建网格，Detour 加载网格、查询路径 |
| `recastnavigation-crowd` | `mcpplibs.mwrap.recastnavigation.crowd` | 群体移动与局部避障 |
| `recastnavigation-tilecache` | `mcpplibs.mwrap.recastnavigation.tilecache` | 缓存网格瓦片，更新动态障碍 |
| `recastnavigation-debug-utils` | `mcpplibs.mwrap.recastnavigation.debug_utils` | 绘制调试图形，读写网格数据 |

所有可选组件都会启用基础模块。调试绘制还会启用瓦片缓存。例如，`features = ["recastnavigation-crowd", "recastnavigation-debug-utils"]` 会启用表中的全部组件。

## 接口与常量

- 类型和函数沿用上游名称，如 `rcConfig`、`dtNavMeshQuery` 和 `dtCreateNavMeshData`。
- 头文件中的 `static const` 常量在 `mcpplibs::mwrap::recastnavigation` 下使用，如 `RC_WALKABLE_AREA` 和 `DT_SUCCESS`。
- `mcpplibs::mwrap::recastnavigation::macros` 提供 `RC_SIZE_MAX`、`RECASTNAV_VERSION` 和含 4 个整数的 `RECASTNAV_VERSION_NUM`。基础模块会导出 `mcpplibs.mwrap.recastnavigation.macros`。
- 使用 `rcAssert`、`dtAssert`、`rcLikely` 或 `rcUnlikely` 时，先写 `#include <mwrap/recastnavigation/macros.hpp>`，再写所有 `import`。头文件定义的同名宏会优先展开，此时直接用 `RC_SIZE_MAX`。自定义断言回调仅在未定义 `NDEBUG` 时可用。
- 上游 1.6.0 在 `RecastDebugDraw.h` 声明了 `duDebugDrawHeightfieldLayersRegions`，源码缺少实现。绘制高度场各层可用 `duDebugDrawHeightfieldLayers`。

从独立包 `mcpplibs.mwrap.recastnavigation` 迁入时，请将依赖替换为上面的集合配置，同一程序只用一个提供方。这里采用上游 1.6.0 的数学函数和排序行为，跨平台同步时应考虑计算结果可能存在差异。
