// Backend funcional do pomoCat — LVGL 9.3 / SquareLine Studio 1.6.2
#include "ui.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

extern int Pomocat_GetStudyMinutes(void);
extern int Pomocat_GetShortBreakMinutes(void);
extern int Pomocat_GetLongBreakMinutes(void);
extern int Pomocat_GetRepetitions(void);

typedef enum { PHASE_STUDY, PHASE_SHORT_BREAK, PHASE_LONG_BREAK } pomo_phase_t;

static pomo_phase_t phase = PHASE_STUDY;
static uint8_t completedSessions = 0;
static uint32_t remainingSeconds = 25UL * 60UL;
static bool running = false;
static bool phaseHasStarted = false;
static bool backendReady = false;
static lv_timer_t *ticker = NULL;

static uint32_t phase_duration(void) {
    int minutes = phase == PHASE_STUDY ? Pomocat_GetStudyMinutes() :
                  phase == PHASE_SHORT_BREAK ? Pomocat_GetShortBreakMinutes() :
                  Pomocat_GetLongBreakMinutes();
    if (minutes < 1) minutes = 1;
    return (uint32_t)minutes * 60UL;
}

static lv_obj_t *phase_label(void) {
    if (phase == PHASE_SHORT_BREAK) return ui_TempoPausaCurta;
    if (phase == PHASE_LONG_BREAK) return ui_TempoPausaLonga;
    return ui_TempoEstudos;
}
static lv_obj_t *phase_arc(void) {
    if (phase == PHASE_SHORT_BREAK) return ui_arcoTempo1;
    if (phase == PHASE_LONG_BREAK) return ui_arcoTempo2;
    return ui_arcoTempo;
}
static void format_time(char *out, size_t n, uint32_t seconds) {
    snprintf(out, n, "%02lu:%02lu", (unsigned long)(seconds / 60UL),
             (unsigned long)(seconds % 60UL));
}
static void refresh_timer(void) {
    char text[12];
    format_time(text, sizeof(text), remainingSeconds);
    lv_obj_t *label = phase_label();
    lv_obj_t *arc = phase_arc();
    if (label) lv_label_set_text(label, text);
    if (arc) {
        uint32_t total = phase_duration();
        int32_t percent = total ? (int32_t)((remainingSeconds * 100UL) / total) : 0;
        if (percent < 0) percent = 0;
        if (percent > 100) percent = 100;
        lv_arc_set_value(arc, percent);
    }
    const char *buttonText = running ? "Iniciado" : (phaseHasStarted ? "Continuar" : "Iniciar");
    if (ui_TextoBotaoInicial) lv_label_set_text(ui_TextoBotaoInicial, buttonText);
    if (ui_TextoBotaoInicial1) lv_label_set_text(ui_TextoBotaoInicial1, buttonText);
    if (ui_TextoBotaoInicial2) lv_label_set_text(ui_TextoBotaoInicial2, buttonText);
}
static void show_current_phase(void) {
    if (phase == PHASE_SHORT_BREAK)
        lv_screen_load_anim(ui_TelaPausaCurta, LV_SCR_LOAD_ANIM_FADE_ON, 250, 0, false);
    else if (phase == PHASE_LONG_BREAK)
        lv_screen_load_anim(ui_TelaPausaLonga, LV_SCR_LOAD_ANIM_FADE_ON, 250, 0, false);
    else
        lv_screen_load_anim(ui_TelaCronometro, LV_SCR_LOAD_ANIM_FADE_ON, 250, 0, false);
}
static void tick(lv_timer_t *timer) {
    (void)timer;
    if (!running) return;
    if (remainingSeconds > 0) remainingSeconds--;
    refresh_timer();
    if (remainingSeconds == 0) {
        running = false;
        phaseHasStarted = false;
        if (phase == PHASE_STUDY) {
            completedSessions++;
            if (completedSessions >= (uint8_t)Pomocat_GetRepetitions()) {
                phase = PHASE_LONG_BREAK;
            } else {
                phase = PHASE_SHORT_BREAK;
            }
            remainingSeconds = phase_duration();
            show_current_phase();
            refresh_timer();
        } else if (phase == PHASE_SHORT_BREAK) {
            phase = PHASE_STUDY;
            remainingSeconds = phase_duration();
            show_current_phase();
            refresh_timer();
        } else {
            // O ciclo terminou: primeiro solicitar a conexao e a leitura BLE.
            // A tela final so sera aberta depois que o site ler os dados.
            phase = PHASE_STUDY;
            completedSessions = 0;
            remainingSeconds = phase_duration();
            if (ticker) lv_timer_pause(ticker);
            running = false;
            phaseHasStarted = false;
            lv_screen_load_anim(ui_TelaBluetooth, LV_SCR_LOAD_ANIM_FADE_ON, 300, 0, false);
            refresh_timer();
        }
    }
}

void PomocatBackend_Init(void) {
    if (backendReady) return;
    phase = PHASE_STUDY;
    completedSessions = 0;
    remainingSeconds = phase_duration();
    running = false;
    phaseHasStarted = false;
    ticker = lv_timer_create(tick, 1000, NULL);
    lv_timer_pause(ticker);
    backendReady = true;
    refresh_timer();
}

void Pomocat_OpenConfig(void) {
    if (!backendReady) PomocatBackend_Init();
    // Ao abrir as configuracoes, congela o tempo restante para evitar
    // que a fase mude de tela enquanto a pessoa ajusta os parametros.
    running = false;
    if (ticker) lv_timer_pause(ticker);
    refresh_timer();
    lv_screen_load_anim(ui_TelaConfig, LV_SCR_LOAD_ANIM_FADE_ON, 250, 0, false);
}
void Pomocat_ReturnFromConfig(void) {
    if (!backendReady) PomocatBackend_Init();
    show_current_phase();
    refresh_timer();
}
void Pomocat_StartNewSession(void) {
    if (!backendReady) PomocatBackend_Init();
    if (ticker) lv_timer_pause(ticker);
    phase = PHASE_STUDY;
    completedSessions = 0;
    remainingSeconds = phase_duration();
    running = false;
    phaseHasStarted = false;
    show_current_phase();
    refresh_timer();
}

void IniciarTempoEstudos(lv_event_t *e) {
    (void)e;
    if (!backendReady) PomocatBackend_Init();
    if (remainingSeconds == 0) remainingSeconds = phase_duration();
    running = true;
    phaseHasStarted = true;
    if (ticker) lv_timer_resume(ticker);
    refresh_timer();
}
void IniciarCronometro(lv_event_t *e) { IniciarTempoEstudos(e); }
void PausarCronometro(lv_event_t *e) {
    (void)e;
    running = false;
    refresh_timer();
}
void ReiniciarCronometro(lv_event_t *e) {
    (void)e;
    running = false;
    phaseHasStarted = false;
    remainingSeconds = phase_duration();
    if (ticker) lv_timer_pause(ticker);
    refresh_timer();
}

// Ao alterar configuracoes, aplica imediatamente a nova duracao da fase atual.
// Abrir configuracoes pausa o cronometro; portanto, ao voltar, a contagem
// comeca do novo tempo configurado, em vez de reutilizar o valor antigo.
void Pomocat_SettingsChanged(void) {
    if (!backendReady) return;
    running = false;
    phaseHasStarted = false;
    remainingSeconds = phase_duration();
    if (ticker) lv_timer_pause(ticker);
    refresh_timer();
}
