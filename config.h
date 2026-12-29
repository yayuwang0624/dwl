/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const unsigned int borderpx         = 1;  /* border pixel of windows */
static const unsigned int snap             = 32; /* snap pixel */
static const float rootcolor[]             = COLOR(0x222222ff);
/* This conforms to the xdg-protocol. Set the alpha to zero to restore the old behavior */
static const float fullscreen_bg[]         = {0.1f, 0.1f, 0.1f, 1.0f}; /* You can also use glsl colors */
/* border colors; the bar is waybar */
static const uint32_t colors[]             = {
	[SchemeNorm] = 0x444444ff,
	[SchemeSel]  = 0x6b88caff,
	[SchemeUrg]  = 0xff0000ff,
};

/* tagging */
static char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

/* logging */
static int log_level = WLR_ERROR;

static const Rule rules[] = {
	/* app_id                   title  tags mask    isfloating  monitor  switchtag */
	{ "Gimp",                   NULL,  1 << 4,      1,           -1,      0 },
	{ "emacs",                  NULL,  1 << 1,      0,            0,      1 },
	{ "Google-chrome",          NULL,  1 << 2,      0,           -1,      1 },
	{ "firefox",                NULL,  1 << 2,      0,            1,      1 },
	{ "zen",                    NULL,  1 << 2,      0,            0,      1 },
	{ "netease-cloud-music",    NULL,  1 << 6,      0,           -1,      1 },
	{ "sayonara",               NULL,  1 << 6,      0,            1,      0 },
	{ "discord",                NULL,  1 << 7,      0,            1,      0 },
	{ "Slack",                  NULL,  1 << 7,      0,            1,      0 },
};

/* layout(s) */
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[M]",      monocle },  /* first entry is default (as in dwm) */
	{ "[]=",      tile },
	{ "><>",      NULL },    /* no layout function means floating behavior */
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
	/* HDMI-A-1 is portrait (rotated) at the origin; DP-1 is the landscape primary
	 * to its right */
	/* name        mfact  nmaster scale layout       rotate/reflect              x     y */
	{ "HDMI-A-1",  0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_90,     0,    0 },
	{ "DP-1",      0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, 2160, 0 },
	{ "eDP-1",     0.55f, 1,      1.5,  &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, 0,    0 },
	{ NULL,        0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, -1,  -1 },
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	/* can specify fields: rules, model, layout, variant, options */
	/* example:
	.options = "ctrl:nocaps",
	*/
	.options = NULL,
};

static const int repeat_rate = 25;
static const int repeat_delay = 600;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

#define MODKEY WLR_MODIFIER_LOGO
#define CTRL   WLR_MODIFIER_CTRL
#define SHIFT  WLR_MODIFIER_SHIFT

/* dwl matches keysyms case-insensitively on the unshifted level,
 * so Shift bindings use the lowercase/unshifted key (j, not J; 0, not parenright). */
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,              KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|CTRL,         KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|SHIFT,        KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|CTRL|SHIFT,   KEY,            toggletag,       {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *termcmd[]  = { "kitty", NULL };
/* rofi runs through XWayland, which dwl scales 1.5x; ROFI undoes that */
#define ROFI "-dpi", "128", "-theme", "~/.config/rofi/dwl.rasi"
static const char *menucmd[]  = { "rofi", "-show", "run", ROFI, NULL };

static const Key keys[] = {
	/* modifier            key                          function          argument */
	{ MODKEY,              XKB_KEY_p,                   spawn,            {.v = menucmd} },
	{ MODKEY|SHIFT,        XKB_KEY_p,                   spawn,            SHCMD("SUDO_ASKPASS=~/.config/rofi/sudo-rofi.sh rofi -show run -dpi 128 -theme ~/.config/rofi/dwl.rasi -run-command \"sudo -A {cmd}\"") },
	{ MODKEY|SHIFT,        XKB_KEY_Return,              spawn,            {.v = termcmd} },
	{ MODKEY,              XKB_KEY_b,                   spawn,            SHCMD("pkill -USR1 -x waybar") },
	/* focus / stack */
	{ MODKEY,              XKB_KEY_j,                   focusstackvis,    {.i = +1} },
	{ MODKEY,              XKB_KEY_k,                   focusstackvis,    {.i = -1} },
	{ MODKEY|SHIFT,        XKB_KEY_j,                   movestack,        {.i = +1} },
	{ MODKEY|SHIFT,        XKB_KEY_k,                   movestack,        {.i = -1} },
	{ MODKEY,              XKB_KEY_Tab,                 focusstackvis,    {.i = +1} },
	{ MODKEY|SHIFT,        XKB_KEY_Tab,                 focusstackvis,    {.i = -1} },
	/* positions in the stack: first, second, third, last (dwm's Mod+s is show here) */
	{ MODKEY,              XKB_KEY_w,                   focusstackpos,    {.i = 0} },
	{ MODKEY,              XKB_KEY_e,                   focusstackpos,    {.i = 1} },
	{ MODKEY,              XKB_KEY_a,                   focusstackpos,    {.i = 2} },
	{ MODKEY,              XKB_KEY_z,                   focusstackpos,    {.i = -1} },
	{ MODKEY|SHIFT,        XKB_KEY_w,                   pushstackpos,     {.i = 0} },
	{ MODKEY|SHIFT,        XKB_KEY_e,                   pushstackpos,     {.i = 1} },
	{ MODKEY|SHIFT,        XKB_KEY_a,                   pushstackpos,     {.i = 2} },
	{ MODKEY|SHIFT,        XKB_KEY_z,                   pushstackpos,     {.i = -1} },
	/* hide/show windows */
	{ MODKEY|CTRL,         XKB_KEY_z,                   hide,             {0} },
	{ MODKEY,              XKB_KEY_s,                   show,             {0} },
	{ MODKEY|SHIFT,        XKB_KEY_s,                   showall,          {0} },
	{ MODKEY|CTRL,         XKB_KEY_j,                   focusstackhid,    {.i = +1} },
	{ MODKEY|CTRL,         XKB_KEY_k,                   focusstackhid,    {.i = -1} },
	/* master/stack sizing */
	{ MODKEY,              XKB_KEY_i,                   incnmaster,       {.i = +1} },
	{ MODKEY,              XKB_KEY_d,                   incnmaster,       {.i = -1} },
	{ MODKEY,              XKB_KEY_h,                   setmfact,         {.f = -0.05f} },
	{ MODKEY,              XKB_KEY_l,                   setmfact,         {.f = +0.05f} },
	{ MODKEY,              XKB_KEY_Return,              zoom,             {0} },
	/* windows */
	{ MODKEY|SHIFT,        XKB_KEY_c,                   killclient,       {0} },
	{ MODKEY,              XKB_KEY_f,                   togglefloating,   {0} },
	{ MODKEY|SHIFT,        XKB_KEY_f,                   togglefullscreen, {0} },
	/* layouts */
	{ MODKEY,              XKB_KEY_m,                   setlayout,        {.v = &layouts[0]} },
	{ MODKEY,              XKB_KEY_t,                   setlayout,        {.v = &layouts[1]} },
	{ MODKEY,              XKB_KEY_space,               cyclelayout,      {.i = +1} },
	{ MODKEY|CTRL,         XKB_KEY_comma,               cyclelayout,      {.i = -1} },
	{ MODKEY|CTRL,         XKB_KEY_period,              cyclelayout,      {.i = +1} },
	/* tags */
	{ MODKEY,              XKB_KEY_0,                   view,             {.ui = ~0} },
	{ MODKEY|SHIFT,        XKB_KEY_0,                   tag,              {.ui = ~0} },
	{ MODKEY,              XKB_KEY_Left,                shiftview,        {.i = -1} },
	{ MODKEY,              XKB_KEY_Right,               shiftview,        {.i = +1} },
	{ MODKEY|SHIFT,        XKB_KEY_Left,                shiftboth,        {.i = -1} },
	{ MODKEY|SHIFT,        XKB_KEY_Right,               shiftboth,        {.i = +1} },
	/* monitors */
	{ MODKEY|CTRL,         XKB_KEY_Left,                focusmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|CTRL,         XKB_KEY_Right,               focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|CTRL,         XKB_KEY_Tab,                 focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|CTRL|SHIFT,   XKB_KEY_Left,                tagmon,           {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|CTRL|SHIFT,   XKB_KEY_Right,               tagmon,           {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY,              XKB_KEY_comma,               focusmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,              XKB_KEY_period,              focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|SHIFT,        XKB_KEY_comma,               tagmon,           {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|SHIFT,        XKB_KEY_period,              tagmon,           {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY,              XKB_KEY_slash,               spawn,            SHCMD("notify-send --icon=$HOME/.config/dunst/monitor.png --urgency low Monitor") },
	TAGKEYS(               XKB_KEY_1,                   0),
	TAGKEYS(               XKB_KEY_2,                   1),
	TAGKEYS(               XKB_KEY_3,                   2),
	TAGKEYS(               XKB_KEY_4,                   3),
	TAGKEYS(               XKB_KEY_5,                   4),
	TAGKEYS(               XKB_KEY_6,                   5),
	TAGKEYS(               XKB_KEY_7,                   6),
	TAGKEYS(               XKB_KEY_8,                   7),
	TAGKEYS(               XKB_KEY_9,                   8),
	{ MODKEY|CTRL|SHIFT,   XKB_KEY_q,                   quit,             {0} },
	/* screenshot / media */
	{ MODKEY,              XKB_KEY_Print,               spawn,            SHCMD("grim -g \"$(slurp)\" - | wl-copy") },
	{ 0,                   XKB_KEY_XF86AudioRaiseVolume,spawn,            SHCMD("pactl set-sink-volume @DEFAULT_SINK@ +2%") },
	{ 0,                   XKB_KEY_XF86AudioLowerVolume,spawn,            SHCMD("pactl set-sink-volume @DEFAULT_SINK@ -2%") },
	{ 0,                   XKB_KEY_XF86AudioMute,       spawn,            SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle") },
	/* Ctrl-Alt-Backspace and Ctrl-Alt-Fx used to be handled by X server */
	{ CTRL|WLR_MODIFIER_ALT, XKB_KEY_BackSpace,         quit,             {0} },
#define CHVT(n) { CTRL|WLR_MODIFIER_ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	/* same as in dwm-flexipatch */
	{ ClkClient,   MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ ClkClient,   MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ ClkClient,   MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
};

static const Axis axes[] = {
	{ MODKEY, AxisUp,   spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ +2%") },
	{ MODKEY, AxisDown, spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ -2%") },
};
