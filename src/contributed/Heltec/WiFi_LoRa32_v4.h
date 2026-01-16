#if !defined(_RADIOBOARDS_CONTRIBUTED_HELTEC_WIFI_LORA32_V4_H)
#define _RADIOBOARDS_CONTRIBUTED_HELTEC_WIFI_LORA32_V4_H

// sources:
// https://wiki.heltec.org/docs/devices/open-source-hardware/esp32-series/three-platform/PlatformIO/

#define RADIO_BOARDS_NAME "Heltec WiFi LoRa32 v4"

#define HELTEC_LORA_NSS 8
#define HELTEC_LORA_SCK 9
#define HELTEC_LORA_MOSI 10
#define HELTEC_LORA_MISO 11
#define HELTEC_LORA_RST 12
#define HELTEC_LORA_BUSY 13
#define HELTEC_DIO1 14

// Power-amplifier shutdown pin, needs to be high for RX/TX
#define HELTEC_PA_CSD 2
// Control pin of LDO that disables all power to the amplifier
#define HELTEC_VFEM_CTRL 7

#define RADIO_NSS (HELTEC_LORA_NSS)
#define RADIO_IRQ (HELTEC_DIO1)
#define RADIO_RST (HELTEC_LORA_RST)
#define RADIO_GPIO (HELTEC_LORA_BUSY)

#if RADIOLIB_SUPPORT_ENABLED
#define Radio SX1262

// Antenna /  RF switching is supported but seems optional
#define RADIO_RF_SWITCH

// antenna switch uses only 1 pin
#define RADIO_RF_SWITCH_PINS                                                     \
  static const uint32_t RadioBoards_rfswitch_pins[Module::RFSWITCH_MAX_PINS] = { \
      HELTEC_VFEM_CTRL, HELTEC_PA_CSD, RADIOLIB_NC, RADIOLIB_NC, RADIOLIB_NC}

// Antenna switch must be LOW when sending, HIGH when receiving
#define RADIO_RF_SWITCH_TABLE                                          \
  static const Module::RfSwitchMode_t RadioBoards_rfswitch_table[] = { \
      /* mode           VFEM_CTRL, PA_CSD */                           \
      {Module::MODE_IDLE, {LOW, LOW}},                                 \
      {Module::MODE_RX, {HIGH, HIGH}},                                 \
      {Module::MODE_TX, {HIGH, HIGH}},                                 \
      END_OF_MODE_TABLE,                                               \
  }

#endif  // RADIOLIB_SUPPORT_ENABLED

#endif
