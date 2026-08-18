/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 1;
static const unsigned int snap      = 32;
static const int showbar            = 1;
static const int topbar             = 1;

/* Font - larger font = slightly taller bar */
static const char *fonts[] = {
	"JetBrainsMono Nerd Font:size=12"
};
static const char dmenufont[] = "JetBrainsMono Nerd Font:size=12";

/* colors - Catppuccin Mocha inspired */
static const char col_bg[]       = "#1e1e2e";
static const char col_bg_dark[]  = "#181825";
static const char col_fg[]       = "#cdd6f4";
static const char col_fg_dim[]   = "#a6adc8";
static const char col_blue[]     = "#89b4fa";
static const char col_surface[]  = "#313244";

static const char *colors[][3] = {
	/*               fg          bg          border   */
	[SchemeNorm] = { col_fg,     col_bg,     col_bg_dark },
	[SchemeSel]  = { col_bg_dark, col_blue,  col_blue    },
};


/* tagging */
static const char *tags[] = {
	"1", "2", "3", "4", "5", "6", "7", "8", "9"
};

static const Rule rules[] = {
	/* class      instance    title       tags mask     isfloating   monitor */
	{ "Gimp",     NULL,       NULL,       0,            1,           -1 },
	{ "Firefox",  NULL,       NULL,       1 << 8,       0,           -1 },
};


/* layout(s) */
static const float mfact     = 0.55;
static const int nmaster     = 1;
static const int resizehints = 1;
static const int lockfullscreen = 1;
static const int refreshrate = 120;

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },
	{ "><>",      NULL },
	{ "[M]",      monocle },
};


/* key definitions */

#define MODKEY Mod4Mask

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }


/* commands */

static char dmenumon[2] = "0";
static const char *dmenucmd[] = { NULL };

/* Rofi application launcher */
static const char *roficmd[] = {
	"rofi",
	"-show",
	"drun",
	NULL
};

/* Alacritty terminal */
static const char *termcmd[] = {
	"alacritty",
	NULL
};

/* Chromium browser */
static const char *chromiumcmd[] = {
	"chromium",
	NULL
};

/* Thunar file manager */
static const char *thunarcmd[] = {
	"thunar",
	NULL
};


/* key bindings */
static const Key keys[] = {
	/* modifier                     key          function        argument */

	/* Terminal */
	{ MODKEY,                       XK_x,        spawn,          {.v = termcmd } },

	/* Chromium */
	{ MODKEY,                       XK_b,        spawn,          {.v = chromiumcmd } },

	/* Rofi */
	{ MODKEY,                       XK_r,        spawn,          {.v = roficmd } },

	/* Thunar */
	{ MODKEY,                       XK_e,        spawn,          {.v = thunarcmd } },

	/* Bar */
	{ MODKEY|ShiftMask,             XK_b,        togglebar,      {0} },

	/* Focus windows */
	{ MODKEY,                       XK_j,        focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,        focusstack,     {.i = -1 } },

	/* Master windows */
	{ MODKEY,                       XK_i,        incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,        incnmaster,     {.i = -1 } },

	/* Resize master area */
	{ MODKEY,                       XK_h,        setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,        setmfact,       {.f = +0.05} },

	/* Promote selected window to master */
	{ MODKEY,                       XK_Return,   zoom,           {0} },

	/* Switch previous/current tag */
	{ MODKEY,                       XK_Tab,      view,           {0} },

	/* Close current application */
	{ MODKEY,                       XK_q,        killclient,     {0} },

	/* Quit dwm */
	{ MODKEY|ShiftMask,             XK_q,        quit,           {0} },

	/* Layouts */
	{ MODKEY,                       XK_t,        setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XK_f,        setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,        setlayout,      {.v = &layouts[2]} },

	/* Floating */
	{ MODKEY|ShiftMask,             XK_space,    togglefloating, {0} },

	/* View all tags */
	{ MODKEY,                       XK_0,        view,           {.ui = ~0 } },

	/* Tag window to all tags */
	{ MODKEY|ShiftMask,             XK_0,        tag,             {.ui = ~0 } },

	/* Multi-monitor */
	{ MODKEY,                       XK_comma,    focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period,   focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,    tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period,   tagmon,         {.i = +1 } },

	/* Tags */
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
};


/* button definitions */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */

	/* Layout symbol */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },

	/* Window title */
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },

	/* Status bar */
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },

	/* Windows */
	{ ClkClientWin,          MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,          MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,          MODKEY,         Button3,        resizemouse,    {0} },

	/* Tags */
	{ ClkTagBar,             0,              Button1,        view,           {0} },
	{ ClkTagBar,             0,              Button3,        toggleview,      {0} },
	{ ClkTagBar,             MODKEY,         Button1,        tag,             {0} },
	{ ClkTagBar,             MODKEY,         Button3,        toggletag,       {0} },
};
