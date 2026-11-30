/* Menoli - menu de configuracao da frame gen (logica no injetor; desenho no menu.comp).
 * O injetor le o controle (gancho no scePadReadState do jogo), cuida das combinacoes de 3 botoes,
 * monta o texto do menu em mh_state.ui e grava as escolhas em /data/lpz/config.txt.
 * Incluido em main.c (usa kernel_proc_copyin/out, MH_STATE_ADDR e a struct mh_state). */
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* botoes do scePadReadState */
#define BT_UP 0x10u
#define BT_RIGHT 0x20u
#define BT_DOWN 0x40u
#define BT_LEFT 0x80u
#define BT_L1 0x400u
#define BT_R1 0x800u
#define BT_TRI 0x1000u
#define BT_CIRCLE 0x2000u
#define BT_CROSS 0x4000u
#define BT_SQUARE 0x8000u
#define BT_OPTIONS 0x8u
#define BT_TOUCH 0x100000u

struct combo { uint32_t mask; const char *name; };
static const struct combo COMBOS[] = {
  {BT_L1 | BT_R1 | BT_RIGHT, "L1+R1+Right"},
  {BT_L1 | BT_R1 | BT_LEFT, "L1+R1+Left"},
  {BT_L1 | BT_R1 | BT_UP, "L1+R1+Up"},
  {BT_L1 | BT_R1 | BT_DOWN, "L1+R1+Down"},
  {BT_L1 | BT_R1 | BT_SQUARE, "L1+R1+Square"},
  {BT_L1 | BT_R1 | BT_TOUCH, "L1+R1+Touchpad"},
  {BT_L1 | BT_R1 | BT_OPTIONS, "L1+R1+Options"},
};
#define NCOMBOS ((int)(sizeof COMBOS / sizeof COMBOS[0]))

static const char *SHARP_NAME[] = {"Off", "1 (soft)", "2", "3", "4 (default)", "5", "6 (strong)"};
static const float SHARP_VAL[] = {-1.0f, 2.0f, 1.5f, 1.1f, 0.7f, 0.45f, 0.2f};   /* RCAS: escala = 2^-valor */
#define NSHARP 7
static const int RES_VAL[] = {50, 55, 60};   /* acima de 60% o PS5 base nao aguenta o jogo + a frame gen (e o Guard so vai ate 2304x1296) */
#define NRES 3

struct settings {
  int fg, modo, res, sharp, fila, fps, c_menu, c_fg, fluxo, preset, gfx, tweaks, fpscol;   /* fpscol: indice em FPS_COLOR */   /* res, sharp, c_menu, c_fg, fluxo: indices; gfx: 0 Performance, 1 Native */
};
static struct settings g_set = {1, 7, 2, 4, 3, 0, 0, 1, 0, 1, 0, 1, 0};   /* tweaks: 1 = o LPZ ajusta o jogo (padrao) */   /* padrao: Equilibrado (MihawkGen + Guard, fila 3), sem FPS na tela */   /* fila = fila_max: 2 menos atraso, 3 equilibrado, 0 sem limite */
static const int FLUXO_PCT[] = {50, 65, 75};
/* cor do contador de FPS (o overlay.comp recebe 1 + indice no lugar do "ligado"; 0 = branco/verde do original) */
static const char *const FPS_COLOR[] = {"Default", "Orange", "White", "Black", "Blue", "Red", "Green"};
#define NFPSCOL 7
static const char *const MODO_CFG[] = {"mihawk", "lossless", "qualidade", "vetores", "captura", "hibrido", "guard", "mihawkguard"};
static const char *const MODO_NAME[] = {"MihawkGen (no Guard)", "Lossless", "Lossless Quality", "Game vectors", "Capture (test)", "Lossless + vectors", "Lossless + Guard", "MihawkGen + Guard"};
/* ordem no menu (Qualidade e Captura so pelo config) */
static const int MODO_CICLO[] = {6, 7, 1};   /* o MihawkGen sem Guard (0) saiu: sem o Guard o rosto/cabelo ficam transparentes */
#define NCICLO 3
#define NMODO 4   /* o 5o (captura) so pelo config */
#define NFLUXO 3
/* PRESETS: o que a maioria precisa escolher. Mudar algo nas avancadas vira "Personalizado". */
struct preset { const char *name, *d1, *d2; int modo, fila, lsfg; };
static const struct preset PRESETS[] = {
  {"Best image",      "Lossless + Guard, very smooth.",         "Requires Lossless Scaling.",              6, 3, 1},
  {"Balanced",        "MihawkGen + Guard, very smooth.",        "Recommended for most players.",     7, 3, 0},
  {"Responsive",      "MihawkGen + Guard, lower input lag.",    "For players sensitive to input delay.",   7, 2, 0},
  {"Custom",          "Set in Advanced settings.",              "",                                         -1, -1, 0},
};
#define NPRESET 4
#define PRESET_CUSTOM 3
#ifdef NO_LSFG
static int g_has_lsfg = 0;   /* versao de distribuicao: so MihawkGen */
#else
static int g_has_lsfg = 1;   /* Lossless disponivel (shaders do Lossless.dll do jogador) */
#endif
static void preset_apply(int i) { if (PRESETS[i].modo >= 0) { g_set.modo = PRESETS[i].modo; g_set.fila = PRESETS[i].fila; } g_set.preset = i; }
static int preset_guess(void) {   /* config antigo, sem preset: acha o que bate */
  for (int i = 0; i < PRESET_CUSTOM; i++) if (PRESETS[i].modo == g_set.modo && PRESETS[i].fila == g_set.fila) return i;
  return PRESET_CUSTOM;
}
static int g_res_boot = 2, g_gfx_boot, g_tweaks_boot = 1;                             /* resolucao com que o jogo abriu */
static int g_vg_stage = 2;   /* vetores do jogo: 1 = so medir/projetar/preencher (gerado = copia do atual), 2 = completo */
static int g_vg_hold = 0;    /* vetores do jogo: frame gen segurada ate achar as texturas definitivas */
static int g_ib = 0;  /* desligado: no PS5 o INDIRECT_BUFFER vindo da lista do jogo travou a abertura */                                   /* lista por INDIRECT_BUFFER (lista_ib=0 desliga) */
static int g_hdr_fg = 1;   /* "hdr=0": no frame generation when the game runs in HDR (boot3 reads it; kept here so a save does not drop it) */
static int g_modo_saved = 0, g_fluxo_saved = 0;        /* modo/fluxo gravados: so depois de 10 s rodando sem problema */

#define LPZ_VERSION "v1.2-test"   /* mostrada no titulo do menu */
#define CFG_PATH "/data/lpz/config.txt"

static int cfg_int(const char *l, const char *key, int *out) {
  size_t n = strlen(key);
  if (strncmp(l, key, n) || l[n] != '=') return 0;
  *out = atoi(l + n + 1); return 1;
}
static void settings_load(void) {
  FILE *c = fopen(CFG_PATH, "r"); int have_preset = 0;
  if (c) {
    char l[128]; int v;
    while (fgets(l, sizeof l, c)) {
      if (cfg_int(l, "frame_gen", &v)) g_set.fg = v != 0;
      if (!strncmp(l, "modo=", 5)) g_set.modo = !strncmp(l + 5, "mihawkguard", 11) ? 7 : !strncmp(l + 5, "guard", 5) ? 6 : !strncmp(l + 5, "hibrido", 7) ? 5 : !strncmp(l + 5, "captura", 7) ? 4 : !strncmp(l + 5, "vetores", 7) ? 3 : !strncmp(l + 5, "qualidade", 9) ? 2 : !strncmp(l + 5, "lossless", 8) ? 1 : 0;
      if (cfg_int(l, "fluxo", &v) && v >= 0 && v < NFLUXO) g_set.fluxo = v;
      if (cfg_int(l, "res_pct", &v)) { int best = 0; for (int i = 0; i < NRES; i++) if (abs(RES_VAL[i] - v) < abs(RES_VAL[best] - v)) best = i; g_set.res = best; }
      if (cfg_int(l, "lista_ib", &v)) g_ib = v != 0;
      if (cfg_int(l, "hdr", &v)) g_hdr_fg = v != 0;
      if (cfg_int(l, "graficos_nativos", &v)) g_set.gfx = v != 0;
      if (cfg_int(l, "ajustes_jogo", &v)) g_set.tweaks = v != 0;
      if (cfg_int(l, "cor_fps", &v) && v >= 0 && v < NFPSCOL) g_set.fpscol = v;
      if (cfg_int(l, "vg_etapa", &v)) g_vg_stage = v;
      if (cfg_int(l, "nitidez", &v) && v >= 0 && v < NSHARP) g_set.sharp = v;
      if (cfg_int(l, "fila_max", &v)) g_set.fila = v >= 3 ? 3 : v > 0 ? 2 : 0;
      if (cfg_int(l, "fps_na_tela", &v)) g_set.fps = v != 0;
      if (cfg_int(l, "atalho_menu", &v) && v >= 0 && v < NCOMBOS) g_set.c_menu = v;
      if (cfg_int(l, "atalho_fg", &v) && v >= 0 && v < NCOMBOS) g_set.c_fg = v;
      if (cfg_int(l, "preset", &v) && v >= 0 && v < NPRESET) { g_set.preset = v; have_preset = 1; }
    }
    fclose(c);
  }
  if (g_set.modo == 0) g_set.modo = 7;                                    /* config antiga sem Guard: MihawkGen + Guard */
  if (!g_has_lsfg && g_set.modo != 7) { g_set.modo = 7; if (PRESETS[g_set.preset].lsfg) g_set.preset = 1; }   /* sem Lossless: so MihawkGen + Guard */
  if (!g_has_lsfg && PRESETS[g_set.preset].lsfg) g_set.preset = 1;
  if (!have_preset) g_set.preset = preset_guess();
  if (g_set.preset != PRESET_CUSTOM) preset_apply(g_set.preset);
  g_res_boot = g_set.res; g_gfx_boot = g_set.gfx; g_tweaks_boot = g_set.tweaks; g_modo_saved = g_set.modo; g_fluxo_saved = g_set.fluxo;
  if (g_set.c_fg == g_set.c_menu) g_set.c_fg = (g_set.c_menu + 1) % NCOMBOS;
}
static void settings_save(void) {
  FILE *c = fopen(CFG_PATH, "w");
  if (c) {
    fprintf(c, "frame_gen=%d\npreset=%d\nmodo=%s\nres_pct=%d\ngraficos_nativos=%d\najustes_jogo=%d\nnitidez=%d\nfila_max=%d\nfps_na_tela=%d\natalho_menu=%d\natalho_fg=%d\nfluxo=%d\nlista_ib=%d\nvg_etapa=%d\ncor_fps=%d\nhdr=%d\n",
            g_set.fg, g_set.preset, MODO_CFG[g_modo_saved], RES_VAL[g_set.res], g_set.gfx, g_set.tweaks, g_set.sharp, g_set.fila, g_set.fps, g_set.c_menu, g_set.c_fg, g_fluxo_saved, g_ib, g_vg_stage, g_set.fpscol, g_hdr_fg);
    fclose(c);
  }
}

/* ---- texto do menu (UTF-8 no codigo, Latin-1 na tela)
 * Layout (menu.comp): linhas 0 titulo, 1 subtitulo, 2 pagina, 3..12 lista, 13 versao, 14 contador, 15 rodape.
 * Metadados por linha: bytes 16+r tamanho, 32+r coluna do valor (0 = sem valor), 48+r icone | UI_SUB | UI_ARROWS.
 * Palavra 2: quantas linhas da lista estao em uso. */
static uint8_t g_ui[MH_UI_BYTES];
enum { IC_NONE, IC_POWER, IC_PRESET, IC_FPS, IC_GEAR, IC_SAVE, IC_BACK, IC_SCREEN, IC_CLOCK, IC_SHARP, IC_PAD, IC_COLOR };
#define UI_SUB 16u      /* seta ">" a direita (abre outra pagina) */
#define UI_ARROWS 32u   /* setas < > em volta do valor quando a linha esta selecionada */
#define UI_LIST0 3
#define UI_LISTN 10
static int g_list;      /* linhas da lista ja escritas */
/* espacamento proporcional: por glifo, coluna onde a tinta comeca e avanco (px da fonte). Enviado para
 * off_ui + UI_WTAB junto com a fonte; o menu.comp usa para desenhar, o C para centralizar/alinhar a direita. */
#define UI_WTAB 1024
#define UI_TCOLS 42     /* colunas de texto; as 2 ultimas da linha guardam a largura (px da fonte) */
static uint8_t g_fw[192 * 2];
static void font_metrics(const unsigned char *font) {
  for (int gi = 0; gi < 192; gi++) {
    int lo = 99, hi = -1;
    for (int y = 0; y < 32; y++) for (int x = 0; x < 16; x++) if (font[gi * 512 + y * 16 + x] > 24) { if (x < lo) lo = x; if (x > hi) hi = x; }
    if (hi < 0) { g_fw[gi * 2] = 0; g_fw[gi * 2 + 1] = 7; continue; }   /* espaco (e glifos vazios) */
    g_fw[gi * 2] = (uint8_t)lo; g_fw[gi * 2 + 1] = (uint8_t)(hi - lo + 1 + 3);
  }
}
static int glyph_adv(uint8_t ch) {
  int gi = ch >= 32 && ch < 128 ? ch - 32 : ch >= 160 ? ch - 160 + 96 : -1;
  return gi < 0 ? 0 : g_fw[gi * 2 + 1];
}
static int ui_text(uint8_t *t, int c, const char *utf8) {   /* devolve a coluna depois do texto */
  for (const uint8_t *s = (const uint8_t *)utf8; *s && c < UI_TCOLS; s++) {
    uint32_t ch = *s;
    if ((ch & 0xe0) == 0xc0 && s[1]) { ch = ((ch & 0x1f) << 6) | (s[1] & 0x3f); s++; }
    else if (ch >= 0x80) continue;
    t[c++] = ch < 256 ? (uint8_t)ch : '?';
  }
  return c;
}
static void ui_row(int row, int style, const char *label, const char *value, unsigned meta) {
  uint8_t *t = g_ui + 64 + row * MH_UI_COLS;
  memset(t, ' ', UI_TCOLS);
  while (*label == ' ') label++;
  int c = ui_text(t, 0, label), split = 0;
  if (value && *value) { split = c; c = ui_text(t, c, value); if (split == c) split = 0; }
  int w = 0; for (int k = split; k < c; k++) w += glyph_adv(t[k]);   /* largura do valor (ou da linha toda) */
  t[UI_TCOLS] = (uint8_t)w; t[UI_TCOLS + 1] = (uint8_t)(w >> 8);
  g_ui[16 + row] = (uint8_t)c; g_ui[32 + row] = (uint8_t)split; g_ui[48 + row] = (uint8_t)meta;
  g_ui[64 + MH_UI_ROWS * MH_UI_COLS + row] = (uint8_t)style;
}
static void ui_line(int row, int style, const char *utf8) { ui_row(row, style, utf8, NULL, 0); }
static void list_add(int style, const char *label, const char *value, unsigned meta) {
  if (g_list < UI_LISTN) ui_row(UI_LIST0 + g_list++, style, label, value, meta);
}
/* item: rotulo a esquerda, valor a direita (o menu desenha as setas < > quando selecionado) */
static void ui_item(int sel, unsigned icon, const char *label, const char *value) {
  list_add(sel ? 2 : 0, label, value, icon | UI_ARROWS);
}
static void ui_action(int sel, unsigned icon, const char *label, unsigned meta) { list_add(sel ? 2 : 0, label, NULL, icon | meta); }

/* duas paginas: 0 = principal (presets), 1 = avancadas */
enum { IT_FG, IT_PRESET, IT_FPS, IT_FPSCOL, IT_ADV, IT_CLOSE, NMAIN };
enum { AV_MODO, AV_FLUXO, AV_RES, AV_GFX, AV_TWEAKS, AV_SHARP, AV_FILA, AV_CMENU, AV_CFG, AV_BACK, NADV };
static int g_menu_open, g_sel, g_page;
static int adv_hidden(int i) { return i == AV_GFX || i == AV_TWEAKS || (!g_has_lsfg && (i == AV_MODO || i == AV_FLUXO)); }   /* Graphics/Game tweaks sairam na v1.2; Mode/Motion detail so com Lossless */
static char g_msg[64];

static void ui_build(void) {
  memset(g_ui, 0, sizeof g_ui);
  *(uint32_t *)g_ui = g_menu_open ? 1u : 0u;
  g_list = 0;
  if (!g_fw[2 * ('A' - 32) + 1]) font_metrics(FONT);
  char v[64];
  ui_line(0, 0, "LPZ Framegen");
  snprintf(v, sizeof v, "Quick on/off: %s", COMBOS[g_set.c_fg].name); ui_line(1, 0, v);
  ui_line(2, 0, g_page ? "Advanced" : "Main Menu");
  ui_line(13, 0, LPZ_VERSION);
  ui_line(15, 0, "Made by Lilpez  \xc2\xb7  anto0824 fork");
  int pos = 0, tot = 0;
  if (!g_page) {
    pos = g_sel + 1; tot = NMAIN;
    const struct preset *pr = &PRESETS[g_set.preset];
    ui_item(g_sel == IT_FG, IC_POWER, "Frame generation", g_set.fg ? "On" : "Off");
    ui_item(g_sel == IT_PRESET, IC_PRESET, "Preset", pr->name);
    if (pr->d1[0]) list_add(6, pr->d1, NULL, 0);
    if (pr->d2[0]) list_add(6, pr->d2, NULL, 0);
    ui_item(g_sel == IT_FPS, IC_FPS, "FPS counter", g_set.fps ? "On" : "Off");
    ui_item(g_sel == IT_FPSCOL, IC_FPS, "FPS counter color", FPS_COLOR[g_set.fpscol]);   /* icone ja existente: o menu.comp nao muda */
    ui_action(g_sel == IT_ADV, IC_GEAR, "Advanced settings", UI_SUB);
    ui_action(g_sel == IT_CLOSE, IC_SAVE, "Save and close", 0);
  } else {
    for (int i = 0; i < NADV; i++) if (!adv_hidden(i)) { tot++; if (i <= g_sel) pos++; }
    if (g_has_lsfg) ui_item(g_sel == AV_MODO, IC_GEAR, "Mode", MODO_NAME[g_set.modo]);
    if (g_has_lsfg) {
      if (g_set.modo == 2) snprintf(v, sizeof v, "50%%");
      else if (g_set.modo == 1) snprintf(v, sizeof v, "%d%%", FLUXO_PCT[g_set.fluxo]);
      else snprintf(v, sizeof v, "Lossless only");
      ui_item(g_sel == AV_FLUXO, IC_SHARP, "Motion detail", v);
    }
    snprintf(v, sizeof v, "%d%%%s", RES_VAL[g_set.res], g_set.res != g_res_boot ? " (restart)" : "");
    ui_item(g_sel == AV_RES, IC_SCREEN, "Render resolution", v);   /* v1.2: sem Graphics e Game tweaks (o LPZ so mexe no que precisa) */
    ui_item(g_sel == AV_SHARP, IC_SHARP, "Sharpness", SHARP_NAME[g_set.sharp]);
    ui_item(g_sel == AV_FILA, IC_CLOCK, "Latency vs smoothness", g_set.fila == 3 ? "Smoother" : g_set.fila ? "Lower lag" : "Unlimited");
    ui_item(g_sel == AV_CMENU, IC_PAD, "Menu shortcut", COMBOS[g_set.c_menu].name);
    ui_item(g_sel == AV_CFG, IC_PAD, "On/off shortcut", COMBOS[g_set.c_fg].name);
    ui_action(g_sel == AV_BACK, IC_BACK, "Back", 0);
  }
  if (g_msg[0]) list_add(4, g_msg, NULL, 0);
  snprintf(v, sizeof v, "%d/%d", pos, tot); ui_line(14, 0, v);
  ((uint32_t *)g_ui)[2] = (uint32_t)g_list;
}

/* aplica no jogo o que vale na hora */
static void apply_live(pid_t pid) {
  /* menu aberto: frame gen em pausa (o quadro anterior nao e mexido -> o menu nao pisca); volta ao fechar */
  int32_t fg = g_set.fg && !g_vg_hold && !g_menu_open; uint32_t c1 = COMBOS[g_set.c_menu].mask, c2 = COMBOS[g_set.c_fg].mask;
  kernel_proc_copyin(pid, &fg, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, fg_on), 4);
  kernel_proc_copyin(pid, &c1, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, mask_c1), 4);
  kernel_proc_copyin(pid, &c2, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, mask_c2), 4);
  int32_t fila = g_set.fila;
  kernel_proc_copyin(pid, &fila, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, fila_max), 4);
  float sc = SHARP_VAL[g_set.sharp] < 0 ? 0.0f : exp2f(-SHARP_VAL[g_set.sharp]);
  kernel_proc_copyin(pid, &sc, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, rc_scale), 4);
  uint32_t mo = (uint32_t)g_menu_open;
  kernel_proc_copyin(pid, &mo, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, menu_open), 4);
}
static void ui_push(pid_t pid) {
  ui_build();
  kernel_proc_copyin(pid, g_ui, MH_STATE_ADDR + __builtin_offsetof(struct mh_state, ui), sizeof g_ui);
}

/* ---- maquina do controle: chamada a cada ~10 ms com os botoes crus (antes da mascara) */
static uint32_t g_prev_b;
static uint64_t g_hold_menu_ms, g_hold_fg_ms, g_repeat_ms;
static int g_combo_fired;
static void notify(const char *);
static void menu_tick(pid_t pid, uint32_t b, uint64_t now_ms, FILE *log) {
  uint32_t cm = COMBOS[g_set.c_menu].mask, cf = COMBOS[g_set.c_fg].mask;
  uint32_t pressed = b & ~g_prev_b;
  int changed = 0, live = 0;
  /* combinacoes: segurar 400 ms */
  if ((b & cm) == cm) { if (!g_hold_menu_ms) g_hold_menu_ms = now_ms; }
  else g_hold_menu_ms = 0;
  if ((b & cf) == cf) { if (!g_hold_fg_ms) g_hold_fg_ms = now_ms; }
  else g_hold_fg_ms = 0;
  if (!(b & (cm | cf))) g_combo_fired = 0;
  if (!g_combo_fired && g_hold_menu_ms && now_ms - g_hold_menu_ms >= 400) {
    g_combo_fired = 1; g_menu_open = !g_menu_open; g_msg[0] = 0; g_page = 0; g_sel = 0;
    if (!g_menu_open) settings_save();
    changed = live = 1;
    if (log) fprintf(log, "menu %s\n", g_menu_open ? "aberto" : "fechado");
  } else if (!g_combo_fired && g_hold_fg_ms && now_ms - g_hold_fg_ms >= 400) {
    g_combo_fired = 1; g_set.fg = !g_set.fg; settings_save();
    changed = live = 1;
    notify(g_set.fg ? "LPZ Framegen: 60 FPS on" : "LPZ Framegen: 60 FPS off");
    if (log) fprintf(log, "atalho: frame gen %d\n", g_set.fg);
  } else if (g_menu_open && !(b & (BT_L1 | BT_R1))) {
    /* navegacao (com repeticao ao segurar cima/baixo) */
    uint32_t nav = pressed;
    if (b & (BT_UP | BT_DOWN)) {
      if (pressed & (BT_UP | BT_DOWN)) g_repeat_ms = now_ms + 350;
      else if (now_ms >= g_repeat_ms) { nav |= b & (BT_UP | BT_DOWN); g_repeat_ms = now_ms + 120; }
    }
    int nit = g_page ? NADV : NMAIN;
    if (nav & BT_UP) { do g_sel = (g_sel + nit - 1) % nit; while (g_page && adv_hidden(g_sel)); changed = 1; }
    if (nav & BT_DOWN) { do g_sel = (g_sel + 1) % nit; while (g_page && adv_hidden(g_sel)); changed = 1; }
    int d = (pressed & BT_RIGHT) ? 1 : (pressed & BT_LEFT) ? -1 : (pressed & BT_CROSS) ? 1 : 0;
    if (d) {
      changed = live = 1; g_msg[0] = 0;
      if (!g_page) switch (g_sel) {
      case IT_FG: g_set.fg = !g_set.fg; break;
      case IT_PRESET: {
        int i = g_set.preset;
        do i = (i + NPRESET + d) % NPRESET; while (i == PRESET_CUSTOM || (PRESETS[i].lsfg && !g_has_lsfg));
        int old = g_set.modo; preset_apply(i);
        if (g_set.modo != old) snprintf(g_msg, sizeof g_msg, "  Mode changes when the menu closes");
      } break;
      case IT_FPS: g_set.fps = !g_set.fps; break;
      case IT_FPSCOL: g_set.fpscol = (g_set.fpscol + NFPSCOL + d) % NFPSCOL; if (!g_set.fps) g_set.fps = 1; break;
      case IT_ADV: if (pressed & (BT_CROSS | BT_RIGHT)) { g_page = 1; g_sel = 0; while (adv_hidden(g_sel)) g_sel++; } break;
      case IT_CLOSE: if (pressed & BT_CROSS) { g_menu_open = 0; settings_save(); } break;
      } else switch (g_sel) {
      case AV_MODO: { int ci = 0; for (int q = 0; q < NCICLO; q++) if (MODO_CICLO[q] == g_set.modo) ci = q;
        int tries = 0; do { ci = (ci + NCICLO + d) % NCICLO; } while (++tries < NCICLO && !g_has_lsfg && MODO_CICLO[ci] != 0 && MODO_CICLO[ci] != 7);
        g_set.modo = MODO_CICLO[ci]; g_set.preset = PRESET_CUSTOM; } snprintf(g_msg, sizeof g_msg, "  Mode changes when the menu closes"); break;
      case AV_FLUXO: g_set.fluxo = (g_set.fluxo + NFLUXO + d) % NFLUXO; g_set.preset = PRESET_CUSTOM; break;
      case AV_RES: g_set.res = (g_set.res + NRES + d) % NRES;
        if (g_set.res != g_res_boot) snprintf(g_msg, sizeof g_msg, "  Resolution applies after game restart");
        break;
      case AV_TWEAKS: g_set.tweaks = !g_set.tweaks;
        snprintf(g_msg, sizeof g_msg, g_set.tweaks ? "  LPZ sets res/graphics (after restart)" : "  Off: use your own patch (after restart)");
        break;
      case AV_GFX: if (!g_set.tweaks) break; g_set.gfx = !g_set.gfx;
        if (g_set.gfx != g_gfx_boot) snprintf(g_msg, sizeof g_msg, "  Graphics apply after game restart");
        break;
      case AV_SHARP: g_set.sharp = (g_set.sharp + NSHARP + d) % NSHARP; break;
      case AV_FILA: g_set.fila = d > 0 ? (g_set.fila == 2 ? 3 : g_set.fila == 3 ? 0 : 2) : (g_set.fila == 3 ? 2 : g_set.fila == 2 ? 0 : 3); g_set.preset = PRESET_CUSTOM; break;
      case AV_CMENU: do g_set.c_menu = (g_set.c_menu + NCOMBOS + d) % NCOMBOS; while (g_set.c_menu == g_set.c_fg); break;
      case AV_CFG: do g_set.c_fg = (g_set.c_fg + NCOMBOS + d) % NCOMBOS; while (g_set.c_fg == g_set.c_menu); break;
      case AV_BACK: if (pressed & (BT_CROSS | BT_LEFT)) { g_page = 0; g_sel = IT_ADV; } break;
      }
      if (g_set.preset != PRESET_CUSTOM && (g_set.modo != PRESETS[g_set.preset].modo || g_set.fila != PRESETS[g_set.preset].fila)) g_set.preset = PRESET_CUSTOM;
    }
    if (pressed & BT_CIRCLE) {                         /* O: na pagina avancada volta; na principal salva e fecha */
      if (g_page) { g_page = 0; g_sel = IT_ADV; changed = 1; }
      else { g_menu_open = 0; settings_save(); changed = live = 1; }
    }
    if (!g_menu_open && log) fprintf(log, "menu fechado (salvo)\n");
  }
  g_prev_b = b;
  if (live) apply_live(pid);
  if (changed) ui_push(pid);
}
