# DWM Configuration (i3-style Keybindings)

This configuration maps [i3](https://i3wm.org/) keybindings to [DWM](https://dwm.suckless.org/) (Dynamic Window Manager) using only DWM's built-in features — no patches required.

## Setup

### Prerequisites

- **DWM** — installed from source (`git://git.suckless.org/dwm`)
- **dmenu** — application launcher (used by `$mod+d`)
- **alacritty** — terminal emulator (change `termcmd` in `config.h` if using a different one)

### Optional dependencies (for media/monitor keys)

| Tool | Purpose |
|---|---|
| `maim` | Screenshots |
| `pactl` (pulseaudio-utils) | Volume control |
| `brightnessctl` | Brightness control |
| `i3lock` | Screen locker |
| `xrandr` | Dual monitor setup |

### Installation

1. Clone the DWM source:
   ```sh
   git clone git://git.suckless.org/dwm
   cd dwm
   ```

2. Copy this configuration into the DWM source directory:
   ```sh
   cp ~/.config/dwm/config.h /path/to/dwm/
   ```

3. Build and install:
   ```sh
   sudo make clean install
   ```

4. Add DWM to your display manager or `~/.xinitrc`:
   ```sh
   echo "exec dwm" >> ~/.xinitrc
   ```

---

## Keybindings Reference

### Modifier Key

- **`$mod`** = Super (Windows) key — same as `Mod4` in i3 config

### Application Launchers

| Keybinding | Action | DWM Function |
|---|---|---|
| `$mod + Return` | Launch Alacritty terminal | `spawn` |
| `$mod + d` | Launch dmenu (app launcher) | `spawn` |

### Window Focus

| Keybinding | Action | DWM Function |
|---|---|---|
| `$mod + j` | Focus next window in stack | `focusstack +1` |
| `$mod + k` | Focus previous window in stack | `focusstack -1` |

> **Note:** DWM does **not** support directional focus (left/down/up/right) natively. It uses a stack-based focus model where `j`/`k` cycle forward/backward through windows.

### Window Management

| Keybinding | Action | DWM Function |
|---|---|---|
| `$mod + Shift + q` | Kill focused window | `killclient` |
| `$mod + v` | Swap focused window with master | `zoom` |
| `$mod + f` | Toggle monocle (fullscreen-like) layout | `setlayout` |
| `$mod + Shift + space` | Toggle floating mode | `togglefloating` |
| `$mod + space` | Cycle through layouts | `setlayout` |

> **Note:** DWM doesn't have directional window movement (`move left/right/up/down`). Use `$mod + Left-click` to drag windows and `$mod + Right-click` to resize them.

### Layout Switching

| Keybinding | Action | DWM Equivalent |
|---|---|---|
| `$mod + s` | Stacking layout → Tile layout | `setlayout` |
| `$mod + w` | Tabbed layout → Monocle layout | `setlayout` |
| `$mod + e` | Toggle split → Floating layout | `setlayout` |

DWM ships with 3 built-in layouts:
| Symbol | Name | Description |
|---|---|---|
| `[]=` | Tile | Master area on left, stack on right |
| `><>` | Floating | Windows float freely |
| `[M]` | Monocle | All windows maximized (tab-like) |

### Master Area Controls

| Keybinding | Action | DWM Function |
|---|---|---|
| `$mod + h` | Decrease master area width | `setmfact -0.05` |
| `$mod + l` | Increase master area width | `setmfact +0.05` |
| `$mod + i` | Increase number of master windows | `incnmaster +1` |
| `$mod + u` | Decrease number of master windows | `incnmaster -1` |

### Workspaces (Tags)

DWM uses **tags** instead of workspaces. Tags are numbered **1 through 9**.

| Keybinding | Action |
|---|---|
| `$mod + 1..9` | View tag (workspace) 1-9 |
| `$mod + Shift + 1..9` | Move focused window to tag 1-9 |
| `$mod + 0` | View all tags |
| `$mod + Shift + 0` | Move focused window to all tags |
| `$mod + Ctrl + 1..9` | Toggle tag visibility |
| `$mod + Ctrl + Shift + 1..9` | Toggle tag for focused window |

> **Note:** DWM supports only **9 tags** by default (vs. i3's 10 workspaces). `$mod+0` shows all tags.

### Bar

| Keybinding | Action |
|---|---|
| `$mod + b` | Toggle the status bar on/off |

### Multi-Monitor

| Keybinding | Action |
|---|---|
| `$mod + ,` (comma) | Focus previous monitor |
| `$mod + .` (period) | Focus next monitor |
| `$mod + Shift + ,` | Move window to previous monitor |
| `$mod + Shift + .` | Move window to next monitor |
| `$mod + m` | Enable dual monitor (eDP1 + HDMI1) |
| `$mod + Shift + m` | Single monitor (eDP1 only) |

### Media & Brightness Keys

| Keybinding | Action |
|---|---|
| `F1` | Toggle mute/unmute audio |
| `F2` | Decrease volume (-5%) |
| `F3` | Increase volume (+5%) |
| `F4` | Toggle mute/unmute microphone |
| `F11` | Decrease brightness (-10%) |
| `F12` | Increase brightness (+10%) |

### Screenshots

| Keybinding | Action |
|---|---|
| `Print` | Full screenshot |
| `$mod + Print` | Partial screenshot (select area) |

### System

| Keybinding | Action |
|---|---|
| `$mod + Shift + l` | Lock screen (i3lock) |
| `$mod + Shift + e` | Quit DWM |
| `$mod + Shift + r` | Restart DWM |

---

## Mouse Bindings

| Modifier | Button | Action |
|---|---|---|
| `$mod` + Left-click | Button1 | Move window |
| `$mod` + Middle-click | Button2 | Toggle floating |
| `$mod` + Right-click | Button3 | Resize window |

---

## Unmapped i3 Features

These i3 features have **no native DWM equivalent** and were omitted:

| i3 Binding | Feature | Reason |
|---|---|---|
| `$mod + a` | Focus parent | DWM has no parent/child container model |
| `$mod + ;` | Focus right | DWM has no directional focus |
| `$mod + Shift + j/k/;` | Move window directionally | DWM has no directional movement |
| `$mod + r` | Resize mode | DWM uses mouse resizing (`$mod + Right-click`) |
| `$mod + Ctrl + l/h` | Workspace next/prev | Not available without patches |
| `$mod + Shift + c` | Reload config | DWM config is compiled; requires rebuild |

---

## Customization

To modify bindings, edit `config.h` and rebuild:

```sh
sudo make clean install
```

The most common changes:
- **Change terminal**: edit `termcmd[] = { "alacritty", NULL }`
- **Change modifier key**: edit `#define MODKEY Mod4Mask` (Mod1Mask = Alt, Mod4Mask = Super)
- **Change layouts**: modify the `layouts[]` array (order determines `$mod + space` cycle)

# dwm
