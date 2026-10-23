# TOUHOU_GAME

C++17 / SDL2 东方风格弹幕游戏实验项目，包含玩家移动和射击、敌人波次、弹幕碰撞、Lua Boss 脚本及 ImGui 性能面板。

当前提供 **Windows x64 一键构建和发布**。依赖采用 CMake + vcpkg 清单管理，不需要手动复制第三方库。已移除 EasyX 代码和链接依赖；Linux、macOS 的完整构建与运行尚未验证。

## Windows 快速开始

安装：

- Visual Studio 2022 或 Build Tools 2022，勾选“使用 C++ 的桌面开发”，包含 MSVC v143 和 Windows SDK。
- CMake 3.30.1 或更高版本，加入 PATH（满足 vcpkg 工具要求，避免额外下载 CMake）。
- Git，加入 PATH。
- 首次构建需要能访问 GitHub、Lua 官网及依赖下载站点。

克隆项目后，在根目录执行：

```powershell
.\build.bat
```

也可以直接双击 build.bat。默认构建 Release，完成后运行：

```powershell
.\build\windows\bin\Release\start.bat
```

脚本自动下载固定版本 vcpkg、准备依赖并编译。首次需要编译依赖，耗时取决于网络和机器；再次执行会复用下载、构建结果和 vcpkg 二进制缓存。

调试版本：

```powershell
.\build.bat -Configuration Debug
```

PowerShell 入口等价于：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build.ps1
```

脚本使用项目内 .tools/vcpkg，不改变系统中已有的 vcpkg。即使从其他目录调用脚本，也会使用正确的项目路径。

## 一键打包与运行

```powershell
.\build.bat -Package
```

生成 dist/TOUHOU-0.1.0-x64-windows-static.zip。将 ZIP 完整解压后双击 start.bat。玩家无需安装 Visual Studio、CMake 或 vcpkg。

Windows 预设使用静态依赖和静态 MSVC 运行库；发布包包含 main.exe、必要图片、JSON、Lua 脚本、启动脚本以及第三方许可文件。不要只复制 exe，也不要直接在 ZIP 内启动。

| 操作 | 按键 |
| --- | --- |
| 移动 | 方向键 |
| 低速移动 | 左 Shift |
| 射击 | Z |
| 退出 | 关闭窗口 |

程序目前仍以工作目录读取资源，请使用 start.bat；Visual Studio 调试工作目录也已配置。窗口尺寸在 src/Core/Config.h 中设置，目前为 2500×1400，小屏幕可调小后重新编译。

## 依赖和版本管理

vcpkg.json 记录依赖清单，builtin-baseline 固定为：
b2cb0da531c2f1f740045bfe7c4dac59f0b2b69c（vcpkg 2024.11.16）。

选择此依赖基线是为了使用包含 SDL2 后端的 ImGui 配方，避免构建时自动升级依赖。工具版本另由 cmake/vcpkg-tool-revision.txt 固定为 vcpkg 2025.06.13（ef7dbf94b9198bc58f45951adcf1f041fcbc5ea0），避免旧下载工具引用已失效的 MSYS 包。两者分别锁定。

| 依赖 | 配置 |
| --- | --- |
| SDL2 | 2.30.9 |
| SDL2_image | 2.8.2，PNG 支持 |
| GLM | 1.0.1 |
| nlohmann-json | 由固定基线确定 |
| sol2 | 3.3.1 |
| ImGui | 1.91.0 docking，SDL2 + SDLRenderer2 后端 |
| Lua | 5.3.6，从源码静态构建 |

Lua 通过 cmake/ports/lua 的本地 vcpkg 配方固定在 5.3 系列，官方源码下载带 SHA512 校验；不再链接本机 lua53.lib。ImGui 由原来本机的 WIP 版本改为上述固定版本，保留 docking 功能。

本地配方只包含下载和构建规则，不包含 Lua 源码压缩包。应用源码不再引用 3rd_party，该目录已从当前版本的 Git 跟踪中移除；本机旧目录可留作备份，不影响新构建。旧提交中的第三方文件仍留在 Git 历史中。

提交时包含：

- 源码、CMakeLists.txt、CMakePresets.json。
- vcpkg.json、vcpkg-configuration.json、完整的 cmake/ 目录（包含工具版本锁定文件）。
- scripts/、build.bat、.github/workflows/。
- 运行所需资源，包括 6.png、7.png、8.png 和 scripts/boss_test.lua；这些曾被旧忽略规则屏蔽。

不要提交 .tools/、build/、dist/ 或 vcpkg_installed/。打包文件可上传到项目 Releases。

更新依赖时，修改基线和相关配方，重新验证 Release/Debug、Lua 脚本及发布包。脚本检测到本地 vcpkg 版本不匹配会停止；将 .tools/vcpkg 和 build/windows 移到项目外备份，再运行脚本重新创建，避免混用旧缓存。

## CMake / IDE

先运行一次构建脚本准备 vcpkg，此后可以在支持 CMake Presets 的 IDE 中选择 windows 预设，也可以执行：

```powershell
cmake --preset windows
cmake --build --preset windows-release --parallel
cpack --config build/windows/CPackConfig.cmake -C Release -B dist
```

windows-debug 用于 Debug 构建。当前打包流程只支持 Release 静态配置，不要将手工改成动态链接后的产物直接按上述方式分发。

.github/workflows/windows.yml 在 GitHub push、PR 或手动触发时构建并上传 Windows ZIP；需要仓库启用 Actions。该流程是编译和打包检查，不替代实际游戏运行测试。

## 目录

| 路径 | 内容 |
| --- | --- |
| src/ | 游戏代码 |
| resources/ | 图片、关卡 JSON、敌人配置、Lua 脚本 |
| cmake/ | 资源检查与 Lua 配方 |
| scripts/ | 一键构建和启动 |
| .tools/vcpkg/ | 自动下载的工具与依赖缓存，忽略提交 |
| build/windows/ | 构建产物及安装后的依赖，忽略提交 |
| dist/ | 发布包，忽略提交 |

新增运行素材时，同步更新 cmake/deployment.cmake 的检查列表、CMakeLists.txt 的安装规则和 Git 忽略规则。

## 常见问题

- **下载失败**：检查网络和代理设置；修复后重新运行，已完成的下载通常可复用。
- **找不到编译器 / Windows SDK**：在 Visual Studio Installer 中补装 C++ 桌面开发组件。
- **找不到 cmake 或 git**：加入 PATH 后重新打开终端。
- **提示缺少图片或脚本**：确认上述运行素材已提交并完整克隆。
- **更换工具链后构建异常**：先将 build/windows 移到项目外备份，再重新运行构建脚本。
- **脚本执行策略限制**：使用 build.bat，它仅对本次 PowerShell 进程设置执行策略。
- **日志出现编码警告**：部分原始源文件存在历史编码问题，不影响所有情况，但后续应统一为 UTF-8。

## 授权

仓库尚未声明统一的项目许可证。第三方库和游戏素材保留各自授权要求；发布包收录 vcpkg 安装的第三方 copyright 文件，公开分发前仍需核对素材授权与署名。
