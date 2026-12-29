# soyboomer

![Two pointing Soyjaks line up with the people in the original Beyond Fried Chicken photo. A spotlight reveals the resemblance.](demo.gif)

I wanted to point at things with Soyjaks during presentations.

I first saw [boomer](https://github.com/tsoding/boomer) on Tsoding’s streams. It lets you freeze your desktop, zoom in and shine a flashlight on whatever you’re talking about. Pretty handy for presentations.

I couldn’t get it to work on my machine, so I found [wayland-boomer](https://github.com/lsck0/wayland-boomer), which did.

After using it for a while, I thought it would be funny if I could replace the flashlight with the two pointing Soyjaks. So I vibe coded it (an LLM/AI wrote the code for me).

You can actually use any transparent PNG you like. I have yet to find a second use for this feature.

## Saw this in a presentation?

Hi! This is the thing I was using.

I use Arch Linux with Niri. If you have no idea what that means, you can give this page to an AI agent and ask it to make it work on your machine or find alternatives.

I made this for myself. It works on my machine and comes with absolutely no warranty. Because it is vibe coded, I understand roughly how grim and Niri fit together, but I’m still figuring out what happens under the hood. Maybe one day I’ll try writing my changes by hand as a learning exercise.

## Try it

I’m on x86-64 Arch Linux. The repo includes a precompiled copy of raylib for x86-64, just like upstream. From the project directory, run

```sh
sudo pacman -S --needed base-devel glfw grim
make
make install
```

`make install` creates a symlink in `~/.local/bin/`, so don't move or delete the project directory after installation. Make sure `~/.local/bin/` is in your `PATH`. To uninstall, run `make uninstall`.

To freeze your desktop, pipe a screenshot into soyboomer.

```sh
grim -t ppm - | soyboomer
```

Scroll to zoom, press **f** for the flashlight and **q** to get back to your desktop. You can also open an image in a resizable window.

```sh
soyboomer < picture.png
```

## Bring your own Soyjaks

No Soyjaks are included. Put a transparent PNG in your overlay folder, then press **g** in soyboomer.

```sh
dir="${XDG_CONFIG_HOME:-$HOME/.config}/soyboomer/overlays"
mkdir -p "$dir"
cp soyjaks.png "$dir/"
```

By default, the center of the image follows your cursor. If your Soyjaks are pointing at the wrong thing, tell them where to aim.

```sh
echo '0.45 0.22' > "$dir/soyjaks.png.anchor"
```

That puts the cursor 45% of the way across the image from the left and 22% down from the top. Press **Shift+g** to rescan the folder and show the next PNG. If you only have one, it reloads that one.

## Controls

| Key | What happens |
| --- | --- |
| G | Summon or dismiss the Soyjaks |
| Shift + G | Cycle through your PNGs |
| H | Hide or show the cursor |
| F | Toggle the flashlight. Yes, you can use both. |
| Ctrl + scroll | Resize the overlay. Hide it first to resize the flashlight. |
| Scroll | Zoom |
| Left-drag | Pan |
| Right-drag | Draw |
| M | Mirror the image |
| S | Copy a screenshot to the clipboard (requires `wl-copy` from `wl-clipboard`) |
| Ctrl + S | Save a screenshot to a file |
| 0 | Reset everything |
| Q or Esc | Quit |

## My Niri setup

I use **Mod+z** to capture the focused monitor. This little script asks Niri which monitor I’m on and uses Python 3 to read its name and scale. Save it as `~/.local/bin/launch-soyboomer`.

```bash
#!/usr/bin/env bash
set -euo pipefail

read -r output scale < <(niri msg -j focused-output | python3 -c '
import json, sys
output = json.load(sys.stdin)
if not output or not output.get("logical"):
    sys.exit("No active Niri output")
print(output["name"], output["logical"]["scale"])
')

grim -o "$output" -t ppm - | "$HOME/.local/bin/soyboomer" --monitor-scaling "$scale"
```

Make the launcher executable.

```sh
chmod +x ~/.local/bin/launch-soyboomer
```

Put this rule at the top level of your Niri config so the screenshot floats over the desktop.

```kdl
window-rule {
    match title=r#"^soyboomer( - image viewer)?$"#
    open-floating true
    border { off; }
}
```

Add this line inside your existing `binds` block. If `~/.local/bin` isn't in Niri's `PATH`, use the launcher's full absolute path in place of `launch-soyboomer`.

```kdl
Mod+Z hotkey-overlay-title="soyboomer" { spawn "launch-soyboomer"; }
```

## Credits

Thanks to [Tsoding](https://github.com/tsoding/boomer) for the original boomer and [Luca Sandrock](https://github.com/lsck0/wayland-boomer) for the Wayland port. I started from [commit 342c6a7](https://github.com/lsck0/wayland-boomer/commit/342c6a7). The original MIT license is in `LICENSE.md`.
