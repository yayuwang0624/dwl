#!/bin/sh
# Wayland version of ~/.local/share/dwm/autostart.sh. Run by dwl via `dwl -s`.
# Dropped vs. dwm: picom (dwl composites itself), autorandr/xdotool (kanshi
# handles monitors), dwmblocks (waybar runs the same scripts), pasystray
# (segfaults under Wayland; click the volume in the bar instead),
# monitor_indicator (needs dwm-msg IPC), xsetwacom (X11 only).

# dwl closes stdin; without one wl-copy and friends abort
exec </dev/null

run_once () {
	pgrep -u "$(id -u)" -f "(^|/)$1( |/|\$)" >/dev/null && return
	shift
	command -v "$1" >/dev/null 2>&1 && "$@" >"$HOME/.cache/$1.log" 2>&1 &
}

# let D-Bus activated services (portals, tray apps) see the Wayland session
dbus-update-activation-environment --systemd WAYLAND_DISPLAY DISPLAY \
	XDG_CURRENT_DESKTOP XDG_SESSION_TYPE \
	QT_IM_MODULE XMODIFIERS 2>/dev/null

# Both pick a backend at startup, so restart them inside this session.
systemctl --user restart xremap.service
systemctl --user try-restart xdg-desktop-portal.service

# Xwayland apps still read Xft.dpi / Xcursor. dwl already scales them 1.5x,
# so undo the 144 dpi meant for dwm or they end up scaled twice.
[ -f "$HOME/.Xresources" ] && xrdb -merge "$HOME/.Xresources"
printf 'Xft.dpi: 96\nXcursor.size: 48\n' | xrdb -merge -

run_once kanshi       kanshi
# The bar and tray. Restart it if it dies; stop when dwl is gone.
while kill -0 "$PPID" 2>/dev/null; do
	waybar >"$HOME/.cache/waybar.log" 2>&1
	sleep 1
done &
run_once swaybg       swaybg -i "$HOME/Documents/Wallpapers/mao.jpg" -m fill
run_once dunst        dunst
run_once fcitx5       fcitx5 -d
run_once emacs        emacs
run_once zen-bin      zen-browser
run_once volnoti      volnoti
run_once flameshot    flameshot
run_once pavucontrol  pavucontrol
run_once Discord      discord

pactl set-sink-mute "$(pactl get-default-sink)" 1
