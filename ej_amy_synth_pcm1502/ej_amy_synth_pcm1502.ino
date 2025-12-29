#include <AMY-Arduino.h>

// ------------------------------------------------------
// Conexiones ESP32 DevKit → PCM5102
// ------------------------------------------------------
// BCK   (BCLK) → GPIO 5
// LRCK  (WS)   → GPIO 21
// DIN   (DOUT) → GPIO 19
// GND          → GND
// ------------------------------------------------------


void setup() {

#ifdef LED_BUILTIN
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, 1);
#endif

  Serial.begin(115200);
  delay(200);
  Serial.println("AMY + ESP32 + PCM5102 iniciado");

  // -------------------------------
  // Configuración AMY
  // -------------------------------
  amy_config_t cfg = amy_default_config();

  // Sonido automático de inicio
  cfg.features.startup_bleep = 1;

  // Cargar los sintes por defecto
  cfg.features.default_synths = 1;

  // MIDI UART opcional
  cfg.midi = AMY_MIDI_IS_UART;
  cfg.midi_in  = 16;
  cfg.midi_out = 17;

  // -------------------------------------------
  // I2S pins – PCM5102
  // -------------------------------------------
  cfg.i2s_mclk = -1;    // PCM5102 NO usa MCLK
  cfg.i2s_bclk = 5;     // BCK
  cfg.i2s_lrc  = 21;    // LRCK
  cfg.i2s_dout = 19;    // DIN (salida al DAC)
  cfg.i2s_din  = -1;    // PCM5102 no usa entrada

  // Iniciar AMY
  amy_start(cfg);
  amy_live_start();

  // -----------------------------------------------------
  // Generar tono automático (onda seno, nota 60 = DO)
  // -----------------------------------------------------
  amy_event e = amy_default_event();
  e.synth = 1;
  e.midi_note = 60;      // DO central
  e.velocity = 1.0f;
  e.wave = 0;            // 0 = sine
  amy_add_event(&e);
}

void loop() {
  // Importante: actualizar AMY siempre
  amy_update();
}
