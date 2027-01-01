# Installing dwl

dwl 0.9 with Hyprland-style keybindings, a bar with a clock, a wallpaper and
sound. Follow the part for your system, then read [Using it](#using-it):

- [Arch Linux](#arch-linux)
- [Fedora, switching from Hyprland](#fedora-switching-from-hyprland)
- [Alpine Linux](#alpine-linux)

# Arch Linux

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

# Fedora, switching from Hyprland

For Fedora **44 or 45** with Hyprland from the `lionheartp/Hyprland` COPR and
the SDDM login screen. `rpm -E %fedora` shows your version. Hyprland stays
installed until dwl works, so you can always go back.

## 1. Install the packages

```sh
sudo dnf upgrade --refresh
PKGS="gcc make git gh gawk wlroots-devel wayland-devel wayland-protocols-devel
libinput-devel libxkbcommon-devel fcft-devel tllist-devel pixman-devel libdrm-devel
foot wmenu swaybg wlr-randr dejavu-sans-mono-fonts mesa-dri-drivers polkit
pipewire wireplumber pipewire-pulseaudio brightnessctl playerctl"
sudo dnf install $(echo $PKGS)
sudo dnf mark user $(echo $PKGS)
```

The last line tells Fedora that you want these, so it doesn't clear them away
with Hyprland later.

## 2. Build dwl

The repo is private, so sign in to GitHub:

```sh
gh auth login -h github.com -p https -w
```

It shows a code. Open <https://github.com/login/device> and enter it there. Then:

```sh
gh repo clone johnrouter1984/dwl ~/dwl
cd ~/dwl
make
sudo make install
```

## 3. Wallpaper, font and monitors

- Put your wallpaper at `~/Pictures/wallpaper.jpg`.
- Do [Install the Gallant font](#install-the-gallant-font).
- Do [Several monitors](#several-monitors).

## 4. Try it

Log out of Hyprland, so you're at the SDDM login screen. Press **Ctrl+Alt+F3**,
log in there, and run:

```sh
start-dwl
```

Check that **Super+Q** opens a terminal, then press **Super+M** to quit. Don't go
on until this works.

## 5. Start dwl when you log in

Run this once, as your user. You log in on the text console, and dwl starts right
after. This is for zsh. If `echo $SHELL` says bash, use `~/.bash_profile` in place
of `~/.zprofile`:

```sh
cat >> ~/.zprofile <<'END'

# start dwl when logging in on the first console
if [ "$XDG_VTNR" = 1 ] && [ -z "$WAYLAND_DISPLAY" ]; then
	start-dwl
fi
END
```

## 6. Remove Hyprland and SDDM

Do this from that text console (**Ctrl+Alt+F3**), not from inside Hyprland. First
make sure the first console has a text login, and turn off SDDM:

```sh
systemctl is-enabled kmsconvt@tty1 || sudo systemctl enable getty@tty1
sudo systemctl disable sddm
sudo systemctl set-default multi-user.target
```

Then remove SDDM and everything that came from the COPR:

```sh
sudo dnf remove --no-autoremove sddm $(dnf repoquery --installed --qf '%{name} %{from_repo}\n' | grep lionheartp | cut -d' ' -f1)
sudo dnf copr remove lionheartp/Hyprland
sudo dnf install wayland-protocols-devel
```

The last line puts back a package dwl is built with, in case yours came from the
COPR.

**Keep `--no-autoremove`.** Without it, Fedora also removes your sound and other
things dwl needs. Read the list before you answer `y`: it should be Hyprland's
packages, SDDM, and anything else you got from the COPR, such as `kitty` or
`waybar`. To keep using one of those, install Fedora's own version afterwards.

```sh
sudo reboot
```

Log in at the text prompt and dwl starts. Your old Hyprland settings are still in
`~/.config/hypr`, and you can delete that folder when you no longer want them.

If you see no login prompt after the restart, press **Ctrl+Alt+F3** for one.

To get SDDM back, run `sudo dnf install sddm`, `sudo systemctl enable sddm` and
`sudo systemctl set-default graphical.target`.

# Alpine Linux

Needs Alpine **3.24 or newer**, for wlroots 0.20.

## 1. Install Alpine

Boot the Alpine ISO, log in as `root` and run `setup-alpine`. When it asks:

- **Setup a user?** Enter a username. Don't skip this.
- **Which disk(s)?** Pick your disk, then choose `sys`.

Reboot, remove the USB stick, and check that you're online with
`ping -c 3 alpinelinux.org`.

## 2. Set up the system (as root)

Log in as `root`. This turns on the community repository, udev, dbus and
elogind, which dwl needs to use your screen and keyboard:

```sh
setup-wayland-base
```

Install the programs:

```sh
apk add util-linux-login mesa-dri-gallium font-dejavu foot wmenu swaybg \
    pipewire wireplumber pipewire-pulse brightnessctl playerctl \
    build-base git github-cli doas \
    wlroots0.20-dev wayland-dev wayland-protocols libinput-dev libxkbcommon-dev \
    fcft-dev pixman-dev libdrm-dev
```

Give your user access to `doas` and to audio and video. Replace `YOURNAME`:

```sh
for g in wheel audio video input; do addgroup YOURNAME $g; done
echo "permit persist :wheel" > /etc/doas.d/20-wheel.conf
reboot
```

## 3. Build dwl (as your user)

Log in as **your user**, not root. The repo is private, so sign in to GitHub:

```sh
gh auth login -h github.com -p https -w
```

It shows a code. Open <https://github.com/login/device> on your phone or
another computer and enter it there. Then:

```sh
gh repo clone johnrouter1984/dwl
cd dwl
make
doas make install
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
cat >> ~/.profile <<'END'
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

X11 programs such as Steam need Xwayland (Arch: `sudo pacman -S xorg-xwayland`).
If dwl was built without support for it, rebuild it with the commands in
[Changing or updating it](#changing-or-updating-it).

**Super+E** opens Dolphin, which isn't installed by default: `doas apk add dolphin`
on Alpine, `sudo pacman -S dolphin` on Arch.

## Install the Gallant font

Gallant is the font from old Sun workstations. Run this once, as your user. It's
the same on every system:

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
one computer and isn't part of this repo. It needs `wlr-randr` (Arch:
`sudo pacman -S wlr-randr`, Alpine: `doas apk add wlr-randr`).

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
the `dwl` folder. To get the newest version from GitHub, run `git pull` first.
On Alpine, use `doas` in place of `sudo`:

```sh
make clean
make && sudo make install
```

Then quit dwl and start it again.

## If the clock is wrong

Set your time zone, then restart dwl:

- **Arch and Fedora:** `sudo timedatectl set-timezone Region/City`, such as
  `Europe/London`. `timedatectl list-timezones` shows them all.
- **Alpine:** `doas setup-timezone`

## If it doesn't start

- **`XDG_RUNTIME_DIR must be set`**: log in as your user on the text console,
  not with `su`. On Alpine, also check that `util-linux-login` is installed,
  then reboot.
- **`wlroots-0.20` or `tllist` not found when building**: a package is missing,
  so run the install step for your system again. On Alpine, check that
  `cat /etc/alpine-release` shows 3.24 or newer.
- **`Device or resource busy` and `Found 0 GPUs`**: something else is using the
  graphics card. On Fedora that's usually the text login itself, `kmscon`, and
  `start-dwl` handles it. Update dwl, or run `kmscon-launch-gui start-dwl`.
- **No usable graphics (some virtual machines)**: try
  `WLR_RENDERER=pixman start-dwl`.
