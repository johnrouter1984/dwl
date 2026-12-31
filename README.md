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
    wlroots0.20-dev wayland-dev wayland-protocols libinput-dev libxkbcommon-dev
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

## 4. Create the start command

This starts dwl along with your wallpaper and sound. Copy a JPG or PNG to
`~/wallpaper.jpg` first (that name works for a PNG too):

```sh
cat > start-dwl.tmp <<'END'
#!/bin/sh
exec dbus-run-session -- dwl -s 'exec <&-; swaybg -m fill -i "$HOME/wallpaper.jpg" & pipewire & wireplumber & pipewire-pulse & wait'
END
doas install -m 755 start-dwl.tmp /usr/local/bin/start-dwl
rm start-dwl.tmp
```

## 5. Start it

From the text console, as your user:

```sh
start-dwl
```

You'll see just your wallpaper. That's normal: dwl has no bar. If the screen is
black, there's no image at `~/wallpaper.jpg`.

- **Super+Q** opens a terminal (Super+Shift+Enter does too)
- **Super+R** opens the app launcher
- **Super+C** closes a window
- **Super+M** quits dwl straight away

All the keybindings are in `config.h`. **Super+E** opens Dolphin, which isn't
installed by default: `doas apk add dolphin`.

## Changing or updating it

After editing `config.h`, or after `git pull`, run this in the `dwl` folder,
then quit and start dwl again:

```sh
make && doas make install
```

## If it doesn't start

- **`XDG_RUNTIME_DIR must be set`**: check that `util-linux-login` is installed,
  then reboot and log in again.
- **`wlroots-0.20` not found when building**: your Alpine is older than 3.24.
  Check with `cat /etc/alpine-release`.
- **No usable graphics (some virtual machines)**: try
  `WLR_RENDERER=pixman start-dwl`.
