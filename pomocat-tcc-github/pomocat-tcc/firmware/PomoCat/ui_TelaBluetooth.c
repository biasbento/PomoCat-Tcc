// Tela de conexao BLE — estilo visual baseado nas telas originais do pomoCat.
#include "ui.h"
#include "ui_TelaBluetooth.h"

extern void Pomocat_BLE_Start(void);

lv_obj_t * ui_TelaBluetooth = NULL;
lv_obj_t * ui_StatusBluetooth = NULL;
static lv_obj_t * tituloBluetooth = NULL;
static lv_obj_t * descricaoBluetooth = NULL;
static lv_obj_t * botaoBluetooth = NULL;
static lv_obj_t * textoBotaoBluetooth = NULL;

void ui_event_BotaoAtivarBluetooth(lv_event_t * e)
{
    if(lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    Pomocat_BLE_Start();
    if(ui_StatusBluetooth) lv_label_set_text(ui_StatusBluetooth, "Bluetooth ativo!\nAbra o site e conecte ao PomoCat.");
    if(textoBotaoBluetooth) lv_label_set_text(textoBotaoBluetooth, "Bluetooth ativado");
}

void ui_TelaBluetooth_screen_init(void)
{
    ui_TelaBluetooth = lv_obj_create(NULL);
    lv_obj_remove_flag(ui_TelaBluetooth, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(ui_TelaBluetooth, lv_color_hex(0xDCEBD6), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_TelaBluetooth, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    tituloBluetooth = lv_label_create(ui_TelaBluetooth);
    lv_label_set_text(tituloBluetooth, "Conexao Bluetooth");
    lv_obj_set_width(tituloBluetooth, 440);
    lv_obj_set_height(tituloBluetooth, LV_SIZE_CONTENT);
    lv_obj_align(tituloBluetooth, LV_ALIGN_TOP_MID, 0, 24);
    lv_obj_set_style_text_align(tituloBluetooth, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_color(tituloBluetooth, lv_color_hex(0x58864F), LV_PART_MAIN);
    lv_obj_set_style_text_font(tituloBluetooth, &ui_font_BeachIntro, LV_PART_MAIN);

    descricaoBluetooth = lv_label_create(ui_TelaBluetooth);
    lv_label_set_text(descricaoBluetooth, "Seu ciclo terminou!\nEnvie suas configuracoes ao site.");
    lv_obj_set_width(descricaoBluetooth, 420);
    lv_obj_set_height(descricaoBluetooth, LV_SIZE_CONTENT);
    lv_obj_align(descricaoBluetooth, LV_ALIGN_CENTER, 0, -35);
    lv_obj_set_style_text_align(descricaoBluetooth, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_color(descricaoBluetooth, lv_color_hex(0x58864F), LV_PART_MAIN);
    lv_obj_set_style_text_font(descricaoBluetooth, &ui_font_FonteConfig, LV_PART_MAIN);

    ui_StatusBluetooth = lv_label_create(ui_TelaBluetooth);
    lv_label_set_text(ui_StatusBluetooth, "Toque abaixo para disponibilizar\no PomoCat para o site.");
    lv_obj_set_width(ui_StatusBluetooth, 430);
    lv_obj_set_height(ui_StatusBluetooth, LV_SIZE_CONTENT);
    lv_obj_align(ui_StatusBluetooth, LV_ALIGN_CENTER, 0, 28);
    lv_obj_set_style_text_align(ui_StatusBluetooth, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_color(ui_StatusBluetooth, lv_color_hex(0x58864F), LV_PART_MAIN);
    lv_obj_set_style_text_font(ui_StatusBluetooth, &ui_font_FonteConfig, LV_PART_MAIN);

    botaoBluetooth = lv_button_create(ui_TelaBluetooth);
    lv_obj_set_size(botaoBluetooth, 260, 48);
    lv_obj_align(botaoBluetooth, LV_ALIGN_BOTTOM_MID, 0, -28);
    lv_obj_set_style_radius(botaoBluetooth, 24, LV_PART_MAIN);
    lv_obj_set_style_bg_color(botaoBluetooth, lv_color_hex(0x76AA6D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(botaoBluetooth, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(botaoBluetooth, 0, LV_PART_MAIN);

    textoBotaoBluetooth = lv_label_create(botaoBluetooth);
    lv_label_set_text(textoBotaoBluetooth, "Ativar Bluetooth");
    lv_obj_center(textoBotaoBluetooth);
    lv_obj_set_style_text_color(textoBotaoBluetooth, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(textoBotaoBluetooth, &ui_font_BeachDay, LV_PART_MAIN);
    lv_obj_add_event_cb(botaoBluetooth, ui_event_BotaoAtivarBluetooth, LV_EVENT_CLICKED, NULL);
}

void ui_TelaBluetooth_screen_destroy(void)
{
    if(ui_TelaBluetooth) lv_obj_del(ui_TelaBluetooth);
    ui_TelaBluetooth = NULL;
    ui_StatusBluetooth = NULL;
    tituloBluetooth = NULL;
    descricaoBluetooth = NULL;
    botaoBluetooth = NULL;
    textoBotaoBluetooth = NULL;
}
