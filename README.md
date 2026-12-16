# KlipPick

给 KDE Plasma 6 用的全局快捷键小工具：

- **F1**：框选屏幕区域截图，完成后自动复制到剪贴板
- **Ctrl+`**（Tab 上方反引号键）：在鼠标位置弹出剪贴板历史

分别对标 Snipaste 的快速截图和 Ditto 的剪贴板历史。不引入新的截图或剪贴板软件，直接组合 KDE 自带的 **Spectacle** 和 **Klipper**。

## 功能特性

- F1 调用 Spectacle 区域截图，后台完成、无预览窗，截图自动进剪贴板
- Ctrl+` 弹出 Klipper 剪贴板历史，选择条目后按 Ctrl+V 粘贴
- 安装时自动把 Klipper 历史条数从 20 调到 200，开启图片历史，并跨登录保留
- 两个热键通过 KGlobalAccel 注册，可在「系统设置 → 键盘 → 快捷键」中修改
- 登录 Plasma 后自动启动，单实例常驻
- 另提供 `--screenshot` / `--clipboard` 命令行触发方式

## 环境要求

- KDE Plasma 6（开发与测试环境：Arch Linux + KDE Plasma 6.8，Wayland；X11 理论可用但未测试）
- KDE 组件：`spectacle`、Klipper（`plasma-workspace` 内置）
- 从源码构建需要：Qt 6（Core / Gui / Widgets / DBus）、KF6 GlobalAccel 开发头文件、g++、pkg-config

Arch Linux 安装构建与运行依赖：

```bash
sudo pacman -S --needed base-devel qt6-base qt6-tools kglobalaccel kconfig spectacle plasma-workspace
```

其他发行版请安装等价的 Qt6 与 KF6 GlobalAccel 开发包。

## 安装

源码包：

```bash
tar xf klipick-1.0.0.tar.gz
cd klipick-1.0.0
./install.sh
```

预编译包（x86_64）：

```bash
tar xf klipick-1.0.0-linux-x86_64.tar.gz
cd klipick-1.0.0-linux-x86_64
./install.sh
```

`install.sh` 会：

1. 把 `klipick` 安装到 `~/.local/bin/`（源码包中尚未编译时会自动执行 `build.sh`）
2. 写入 `~/.config/autostart/klipick.desktop`，登录 Plasma 后自动启动
3. 修改 `~/.config/klipperrc`：`MaxClipItems=200`、`SaveImages=true`、`KeepClipboardContents=true`，并让 Klipper 重新加载配置
4. 重启当前会话中的辅助进程，使热键立即生效

安装后无需重新登录，直接按 F1 / Ctrl+` 即可使用。

## 使用

| 快捷键 | 行为 |
| --- | --- |
| **F1** | 进入区域选择；松开鼠标后截图复制到剪贴板 |
| **Ctrl+`** | 在鼠标位置打开剪贴板历史；选择条目后按 Ctrl+V 粘贴 |

- 修改快捷键：系统设置 → 键盘 → 快捷键 → **KlipPick**
- Klipper 原有的 `Meta+V` 仍然可用，未被改动
- 命令行：

```bash
klipick --help        # 查看帮助
klipick --version     # 版本号
klipick --screenshot  # 立即开始一次区域截图
klipick --clipboard   # 立即弹出剪贴板历史
```

## 工作原理

- 常驻进程 `klipick` 是一个无窗口 Qt 程序，通过 KF6 的 `KGlobalAccel` 注册两个全局动作：`ScreenshotRegion`（默认 F1）和 `ClipboardHistory`（默认 Ctrl+`）。
- 触发截图时，辅助进程自身以 `QT_QPA_PLATFORM=offscreen` 运行，但给 `spectacle` 子进程恢复真实 Wayland/X11 会话环境，然后执行 `spectacle -r -b -c`（区域、后台、复制到剪贴板）。
- 触发剪贴板时，通过会话 D-Bus 调用 `org.kde.klipper` 的 `showKlipperPopupMenu()`，即 Klipper 自带的「在鼠标位置显示剪贴板项目」入口。
- 用会话总线服务名 `org.klipick.Instance` 保证单实例。

## 安装位置与配置

| 路径 | 说明 |
| --- | --- |
| `~/.local/bin/klipick` | 可执行文件 |
| `~/.config/autostart/klipick.desktop` | 登录自启项 |
| `~/.config/klipperrc` | Klipper 历史设置（本工具会修改其中 3 项） |
| `~/.config/kglobalshortcutsrc` | `[klipick]` 段保存快捷键 |

## 卸载

```bash
./uninstall.sh
```

或手动：

```bash
pkill -x klipick
rm -f ~/.config/autostart/klipick.desktop ~/.local/bin/klipick
kwriteconfig6 --file kglobalshortcutsrc --group klipick --key ScreenshotRegion --delete
kwriteconfig6 --file kglobalshortcutsrc --group klipick --key ClipboardHistory --delete
```

Klipper 的容量/图片保存设置不会自动还原，如需还原请编辑 `~/.config/klipperrc`。

## 已知限制

- 只复刻了「框选 → 复制」和「剪贴板历史弹窗」，没有 Snipaste 的贴图钉住、标注、马赛克等功能。
- 剪贴板历史由 Klipper 提供，选中条目后需再按一次 Ctrl+V，不会自动粘贴。
- 只支持 KDE Plasma（依赖 KGlobalAccel 与 Klipper 的 D-Bus 接口），GNOME 等其他桌面不适用。
- 仅在 KDE Plasma 6.8 + Wayland 上测试通过；其他版本或会话类型如遇问题欢迎反馈。

## 许可证

[MIT](LICENSE)
