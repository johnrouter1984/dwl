/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const unsigned int borderpx         = 1;  /* border pixel of windows */
static const unsigned int gapsin           = 3;  /* gap between windows */
static const unsigned int gapsout          = 3;  /* gap at the screen edges */
static const unsigned int snap             = 32; /* snap pixel */
static const int showbar                   = 1; /* 0 means no bar */
static const int topbar                    = 1; /* 0 means bottom bar */
static const char *fonts[]                 = {"Gallant Raster Term,monospace:pixelsize=22"};
static const float rootcolor[]             = COLOR(0x000000ff);
/* This conforms to the xdg-protocol. Set the alpha to zero to restore the old behavior */
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */
static uint32_t colors[][3]                = {
	/*               fg          bg          border    */
	[SchemeNorm] = { 0xbbbbbbff, 0x030200ff, 0x302716ff },
	[SchemeSel]  = { 0xeeeeeeff, 0x3b3424ff, 0x867756ff },
	[SchemeUrg]  = { 0,          0,          0x9f8d69ff },
};

/* tagging: workspaces 1-10, then the "special" (scratchpad) one. These are the
 * names shown in the bar. The keybindings rely on their number and order. */
static char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "S" };
#define SPECIAL  (1u << 10)

/* logging */
static int log_level = WLR_ERROR;

static const Rule rules[] = {
	/* app_id             title       tags mask     isfloating   monitor */
	{ "Gimp_EXAMPLE",     NULL,       0,            1,           -1 }, /* Start on currently visible tags floating, not tiled */
	{ "firefox_EXAMPLE",  NULL,       1 << 8,       0,           -1 }, /* Start on ONLY tag "9" */
    /* default/example rule: can be changed but cannot be eliminated; at least one rule must exist */
};

/* layout(s) */
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
   /* name        mfact  nmaster scale layout       rotate/reflect                x    y
    * example of a HiDPI laptop monitor:
    { "eDP-1",    0.5f,  1,      2,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 }, */
	{ NULL,       0.5f,  1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
	/* default monitor rule: can be changed but cannot be eliminated; at least one monitor rule must exist */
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
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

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

/* Super (windows) key, like Hyprland. Use WLR_MODIFIER_ALT for Alt */
#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,KEY,toggletag,  {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *termcmd[] = { "foot", NULL };
/* launcher: same font size (in points) and colours as the bar */
static const char *menucmd[] = { "wmenu-run", "-f", "Gallant Raster Term,monospace 16.5",
	"-N", "030200", "-n", "bbbbbb",   /* background and text */
	"-M", "3b3424", "-m", "eeeeee",   /* prompt */
	"-S", "3b3424", "-s", "eeeeee",   /* selected item */
	NULL };
static const char *filecmd[] = { "dolphin", NULL }; /* Hyprland's default, change to taste */
static const char *thunarcmd[] = { "thunar", NULL };
static const char *firefoxcmd[] = { "firefox", NULL };
static const char *steamcmd[] = { "steam", NULL };

/* Focus the nearest visible window in a direction (enum wlr_direction) */
static void
focusdir(const Arg *arg)
{
	Client *c, *best = NULL, *sel = focustop(selmon);
	int dx, dy, dist, bestdist = 0, horiz;

	if (!sel || sel->isfullscreen)
		return;
	horiz = arg->i == WLR_DIRECTION_LEFT || arg->i == WLR_DIRECTION_RIGHT;

	/* windows are stacked on top of each other in monocle, so just cycle */
	if (selmon->lt[selmon->sellt]->arrange == monocle) {
		focusstack(&(Arg){.i = arg->i == WLR_DIRECTION_RIGHT
				|| arg->i == WLR_DIRECTION_DOWN ? +1 : -1});
		return;
	}

	wl_list_for_each(c, &fstack, flink) {
		if (c == sel || !VISIBLEON(c, c->mon))
			continue;
		/* distance between centers, doubled to stay in integers */
		dx = (2 * c->geom.x + c->geom.width) - (2 * sel->geom.x + sel->geom.width);
		dy = (2 * c->geom.y + c->geom.height) - (2 * sel->geom.y + sel->geom.height);
		/* it must be beside (or above/below) us, not diagonal */
		if (horiz ? (c->geom.y >= sel->geom.y + sel->geom.height
					|| sel->geom.y >= c->geom.y + c->geom.height)
				: (c->geom.x >= sel->geom.x + sel->geom.width
					|| sel->geom.x >= c->geom.x + c->geom.width))
			continue;
		if ((arg->i == WLR_DIRECTION_LEFT && dx >= 0)
				|| (arg->i == WLR_DIRECTION_RIGHT && dx <= 0)
				|| (arg->i == WLR_DIRECTION_UP && dy >= 0)
				|| (arg->i == WLR_DIRECTION_DOWN && dy <= 0))
			continue;
		dist = abs(dx) + abs(dy);
		if (!best || dist < bestdist) {
			best = c;
			bestdist = dist;
		}
	}
	if (best)
		focusclient(best, 1);
}

/* Show or hide the special workspace, focusing its last used window when shown */
static void
togglespecial(const Arg *arg)
{
	Client *c;

	if (!selmon)
		return;
	toggleview(&(Arg){.ui = SPECIAL});
	if (!(selmon->tagset[selmon->seltags] & SPECIAL))
		return;
	wl_list_for_each(c, &fstack, flink) {
		if (c->mon == selmon && c->tags & SPECIAL) {
			focusclient(c, 1);
			return;
		}
	}
}

/* View the next (+1) or previous (-1) workspace that has windows on it */
static void
viewoccupied(const Arg *arg)
{
	static int64_t last;
	struct timespec ts;
	int64_t now;
	uint32_t occupied = 0, cur;
	int i, n = 0;
	Client *c;

	if (!selmon)
		return;
	/* at most one switch per 300ms (as in Hyprland), touchpads send many events */
	clock_gettime(CLOCK_MONOTONIC, &ts);
	now = (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
	if (last && now - last < 300)
		return;
	last = now;

	wl_list_for_each(c, &clients, link)
		if (c->mon == selmon)
			occupied |= c->tags;
	cur = selmon->tagset[selmon->seltags] & ~SPECIAL;
	while (n < 9 && !(cur & (1u << n)))
		n++;
	for (i = 1; i < 10; i++) {
		int t = (n + arg->i * i + 10) % 10;
		if (occupied & (1u << t)) {
			view(&(Arg){.ui = 1u << t});
			return;
		}
	}
}

static const Key keys[] = {
	/* modifier                  key                  function          argument */

	/* --- Hyprland defaults --- */
	{ MODKEY,                    XKB_KEY_q,           spawn,            {.v = termcmd} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Return,      spawn,            {.v = termcmd} }, /* fallback for Super+Q */
	{ MODKEY,                    XKB_KEY_c,           killclient,       {0} },
	{ MODKEY,                    XKB_KEY_m,           quit,             {0} },
	{ MODKEY,                    XKB_KEY_e,           spawn,            {.v = filecmd} },
	{ MODKEY,                    XKB_KEY_d,           spawn,            {.v = thunarcmd} },
	{ MODKEY,                    XKB_KEY_b,           spawn,            {.v = firefoxcmd} },
	{ MODKEY,                    XKB_KEY_s,           spawn,            {.v = steamcmd} },
	{ MODKEY,                    XKB_KEY_v,           togglefloating,   {0} },
	{ MODKEY,                    XKB_KEY_a,           spawn,            {.v = menucmd} },
	{ MODKEY,                    XKB_KEY_Left,        focusdir,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                    XKB_KEY_Right,       focusdir,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY,                    XKB_KEY_Up,          focusdir,         {.i = WLR_DIRECTION_UP} },
	{ MODKEY,                    XKB_KEY_Down,        focusdir,         {.i = WLR_DIRECTION_DOWN} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_s,           togglespecial,    {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_s,           tag,              {.ui = SPECIAL} },
	TAGKEYS(                     XKB_KEY_1,           0),
	TAGKEYS(                     XKB_KEY_2,           1),
	TAGKEYS(                     XKB_KEY_3,           2),
	TAGKEYS(                     XKB_KEY_4,           3),
	TAGKEYS(                     XKB_KEY_5,           4),
	TAGKEYS(                     XKB_KEY_6,           5),
	TAGKEYS(                     XKB_KEY_7,           6),
	TAGKEYS(                     XKB_KEY_8,           7),
	TAGKEYS(                     XKB_KEY_9,           8),
	TAGKEYS(                     XKB_KEY_0,           9),

	/* media keys: need wpctl (wireplumber), brightnessctl and playerctl */
	{ 0, XKB_KEY_XF86AudioRaiseVolume,  spawn, SHCMD("wpctl set-volume -l 1 @DEFAULT_AUDIO_SINK@ 5%+") },
	{ 0, XKB_KEY_XF86AudioLowerVolume,  spawn, SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-") },
	{ 0, XKB_KEY_XF86AudioMute,         spawn, SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle") },
	{ 0, XKB_KEY_XF86AudioMicMute,      spawn, SHCMD("wpctl set-mute @DEFAULT_AUDIO_SOURCE@ toggle") },
	{ 0, XKB_KEY_XF86MonBrightnessUp,   spawn, SHCMD("brightnessctl -e4 -n2 set 5%+") },
	{ 0, XKB_KEY_XF86MonBrightnessDown, spawn, SHCMD("brightnessctl -e4 -n2 set 5%-") },
	{ 0, XKB_KEY_XF86AudioNext,         spawn, SHCMD("playerctl next") },
	{ 0, XKB_KEY_XF86AudioPause,        spawn, SHCMD("playerctl play-pause") },
	{ 0, XKB_KEY_XF86AudioPlay,         spawn, SHCMD("playerctl play-pause") },
	{ 0, XKB_KEY_XF86AudioPrev,         spawn, SHCMD("playerctl previous") },

	/* --- dwl extras Hyprland has no default for --- */
	{ MODKEY,                    XKB_KEY_j,           focusstack,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_k,           focusstack,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_h,           setmfact,         {.f = -0.05f} },
	{ MODKEY,                    XKB_KEY_l,           setmfact,         {.f = +0.05f} },
	{ MODKEY,                    XKB_KEY_i,           incnmaster,       {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_i,           incnmaster,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_Return,      zoom,             {0} },
	{ MODKEY,                    XKB_KEY_Tab,         view,             {0} },
	{ MODKEY,                    XKB_KEY_t,           setlayout,        {.v = &layouts[0]} },
	{ MODKEY,                    XKB_KEY_f,           setlayout,        {.v = &layouts[1]} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_m,           setlayout,        {.v = &layouts[2]} },
	{ MODKEY,                    XKB_KEY_space,       setlayout,        {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_f,           togglefullscreen, {0} },
	{ MODKEY,                    XKB_KEY_comma,       focusmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                    XKB_KEY_period,      focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_comma,       tagmon,           {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_period,      tagmon,           {.i = WLR_DIRECTION_RIGHT} },

	/* Ctrl-Alt-Backspace and Ctrl-Alt-Fx used to be handled by X server */
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_BackSpace, quit, {0} },
	/* Ctrl-Alt-Fx is used to switch to another VT, if you don't know what a VT is
	 * do not remove them.
	 */
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ ClkLtSymbol, 0,      BTN_LEFT,   setlayout,      {.v = &layouts[0]} },
	{ ClkLtSymbol, 0,      BTN_RIGHT,  setlayout,      {.v = &layouts[2]} },
	{ ClkTitle,    0,      BTN_MIDDLE, zoom,           {0} },
	{ ClkStatus,   0,      BTN_MIDDLE, spawn,          {.v = termcmd} },
	{ ClkClient,   MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ ClkClient,   MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ ClkClient,   MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
	{ ClkTagBar,   0,      BTN_LEFT,   view,           {0} },
	{ ClkTagBar,   0,      BTN_RIGHT,  toggleview,     {0} },
	{ ClkTagBar,   MODKEY, BTN_LEFT,   tag,            {0} },
	{ ClkTagBar,   MODKEY, BTN_RIGHT,  toggletag,      {0} },
};

static const Axis axes[] = {
	{ MODKEY, AxisDown, viewoccupied, {.i = +1} },
	{ MODKEY, AxisUp,   viewoccupied, {.i = -1} },
};
