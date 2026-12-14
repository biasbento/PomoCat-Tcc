// Tela adicional de conexao Bluetooth — pomoCat / LVGL 9.3
#ifndef UI_TELABLUETOOTH_H
#define UI_TELABLUETOOTH_H
#ifdef __cplusplus
extern "C" {
#endif
extern lv_obj_t * ui_TelaBluetooth;
extern lv_obj_t * ui_StatusBluetooth;
extern void ui_TelaBluetooth_screen_init(void);
extern void ui_TelaBluetooth_screen_destroy(void);
extern void ui_event_BotaoAtivarBluetooth(lv_event_t * e);
#ifdef __cplusplus
}
#endif
#endif
