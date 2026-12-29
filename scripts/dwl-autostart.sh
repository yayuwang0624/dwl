#!/bin/sh
# Wayland version of ~/.dwm/autostart.sh. Run by dwl via `dwl -s`.
# Dropped vs. dwm: picom (dwl composites itself), autorandr/xdotool
# (monitor layout lives in config.h monrules), dwmblocks (see dwl-status).

run_once () {
	pgrep -f "$1" >/dev/null && return
	shift
	command -v "$1" >/dev/null 2>&1 && "$@" >"$HOME/.cache/$1.log" 2>&1 &
}

# let D-Bus activated services (portals, tray apps) see the Wayland session
dbus-update-activation-environment --systemd WAYLAND_DISPLAY DISPLAY \
	XDG_CURRENT_DESKTOP XDG_SESSION_TYPE 2>/dev/null

# Xwayland apps still read Xft.dpi
[ -f "$HOME/.Xresources" ] && xrdb -merge "$HOME/.Xresources"

run_once dunst        dunst
run_once ibus-daemon  ibus-daemon -drx
run_once emacs        emacs
run_once zen-browser  zen-browser
run_once volnoti      volnoti
# pasystray on this system is XEmbed-only and will NOT appear in the tray;
# see notes. Swap for an SNI-capable volume applet if you want one.
run_once pasystray    pasystray -S
