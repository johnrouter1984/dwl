# Installing dwl on Arch Linux

dwl 0.9 with Hyprland-style keybindings, a bar with the date and time, a wallpaper
and sound. Follow the steps in order, then read [Using it](#using-it).

Everything comes from Arch's official repositories. Nothing from the AUR is
needed.

## 1. Install Arch

Boot the Arch ISO and run `archinstall`. In its menu:

- **Profile:** choose `Minimal`.
- **Network configuration:** choose NetworkManager.
- **Authentication:** add a user account and make it a superuser (sudo).
- **Timezone:** choose yours, so the clock is right.

Reboot, remove the USB stick, log in as **your user**, and check that you're
online with `ping -c 3 archlinux.org`. For Wi-Fi, run `nmtui` first.

If you installed Arch by hand and have no user yet, log in as `root` and run
this. Replace `YOURNAME`:

```sh
pacman -S --needed sudo
useradd -m -G wheel YOURNAME
passwd YOURNAME
echo '%wheel ALL=(ALL:ALL) ALL' > /etc/sudoers.d/10-wheel
chmod 440 /etc/sudoers.d/10-wheel
```

Then log out, and log in as that user.

## 2. Install the packages

```sh
sudo pacman -Syu --needed base-devel git github-cli \
    wlroots0.20 wayland-protocols fcft tllist \
    foot wmenu swaybg ttf-dejavu mesa polkit \
    pipewire wireplumber pipewire-pulse brightnessctl playerctl \
    xorg-xwayland
sudo usermod -aG video,input "$(whoami)"
sudo reboot
```

If pacman asks you to choose between packages, press Enter for the default.

| Packages | What they're for |
|---|---|
| `base-devel` `git` `github-cli` | Downloading and building dwl |
| `wlroots0.20` `wayland-protocols` | dwl itself |
| `fcft` `tllist` `ttf-dejavu` | The bar and its font |
| `foot` `wmenu` `swaybg` | Terminal, app launcher, wallpaper |
| `mesa` `polkit` | Graphics, and access to the screen and keyboard |
| `pipewire` `wireplumber` `pipewire-pulse` | Sound |
| `brightnessctl` `playerctl` | Brightness and media keys |
| `xorg-xwayland` | X11 programs such as Steam |

## 3. Build dwl

The repo is private, so sign in to GitHub:

```sh
gh auth login -h github.com -p https -w
```

It shows a code. Open <https://github.com/login/device> on your phone or
another computer and enter it there. Then:

```sh
gh repo clone johnrouter1984/dwl
cd dwl
make
sudo make install
```

## 4. Choose a wallpaper

Copy a JPG or PNG to `~/wallpaper.jpg` (that name works for a PNG too):

```sh
cp /path/to/picture.jpg ~/wallpaper.jpg
```

For the Gallant font, also do [Install the Gallant font](#install-the-gallant-font)
before you start dwl.

## 5. Start it

From the text console, as your user:

```sh
start-dwl
```

## 6. Start dwl when you log in

Check that `start-dwl` works by hand first. Then run this once, as your user.
You still log in on the text console, and dwl starts right after:

```sh
cat >> ~/.bash_profile <<'END'

# start dwl when logging in on the first console
if [ "$(tty)" = /dev/tty1 ] && [ -z "$WAYLAND_DISPLAY" ]; then
	start-dwl
fi
END
```

From then on, type your username and password as usual and dwl opens. Super+M
takes you back to the text console. If dwl ever fails to start, press
Ctrl+Alt+F2 to log in without it.

# Using it

You'll see your wallpaper with a bar along the top. If the background is black,
there's no image at `~/Pictures/wallpaper.jpg` or `~/wallpaper.jpg`. If both
exist, the one in `Pictures` is used.

- **Super+Q** opens a terminal (Super+Shift+Enter does too)
- **Super+A** opens the app launcher
- **Super+C** closes a window
- **Super+D** opens Thunar, **Super+B** Firefox and **Super+S** Steam, if they're
  installed
- **Super+Shift+S** sends a window to the hidden workspace (`S` in the bar), and
  **Super+Ctrl+S** shows or hides that workspace
- **Super+I** moves a window to the left half, and **Super+Shift+I** to the right
- **Super+drag** moves a window to another spot in the tiling. Drop it on a half
  of the screen to share that half with the window there
- **Super+right-click drag** resizes a window. Tiled windows stay tiled, and the
  ones beside them make room
- **Super+Shift+F** makes a window fullscreen. The mouse stays inside fullscreen
  games: hold Super to move it to another monitor
- **Super+V** makes a window float, or tiles it again
- **Super+M** quits dwl straight away

New windows open on the focused monitor, below the focused window. Two windows are
always side by side: the second one opens on the side the mouse is on, or on the
left if the mouse is on another monitor.

All the keybindings are in `config.h`, along with the colours, text size and gaps
(`gapsin` between windows, `gapsout` at the screen edges, `0` for none).

The launcher's colours are set separately, in `menucmd`. If you change the bar's
colours, change those to match.

X11 programs such as Steam need Xwayland (`sudo pacman -S xorg-xwayland`).
If dwl was built without support for it, rebuild it with the commands in
[Changing or updating it](#changing-or-updating-it).

**Super+E** opens Dolphin, which isn't installed by default:
`sudo pacman -S dolphin`.

## Install the Gallant font

Gallant is the font from old Sun workstations. Run this once, as your
user:

```sh
git clone https://github.com/NanoBillion/gallant ~/gallant
git -C ~/gallant checkout -q 50bf945f0c9a7d863419c3388e7d595ff9b16b6b
mkdir -p ~/.local/share/fonts
cp ~/gallant/gallant.ttf ~/.local/share/fonts/
fc-cache -f
```

`fc-match "Gallant Raster Term"` should now print `gallant.ttf`.

**dwl** is already set to use it, in `config.h`. Quit dwl and start it again to
see it in the bar and the launcher (Super+A). Until the font is installed, they
use the normal one:

```c
static const char *fonts[]                 = {"Gallant Raster Term,monospace:pixelsize=22"};
static const char *menucmd[] = { "wmenu-run", "-f", "Gallant Raster Term,monospace 16.5",
```

**foot** needs this, once. New terminals then use it:

```sh
mkdir -p ~/.config/foot
printf '\n[main]\nfont=Gallant Raster Term:pixelsize=22\n' >> ~/.config/foot/foot.ini
```

Gallant is drawn on a grid 22 pixels high, so it's sharpest at `pixelsize=22` or
`44`. The launcher's size is the number at the end of its font, in points: `16.5`
is the same size as `pixelsize=22`.

To go back to the normal font, use `monospace:size=12` for the bar and foot, and
`monospace 12` for the launcher.

## Several monitors

Resolution, refresh rate and order go in `~/.config/dwl/monitors`, which belongs to
one computer and isn't part of this repo. It needs `wlr-randr`
(`sudo pacman -S wlr-randr`).

This is for 1920x1080 at 240 Hz on DP-1, with 1920x1080 at 144 Hz on DP-2 to its
right:

```sh
mkdir -p ~/.config/dwl
cat > ~/.config/dwl/monitors <<'END'
# Finds the exact mode a monitor offers that is closest to a size and refresh rate
mode() {
	wlr-randr | awk -v out="$1" -v size="$2" -v rate="$3" '
		/^[^ ]/ { on = ($1 == out) }
		on && $1 == size {
			d = $3 - rate; if (d < 0) d = -d
			if (best == "" || d < min) { min = d; best = $1 "@" $3 "Hz" }
		}
		END { print best }'
}

# DP-1 on the left, DP-2 on the right
wlr-randr --output DP-1 --mode "$(mode DP-1 1920x1080 240)" --pos 0,0
wlr-randr --output DP-2 --mode "$(mode DP-2 1920x1080 144)" --pos 1920,0
END
```

dwl reads it each time it starts. To apply changes straight away, run
`sh ~/.config/dwl/monitors` inside dwl. `wlr-randr` lists your monitors and what
they support.

- **Order:** `--pos` is where a monitor's top-left corner goes, as `across,down`.
  To put DP-2 on the left, give DP-2 `0,0` and DP-1 `1920,0`.
- **Super+,** and **Super+.** move to the monitor on the left or right. Add
  **Shift** to take the window with you.

## Changing or updating it

After editing `config.h` or `start-dwl` (the clock and wallpaper), run this in
the `dwl` folder. To get the newest version from GitHub, run `git pull` first:

```sh
make clean
make && sudo make install
```

Then quit dwl and start it again.

## If the clock is wrong

Set your time zone with `sudo timedatectl set-timezone Region/City`, such as
`Europe/London`, then restart dwl. `timedatectl list-timezones` shows them all.

## If it doesn't start

- **`XDG_RUNTIME_DIR must be set`**: log in as your user on the text console,
  not with `su`.
- **`wlroots-0.20` or `tllist` not found when building**: a package is missing,
  so do [Install the packages](#2-install-the-packages) again.
- **`Device or resource busy` and `Found 0 GPUs`**: something else is using the
  graphics card, such as another desktop that's still running. Log out of it, or
  reboot, then try again.
- **No usable graphics (some virtual machines)**: try
  `WLR_RENDERER=pixman start-dwl`.
