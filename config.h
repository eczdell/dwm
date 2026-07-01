/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 1;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const char *fonts[]          = { "monospace:size=10" };
static const char dmenufont[]       = "monospace:size=10";
static const char col_gray1[]       = "#222222";
static const char col_gray2[]       = "#444444";
static const char col_gray3[]       = "#bbbbbb";
static const char col_gray4[]       = "#eeeeee";
static const char col_cyan[]        = "#005577";
static const char *colors[][3]      = {
	/*               fg         bg         border   */
	[SchemeNorm] = { col_gray3, col_gray1, col_gray2 },
	[SchemeSel]  = { col_gray4, col_cyan,  col_cyan  },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance    title       tags mask     isfloating   monitor */
	{ "Gimp",     NULL,       NULL,       0,            1,           -1 },
	{ "Firefox",  NULL,       NULL,       1 << 8,       0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 0 means ignore size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
/* i3 uses Mod4 (Super/Windows key) as $mod */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb", col_gray1, "-nf", col_gray3, "-sb", col_cyan, "-sf", col_gray4, NULL };
static const char *termcmd[]  = { "alacritty", NULL };

static const Key keys[] = {
	/* modifier                     key        function        argument */

	/* ── i3: $mod+Return → alacritty (terminal) ── */
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },

	/* ── i3: $mod+Shift+q → kill focused window ── */
	{ MODKEY|ShiftMask,             XK_q,      killclient,     {0} },

	/* ── i3: $mod+d → dmenu_run (app launcher, was XK_p in default dwm) ── */
	{ MODKEY,                       XK_d,      spawn,          {.v = dmenucmd } },

	/* ── i3: $mod+j → focus left / $mod+k → focus down
	   DWM doesn't have directional focus. j/k cycle through stack (next/prev). ── */
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },

	/* ── i3: $mod+l → focus up → DWM: increase master area width ── */
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },

	/* ── i3: $mod+h → split horizontal → DWM: decrease master area width ── */
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },

	/* ── i3: $mod+v → split vertical → DWM: zoom (swap focused with master) ── */
	{ MODKEY,                       XK_v,      zoom,           {0} },

	/* ── i3: $mod+f → fullscreen toggle → DWM: monocle layout ── */
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[2]} },

	/* ── i3: $mod+s → layout stacking → DWM: tile layout ── */
	{ MODKEY,                       XK_s,      setlayout,      {.v = &layouts[0]} },

	/* ── i3: $mod+w → layout tabbed → DWM: monocle layout ── */
	{ MODKEY,                       XK_w,      setlayout,      {.v = &layouts[2]} },

	/* ── i3: $mod+e → layout toggle split → DWM: floating layout ── */
	{ MODKEY,                       XK_e,      setlayout,      {.v = &layouts[1]} },

	/* ── i3: $mod+Shift+space → toggle floating ── */
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },

	/* ── i3: $mod+space → focus mode_toggle → DWM: toggle layout ── */
	{ MODKEY,                       XK_space,  setlayout,      {0} },

	/* ── i3: $mod+b → (not in i3 but useful) toggle the bar ── */
	{ MODKEY,                       XK_b,      togglebar,      {0} },

	/* ── i3: $mod+Tab → switch to previous workspace → DWM: view current tag ── */
	{ MODKEY,                       XK_Tab,    view,           {0} },

	/* ── i3: $mod+r → resize mode → DWM: increase/decrease number of master windows ── */
	/*     DWM doesn't have resize mode by default; use i/u to adjust master count */
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_u,      incnmaster,     {.i = -1 } },

	/* ── i3: $mod+0 → workspace 10 → DWM: view all tags ── */
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },

	/* ── i3: $mod+m → dual monitor / $mod+Shift+m → single monitor ── */
	{ MODKEY,                       XK_m,      spawn,          SHCMD("xrandr --output eDP1 --primary --mode 1366x768 --pos 1920x0 --output HDMI1 --mode 1920x1080 --pos 0x0") },
	{ MODKEY|ShiftMask,             XK_m,      spawn,          SHCMD("xrandr --output eDP1 --primary --mode 1366x768 --pos 0x0") },

	/* ── Multi-monitor focus (default dwm: comma/period) ── */
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },

	/* ── i3: $mod+1..9 → workspaces 1..9 ── */
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)

	/* ── i3: $mod+Shift+r → restart DWM (spawn kill -HUP to reload) ── */
	{ MODKEY|ShiftMask,             XK_r,      spawn,          SHCMD("kill -HUP $(pidof dwm)") },

	/* ── i3: $mod+Shift+e → exit/quit DWM ── */
	{ MODKEY|ShiftMask,             XK_e,      quit,           {0} },

	/* ── i3: $mod+Shift+l → lock screen ── */
	{ MODKEY|ShiftMask,             XK_l,      spawn,          SHCMD("i3lock -i $HOME/.config/i3/wallpaper.png -b 5 --color=000000 --nofork") },

	/* ── i3: Print → full screenshot ── */
	{ 0,                            XK_Print,  spawn,          SHCMD("maim $HOME/Pictures/$(date +%F-%H%M%S).png") },

	/* ── i3: $mod+Print → partial screenshot (select area) ── */
	{ MODKEY,                       XK_Print,  spawn,          SHCMD("maim -s $HOME/Pictures/$(date +%F-%H%M%S).png") },

	/* ── i3: F1 → mute/unmute volume ── */
	{ 0,                            XK_F1,     spawn,          SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle") },

	/* ── i3: F2 → decrease volume ── */
	{ 0,                            XK_F2,     spawn,          SHCMD("pactl set-sink-volume @DEFAULT_SINK@ -5%") },

	/* ── i3: F3 → increase volume ── */
	{ 0,                            XK_F3,     spawn,          SHCMD("pactl set-sink-volume @DEFAULT_SINK@ +5%") },

	/* ── i3: F4 → mute/unmute microphone ── */
	{ 0,                            XK_F4,     spawn,          SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },

	/* ── i3: F11 → decrease brightness ── */
	{ 0,                            XK_F11,    spawn,          SHCMD("brightnessctl s 10%-") },

	/* ── i3: F12 → increase brightness ── */
	{ 0,                            XK_F12,    spawn,          SHCMD("brightnessctl s +10%") },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

