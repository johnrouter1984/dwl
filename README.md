# Installing dwl on a fresh Alpine Linux

dwl 0.9 with Hyprland-style keybindings. Needs Alpine **3.24 or newer**, for
wlroots 0.20.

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

## 5. Start it

From the text console, as your user:

```sh
start-dwl
```

This starts dwl with the wallpaper, the clock and sound.

You'll see your wallpaper with a bar along the top. If the background is black,
there's no image at `~/wallpaper.jpg`.

- **Super+Q** opens a terminal (Super+Shift+Enter does too)
- **Super+R** opens the app launcher
- **Super+C** closes a window
- **Super+B** hides or shows the bar
- **Super+drag** moves a window to another spot in the tiling
- **Super+V** makes a window float, or tiles it again
- **Super+M** quits dwl straight away

All the keybindings are in `config.h`. **Super+E** opens Dolphin, which isn't
installed by default: `doas apk add dolphin`.

## Start dwl automatically

Do this once `start-dwl` works by hand. Run it once, as your user. dwl then
starts whenever you log in on the first console:

```sh
cat >> ~/.profile <<'END'
# start dwl when logging in on the first console
if [ "$(tty)" = /dev/tty1 ] && [ -z "$WAYLAND_DISPLAY" ]; then
	start-dwl
fi
END
```

Optional: skip the login too, so the computer boots straight into dwl. Anyone
who turns it on gets into your account without a password:

```sh
printf '#!/bin/sh\nexec login -f %s\n' "$(whoami)" > autologin.tmp
doas install -m 755 autologin.tmp /usr/local/bin/autologin
rm autologin.tmp
doas cp /etc/inittab /etc/inittab.backup
doas sed -i 's|^tty1::.*|tty1::respawn:/sbin/getty -n -l /usr/local/bin/autologin 38400 tty1|' /etc/inittab
```

Reboot to try it. To undo the automatic login, run
`doas cp /etc/inittab.backup /etc/inittab` and reboot. If dwl ever fails to
start, press Ctrl+Alt+F2 for a normal login.

## Changing or updating it

After editing `config.h` or `start-dwl` (the clock and wallpaper), or after `git pull`, run this in the `dwl` folder,
then quit and start dwl again:

```sh
make && doas make install
```

## If the clock is wrong

Set your time zone with `doas setup-timezone`, then restart dwl.

## If it doesn't start

- **`XDG_RUNTIME_DIR must be set`**: check that `util-linux-login` is installed,
  then reboot and log in again.
- **`wlroots-0.20` not found when building**: your Alpine is older than 3.24.
  Check with `cat /etc/alpine-release`.
- **No usable graphics (some virtual machines)**: try
  `WLR_RENDERER=pixman start-dwl`.
