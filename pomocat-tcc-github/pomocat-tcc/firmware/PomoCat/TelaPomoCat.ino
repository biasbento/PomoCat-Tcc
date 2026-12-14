/*
 * pomoCat TCC — ESP32-S3 + JC3248W535C_I_Y
 * SquareLine / LVGL 9.3, landscape 480x320.
 *
 * Hardware driver: JC3248W535-Driver (JC3248W535.h)
 * This display uses the AXS15231B QSPI controller and capacitive I2C touch;
 * TFT_eSPI/tft.getTouch() is not compatible with this board.
 */
#include <Arduino.h>
#include <JC3248W535.h>
#include <lvgl.h>
#include <ui.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <stdio.h>
#include <string.h>

#if LV_COLOR_DEPTH != 16
#error "Configure LVGL with LV_COLOR_DEPTH 16 (RGB565)."
#endif


static JC3248W535_Display display;
static JC3248W535_Touch touch;
static Arduino_Canvas *canvas = nullptr;

static constexpr uint16_t SCREEN_W = 480;
static constexpr uint16_t SCREEN_H = 320;
static constexpr size_t BUFFER_PIXELS = (SCREEN_W * SCREEN_H) / 10;
static uint16_t drawBuffer[BUFFER_PIXELS] __attribute__((aligned(4)));

// BLE: servico GATT para entregar as configuracoes ao site via Web Bluetooth.
// UUIDs proprios do projeto pomoCat.
static const char * POMOCAT_BLE_SERVICE_UUID = "7b6f0001-8f2a-4d9b-a2c1-6f6d6f436174";
static const char * POMOCAT_BLE_DATA_UUID    = "7b6f0002-8f2a-4d9b-a2c1-6f6d6f436174";
static BLEServer * pomocatBleServer = nullptr;
static BLECharacteristic * pomocatBleData = nullptr;
static bool pomocatBleStarted = false;
static volatile bool pomocatBleReadConfirmed = false;

class PomocatReadCallback : public BLECharacteristicCallbacks {
  void onRead(BLECharacteristic *characteristic) override {
    (void)characteristic;
    // O navegador leu a caracteristica: os dados foram solicitados pelo site.
    pomocatBleReadConfirmed = true;
  }
};

extern "C" int Pomocat_GetStudyMinutes(void);
extern "C" int Pomocat_GetShortBreakMinutes(void);
extern "C" int Pomocat_GetLongBreakMinutes(void);
extern "C" int Pomocat_GetRepetitions(void);

static void Pomocat_BLE_UpdatePayload() {
  if (!pomocatBleData) return;
  char payload[160];
  snprintf(payload, sizeof(payload),
    "{\"studyMinutes\":%d,\"shortBreakMinutes\":%d,\"longBreakMinutes\":%d,\"repetitions\":%d}",
    Pomocat_GetStudyMinutes(), Pomocat_GetShortBreakMinutes(),
    Pomocat_GetLongBreakMinutes(), Pomocat_GetRepetitions());
  pomocatBleData->setValue((uint8_t *)payload, strlen(payload));
}

extern "C" void Pomocat_BLE_Start(void) {
  if (!pomocatBleStarted) {
    BLEDevice::init("PomoCat");
    pomocatBleServer = BLEDevice::createServer();
    BLEService * service = pomocatBleServer->createService(POMOCAT_BLE_SERVICE_UUID);
    pomocatBleData = service->createCharacteristic(
      POMOCAT_BLE_DATA_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
    pomocatBleData->addDescriptor(new BLE2902());
    pomocatBleData->setCallbacks(new PomocatReadCallback());
    service->start();
    pomocatBleStarted = true;
  }
  pomocatBleReadConfirmed = false;
  Pomocat_BLE_UpdatePayload();
  BLEAdvertising * advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(POMOCAT_BLE_SERVICE_UUID);
  advertising->setScanResponse(true);
  advertising->start();
  Serial.println("BLE pomoCat ativo; aguardando conexao do site.");
}


static uint32_t lvgl_tick_ms() {
  return millis();
}

static void display_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
  (void)disp;
  if (canvas != nullptr) {
    const int32_t width = area->x2 - area->x1 + 1;
    const int32_t height = area->y2 - area->y1 + 1;
    if (width > 0 && height > 0) {
      canvas->draw16bitRGBBitmap(area->x1, area->y1,
                                 reinterpret_cast<uint16_t *>(px_map),
                                 width, height);
      display.flush();
    }
  }
  lv_display_flush_ready(disp);
}

static void touch_read(lv_indev_t *indev, lv_indev_data_t *data) {
  (void)indev;
  TouchPoint point{};
  if (touch.read(point) && point.touched) {
    // display.setTouchRotation(&touch) ja converteu as coordenadas
    // para a orientacao horizontal 480x320. Nao rotacionar novamente aqui.
    int32_t x = point.x;
    int32_t y = point.y;
    if (x < 0) x = 0;
    if (x >= SCREEN_W) x = SCREEN_W - 1;
    if (y < 0) y = 0;
    if (y >= SCREEN_H) y = SCREEN_H - 1;
    data->point.x = x;
    data->point.y = y;
    data->state = LV_INDEV_STATE_PRESSED;
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);

  if (!display.begin()) {
    Serial.println("ERRO: nao foi possivel inicializar o display JC3248W535C.");
    while (true) delay(1000);
  }
  // Forcar orientacao horizontal antes de criar o display LVGL.
  display.setRotation(ROTATION_90);
  display.backlightOn();
  canvas = display.getCanvas();

  if (!touch.begin()) {
    Serial.println("AVISO: controlador touch nao respondeu no I2C (endereco 0x3B, SDA=4, SCL=8).");
  } else {
    Serial.println("Touch I2C: OK");
  }
  // Configura a mesma rotacao no touch para os pontos coincidirem com a tela.
  display.setTouchRotation(&touch);

  lv_init();
  lv_tick_set_cb(lvgl_tick_ms);

  lv_display_t *disp = lv_display_create(display.width(), display.height());
  lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(disp, drawBuffer, nullptr, sizeof(drawBuffer),
                         LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(disp, display_flush);

  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, touch_read);

  ui_init();
  PomocatBackend_Init();
  Serial.println("pomoCat iniciado — tela horizontal 480x320.");
}

void loop() {
  // O callback BLE roda em outra tarefa; a troca de tela acontece aqui,
  // dentro do loop LVGL, para evitar acessar a interface fora da tarefa principal.
  if (pomocatBleReadConfirmed) {
    pomocatBleReadConfirmed = false;
    Serial.println("Configuracoes lidas pelo site. Abrindo tela final.");
    lv_screen_load_anim(ui_TelaFinal, LV_SCR_LOAD_ANIM_FADE_ON, 300, 0, false);
  }
  lv_timer_handler();
  delay(5);
}
