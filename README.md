# Installing dwl

dwl 0.9 with Hyprland-style keybindings, a bar with a clock, a wallpaper and
sound. Follow the part for your system, then read [Using it](#using-it):

- [Arch Linux](#arch-linux)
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
    pipewire wireplumber pipewire-pulse brightnessctl playerctl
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
there's no image at `~/wallpaper.jpg`.

- **Super+Q** opens a terminal (Super+Shift+Enter does too)
- **Super+R** opens the app launcher
- **Super+C** closes a window
- **Super+B** hides or shows the bar
- **Super+drag** moves a window to another spot in the tiling
- **Super+V** makes a window float, or tiles it again
- **Super+M** quits dwl straight away

All the keybindings are in `config.h`, along with the colours, text size and gaps
(`gapsin` between windows, `gapsout` at the screen edges, `0` for none).

The launcher's colours are set separately, in `menucmd`. If you change the bar's
colours, change those to match.

**Super+E** opens Dolphin, which isn't installed by default: `doas apk add dolphin`
on Alpine, `sudo pacman -S dolphin` on Arch.

## Install the Gallant font

Gallant is the font from old Sun workstations. Run this once, as your user. It's
the same on Arch and Alpine:

```sh
git clone https://github.com/NanoBillion/gallant ~/gallant
git -C ~/gallant checkout -q 50bf945f0c9a7d863419c3388e7d595ff9b16b6b
mkdir -p ~/.local/share/fonts
cp ~/gallant/gallant.ttf ~/.local/share/fonts/
fc-cache -f
```

`fc-match "Gallant Raster Term"` should now print `gallant.ttf`.

**dwl** is already set to use it, in `config.h`. Quit dwl and start it again to
see it in the bar and the launcher (Super+R). Until the font is installed, they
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

- **Arch:** `sudo timedatectl set-timezone Region/City`, such as
  `Europe/London`. `timedatectl list-timezones` shows them all.
- **Alpine:** `doas setup-timezone`

## If it doesn't start

- **`XDG_RUNTIME_DIR must be set`**: log in as your user on the text console,
  not with `su`. On Alpine, also check that `util-linux-login` is installed,
  then reboot.
- **`wlroots-0.20` or `tllist` not found when building**: a package is missing,
  so run the install step for your system again. On Alpine, check that
  `cat /etc/alpine-release` shows 3.24 or newer.
- **No usable graphics (some virtual machines)**: try
  `WLR_RENDERER=pixman start-dwl`.
