#ifndef EQSP32_h
#define EQSP32_h

#include "EQSP32_BuildConfig.h"


// ============================================================================
//                  ---         Quick API summary           ---
// ============================================================================


/** ---------------------------------------------------------------------------
 *                          ---   EQSP32 Class   ---
 *  ---------------------------------------------------------------------------
 * - EQSP32()                     Create the main EQSP32 controller object.
 * 
 *  Startup
 *  ---------------------------------------------------------------------------
 * - begin(configs, verbose)      Start EQSP32 core, hardware, modules, and background services.
 * - begin(verbose)               Start EQSP32 with default settings.
 * - beginHil(safeMode)           Enable HIL test mode before begin(), with safe (default) or live outputs.
 *
 *  Pin and channel I/O
 *  ---------------------------------------------------------------------------
 * - getPin(pinIndex)             Get the native ESP32 GPIO/peripheral pin for custom use.
 * - pinMode(pinIndex, mode)      Set the mode of a main-unit pin or EQX channel.
 * - pinName(pinIndex, name)      Name a main-unit pin or EQX channel for EQMonitor.
 * - readMode(pinIndex)           Read the current mode of a main-unit pin or EQX channel.
 * - pinValue(pinIndex, value)    Set an output value for a configured output pin or channel.
 * - readPin(pinIndex, trigMode)  Read a digital, analog, sensor, counter, output, or status value.
 * 
 *  Special mode configuration
 *  ---------------------------------------------------------------------------
 * - configPOUTFreq(freq)         Set the shared POUT/RELAY PWM frequency.
 * - configPOUT(freq)             Alias for configPOUTFreq().
 * - configSWT(pin, debounce)     Set debounce timing for SWT input mode.
 * - configTIN(pin, beta, refR)   Set TIN conversion using Beta parameters.
 * - configTIN(pin, A, B, C)      Set TIN conversion using Steinhart-Hart coefficients.
 * - configTIN(pin, nA, nB, nC, refR) Set TIN conversion using normalized Steinhart-Hart coefficients.
 * - configRELAY(pin, hold, delay) Set relay hold power and derate timing.
 * - configPCC(pin, trigMode, clearOnRead)  Set the pulse-counting edge and whether readPin() clears the count.
 * - configQENC(pin, format, reverse)   Set what a QENC pair reads (encoder resolution, or a pulse format) and its count direction.
 * - configWDG(pin, delay)        Configure watchdog behavior for supported channels.
 * 
 *  Industrial communication
 *  ---------------------------------------------------------------------------
 * - configSerial(mode, baud)     Configure RS232/RS485 serial mode and baud rate.
 * - configCAN(bitRate, id, loop) Configure the CAN interface and optional filter/loopback.
 * - configCANNode(bitRate, node) Configure CAN filtering by CANopen-style node ID.
 * - transmitCANFrame(message)    Send a CAN frame.
 * - receiveCANFrame(message)     Read a CAN frame when available.
 * 
 *  Device and network information
 *  ---------------------------------------------------------------------------
 * - localIP()                    Read the active device IP address.
 * - ethernetIP()                 Read the Ethernet IP address.
 * - wifiIP()                     Read the Wi-Fi IP address.
 * - isDeviceOnline()             Check whether the device is online through Wi-Fi or Ethernet.
 * - getDeviceName()              Read the current device name.
 * - setDeviceName(name)          Change the device name.
 * - getDeviceID()                Read the device ID.
 * 
 *  Connection status
 *  ---------------------------------------------------------------------------
 * - getWiFiStatus()              Read Wi-Fi connection status.
 * - getEthernetStatus()          Read Ethernet connection status.
 * - getMQTTStatus()              Read MQTT broker connection status.
 * - getBleStatus()               Read BLE connection/advertising status.
 * 
 *  Module and hardware status
 *  ---------------------------------------------------------------------------
 * - isModuleDetected(moduleCode) Check whether a specific EQX module is detected.
 * - isLoRaAvailable()            Check whether the onboard LoRa module is available.
 * 
 *  Supply monitoring
 *  ---------------------------------------------------------------------------
 * - readInputVoltage()           Read the EQSP32 input supply voltage in mV.
 * - readOutputVoltage()          Read the EQSP32 output/load supply voltage in mV.
 * 
 *  User button, buzzer, and LEDs
 *  ---------------------------------------------------------------------------
 * - readUserButton()             Read the onboard user/BOOT button state.
 * - buzzerOn(freq, duration)     Turn the buzzer on, optionally for a fixed time.
 * - buzzerOff()                  Turn the buzzer off.
 * - setBleLed()                  Manually turn on the BLE LED when user-controlled.
 * - resetBleLed()                Manually turn off the BLE LED when user-controlled.
 * - toggleBleLed()               Manually toggle the BLE LED when user-controlled.
 * - setWifiLed()                 Manually turn on the Wi-Fi LED when user-controlled.
 * - resetWifiLed()               Manually turn off the Wi-Fi LED when user-controlled.
 * - toggleWifiLed()              Manually toggle the Wi-Fi LED when user-controlled.
 * 
 *  Connectivity control
 *  ---------------------------------------------------------------------------
 * - startWiFi(ssid, password)    Start Wi-Fi using saved or provided credentials.
 * - stopWiFi()                   Stop Wi-Fi.
 * - clearWiFi()                  Clear saved Wi-Fi credentials.
 * - startBle()                   Start BLE advertising.
 * - stopBle()                    Stop BLE advertising.
 * - updateMQTT(user, pass, en)   Update MQTT credentials and enable or disable MQTT.
 * - updateMQTT(enable)           Enable or disable MQTT using stored credentials.
 * 
 *  Time and uptime
 *  ---------------------------------------------------------------------------
 * - setTimezone(tz, country, city) Set the time zone (POSIX string, e.g. EQ_TZ_CENTRAL_EUROPE).
 * - getTimezone()                Read the time zone in use.
 * - printLocalTime()             Print the current local time.
 * - isLocalTimeSynced()          Check whether local time is synchronized.
 * - getLocalWeekDay()            Read local weekday.
 * - getLocalYearDay()            Read day of year.
 * - getLocalYear()               Read local year.
 * - getLocalMonth()              Read local month.
 * - getLocalMonthDay()           Read local day of month.
 * - getLocalHour()               Read local hour.
 * - getLocalMins()               Read local minute.
 * - getLocalSecs()               Read local second.
 * - getUptimeDays()              Read uptime days.
 * - getUptimeHours()             Read uptime hours.
 * - getUptimeMinutes()           Read uptime minutes.
 * - getUptimeSeconds()           Read uptime seconds.
 * - printUptime()                Print current uptime.
 * - getLocalUnixTimestamp()      Read local Unix timestamp.
 * - getFormattedLocalTime()      Read formatted local time string.
 * - getUnixTimestamp()           Read UTC Unix timestamp.
 * - getFormattedUnixTimestamp()  Read formatted UTC time string.
 * 
 *  Extra
 *  ---------------------------------------------------------------------------
 * - initStatus()                 Check whether initialization is not started, running, OK, or in error.
 * - isExpModulePin(idMaskCode)   Check whether a pin code belongs to an EQX expansion module.
 */


/** ---------------------------------------------------------------------------
 *                          ---   EQTimer Class   ---
 *  ---------------------------------------------------------------------------
 * - EQTimer(preset)              Create a stopped timer with an optional preset.
 * - start(preset)                Start or resume the timer; optional non-zero preset updates the target.
 * - stop()                       Stop the timer and clear elapsed time.
 * - pause()                      Pause the timer while preserving elapsed time.
 * - reset(preset)                Restart a running timer from zero; optional non-zero preset updates the target.
 * - value()                      Return elapsed time in milliseconds.
 * - isElapsed(autoReset)         True only when a running timer has reached its preset; can auto-reset.
 * - isExpiredDisabled()          True when the timer has elapsed, is stopped/paused, or has no preset.
 * - isExpired()                  Deprecated alias for isExpiredDisabled().
 * - isRunning()                  True while the timer is actively counting.
 */


/** ---------------------------------------------------------------------------
 *                          ---   MQTT Entities   ---
 *  ---------------------------------------------------------------------------
 *
 *  Control entities
 *  ---------------------------------------------------------------------------
 * - createControl_Switches(items, count) Create multiple switch control entities.
 * - createControl_Values(items, count)   Create multiple numeric control entities.
 * - createControl_Texts(items, count)    Create multiple text control entities.
 *
 * - readControl_Switch(name)             Read a switch control value.
 * - readControl_Value(name)              Read a numeric control value.
 * - readControl_Text(name)               Read a text control value.
 *
 * - updateControl_Switch(name, value, retain) Publish a switch control state.
 * - updateControl_Value(name, value, retain)  Publish a numeric control state.
 * - updateControl_Text(name, value, retain)   Publish a text control state.
 *
 *  Display / monitoring entities
 *  ---------------------------------------------------------------------------
 * - createDisplay_BinarySensors(items, count) Create multiple binary-sensor entities.
 * - createDisplay_Sensors(items, count)       Create multiple sensor entities.
 *
 * - readDisplay_BinarySensor(name)       Read a binary-sensor display value.
 * - readDisplay_Sensor(name)             Read a sensor display value.
 *
 * - updateDisplay_BinarySensor(name, value, retain) Publish a binary-sensor state.
 * - updateDisplay_Sensor(name, value, retain)       Publish a sensor state.
 *
 *  Plain global topics
 *  ---------------------------------------------------------------------------
 * - createGlobal_Topic(topic)            Register a plain MQTT topic.
 * - readGlobal_Topic(topicName)          Read a plain MQTT topic as String.
 * - readGlobal_TopicBOOL(topicName)      Read a plain MQTT topic as bool.
 * - readGlobal_TopicFLOAT(topicName)     Read a plain MQTT topic as float.
 * - updateGlobal_Topic(topicName, payload, retain) Publish a plain MQTT topic payload.
 */



#include <Arduino.h>

// Arduino-ESP32 core check. The precompiled library fits only the core it is built and tested on:
// on another core it does not link, or it links and misbehaves. So the build stops here and says what to install.
// The patch counts too: a newer 3.3.x patch can change core classes the library uses.
#define EQSP32_CORE_MAJOR   3           // Arduino-ESP32 core this library is built and tested on: 3.3.12
#define EQSP32_CORE_MINOR   3
#define EQSP32_CORE_PATCH   12
#define EQSP32_CORE_LINE    "3.3.12"
static_assert((ESP_ARDUINO_VERSION_MAJOR == EQSP32_CORE_MAJOR) && (ESP_ARDUINO_VERSION_MINOR == EQSP32_CORE_MINOR)
              && (ESP_ARDUINO_VERSION_PATCH == EQSP32_CORE_PATCH),
              "This EQSP32 library is built for Arduino-ESP32 core " EQSP32_CORE_LINE ". "
              "Install esp32 " EQSP32_CORE_LINE " in the Boards Manager (choose it in the version list). "
              "For core 2.0.17, install EQSP32 library 1.6.x (choose it in the Library Manager's version list).");

#if EQSP32_IOT_ENABLED
    #include <RadioLib.h>
#endif
#include <string>

#include "time.h"

#include <unordered_map>   // For std::unordered_map
#include <map>             // For std::map
#include <functional>      // For std::function
#include <type_traits>     // For type traits utilities

#include "driver/ledc.h"
#include "driver/twai.h"


#ifndef EQSP32_REMOVE_NOTES         // To disable EQSP32 notes during build use {#define EQSP32_REMOVE_NOTES} before {include "EQSP32.h"}
// #warning "EQXIO NOTICE: New EQXIO firmware available. If you are using the EQXIO module, please update to latest firmware version, else the EQSP32 will reject it."
// #warning "EQXRA NOTICE: New EQXRA firmware available. If you are using the EQXRA module, please update to latest firmware version."
#endif


#if EQSP32_IOT_ENABLED

#define EQ_USER_SPI     FSPI        // Do not use HSPI, as it is reserved for internal use


// --- Cellular modules (EQX2G, EQX4G, EQXNB) - UART Bridge
// One stream per module type. Use it directly to send serial messages to the module, or attach it to a GSM library,
// like TinyGSM: the program includes the TinyGSM driver of its module (see the EQX2G example). A stream takes its
// buffers only when its module is found; with no module it stays silent (nothing to read, writes are refused).
// One module of each type is served.
extern Stream& eqx2gStream;         // EQX2G (2G GSM/GPRS)
extern Stream& eqx4gStream;         // EQX4G (4G LTE)
extern Stream& eqxnbStream;         // EQXNB (NB-IoT / LTE-M)

#define eqx2gSerial   eqx2gStream   // Use eqx2gStream or eqx2gSerial, it is the same
#define eqx4gSerial   eqx4gStream   // Use eqx4gStream or eqx4gSerial, it is the same
#define eqxnbSerial   eqxnbStream   // Use eqxnbStream or eqxnbSerial, it is the same


// --- BLE NUS - Nordic UART Service (reference) -----------------------------
// Service: 6E400001-B5A3-F393-E0A9-E50E24DCCA9E
// RX (Central->EQSP32, Write/WriteNR): 6E400002-B5A3-F393-E0A9-E50E24DCCA9E
// TX (EQSP32->Central, Notify):       6E400003-B5A3-F393-E0A9-E50E24DCCA9E
// MTU: default 23 (not changed) => max payload 20 bytes per write/notify.
// ---------------------------------------------------------------------------
extern Stream& bleStream;           // It allows for Serial like communication over BLE (Nordic UART Service {NUS})
#define bleSerial   bleStream       // Use bleStream or bleSerial, it is the same


// ============================================================================
//  EQSP32 LoRa Class
//  Use eqsp32LoRa like a normal RadioLib SX1262 radio object.
// ============================================================================
class EQ_LoRaClass : public SX1262 {
public:
  EQ_LoRaClass(Module* mod);
  int16_t begin(float freq = 868.0, float bw = 125.0, uint8_t sf = 7, uint8_t cr = 5, uint8_t syncWord = RADIOLIB_SX126X_SYNC_WORD_PRIVATE, int8_t power = 10, uint16_t preambleLength = 8);
  int16_t begin(const ConfigLoRa_t& config) override;
  int16_t begin(float freq, float bw, uint8_t sf, uint8_t cr, uint8_t syncWord, int8_t power, uint16_t preambleLength, float tcxoVoltage, bool useRegulatorLDO) override;

  int16_t beginFSK(const ConfigFSK_t& config) override;
  int16_t beginFSK(float freq = 434.0, float br = 4.8, float freqDev = 5.0, float rxBw = 156.2, int8_t power = 10, uint16_t preambleLength = 16, float tcxoVoltage = 1.6, bool useRegulatorLDO = false) override;
  int16_t beginBPSK(const ConfigBPSK_t& config) override;
  int16_t beginBPSK(float freq = 434.0, float br = 0.6, int8_t power = 10, float tcxoVoltage = 1.6, bool useRegulatorLDO = false) override;
  int16_t beginLRFHSS(const ConfigLRFHSS_t& config) override;
  int16_t beginLRFHSS(float freq = 434.0, uint8_t bw = RADIOLIB_SX126X_LR_FHSS_BW_722_66, uint8_t cr = RADIOLIB_SX126X_LR_FHSS_CR_2_3, bool narrowGrid = true, int8_t power = 10, float tcxoVoltage = 1.6, bool useRegulatorLDO = false) override;

  int16_t setOutputPower(int8_t power) override;
  int16_t setOutputPower(int8_t power, bool optimize);
  int16_t setOutputPower(int8_t power, uint8_t paDutyCycle, uint8_t hpMax, uint8_t deviceSel);
  int16_t checkOutputPower(int8_t power, int8_t* clipped) override;

  int16_t reset(bool validate = true);
};
extern EQ_LoRaClass& eqsp32LoRa;

#endif


/**
 *      EQSP32 Main unit pin codes
 */
// User available pin codes
#define EQ_PIN_1        1
#define EQ_PIN_2        2
#define EQ_PIN_3        3
#define EQ_PIN_4        4
#define EQ_PIN_5        5
#define EQ_PIN_6        6
#define EQ_PIN_7        7
#define EQ_PIN_8        8
#define EQ_PIN_9        9
#define EQ_PIN_10       10
#define EQ_PIN_11       11
#define EQ_PIN_12       12
#define EQ_PIN_13       13
#define EQ_PIN_14       14
#define EQ_PIN_15       15
#define EQ_PIN_16       16

#define EQ_AO_1         1
#define EQ_AO_2         2

// User available peripheral pin codes
#define EQ_RS232_TX     20
#define EQ_RS232_RX     21
#define EQ_RS485_TX     22
#define EQ_RS485_RX     23
#define EQ_RS485_EN     24
#define EQ_CAN_TX       25
#define EQ_CAN_RX       26

#define EQ_RS485_2_TX   27
#define EQ_RS485_2_RX   28
#define EQ_RS485_2_EN   29

#define IS_ADIO_PIN(p)      (p >= EQ_PIN_1 && p <= EQ_PIN_16 ? true : false)
#define IS_RS232_PIN(p)     (p == EQ_RS232_TX || p == EQ_RS232_RX ? true : false)
#define IS_RS485_PIN(p)     (p >= EQ_RS485_TX && p <= EQ_RS485_EN ? true : false)
#define IS_CAN_PIN(p)       (p == EQ_CAN_TX || p == EQ_CAN_RX ? true : false)
#define IS_2xRS485_PIN(p)   (p >= EQ_RS485_2_TX && p <= EQ_RS485_2_EN ? true : false)

/**
 *      EQX - EQSP32 Expansion module pin codes and channels
 */

// ==========================
// EQXTC - Thermocouple Module
// ==========================
#define EQXTC_CH_1       1  // Thermocouple channel 1
#define EQXTC_CH_2       2  // Thermocouple channel 2
#define EQXTC_CH_3       3  // Thermocouple channel 3
#define EQXTC_CH_4       4  // Thermocouple channel 4
#define EQXTC_CH_5       5  // Thermocouple channel 5
#define EQXTC_CH_6       6  // Thermocouple channel 6
#define EQXTC_CHANNELS   6  // Total number of channels

// ==========================
// EQXPT - PT100 RTD Module
// ==========================
#define EQXPT_M_1        1  // PT100 Measurement point 1
#define EQXPT_M_2        2  // PT100 Measurement point 2
#define EQXPT_CHANNELS   2  // Total number of channels

// ==========================
// EQXPH - pH Measurement Module
// ==========================
#define EQXPH_PH_1       1  // pH measurement channel
#define EQXPH_CHANNELS   1  // Total number of channels

// ==========================
// EQXIO - Digital IO Expansion Module
// ==========================
#define EQXIO_PIN_1      1  // IO Pin 1
#define EQXIO_PIN_2      2  // IO Pin 2
#define EQXIO_PIN_3      3  // IO Pin 3
#define EQXIO_PIN_4      4  // IO Pin 4
#define EQXIO_PIN_5      5  // IO Pin 5
#define EQXIO_PIN_6      6  // IO Pin 6
#define EQXIO_PIN_7      7  // IO Pin 7
#define EQXIO_PIN_8      8  // IO Pin 8
#define EQXIO_PIN_9      9  // IO Pin 9
#define EQXIO_PIN_10     10 // IO Pin 10
#define EQXIO_CHANNELS   10 // Total number of channels

// ==========================
// EQXAI - Analog Input Expansion Module
// ==========================
#define EQXAI_PIN_1      1  // Analog Input Pin 1
#define EQXAI_PIN_2      2  // Analog Input  Pin 2
#define EQXAI_PIN_3      3  // Analog Input  Pin 3
#define EQXAI_PIN_4      4  // Analog Input  Pin 4
#define EQXAI_PIN_5      5  // Analog Input  Pin 5
#define EQXAI_PIN_6      6  // Analog Input  Pin 6
#define EQXAI_PIN_7      7  // Analog Input  Pin 7
#define EQXAI_PIN_8      8  // Analog Input  Pin 8
#define EQXAI_CHANNELS   8  // Total number of channels

// ==========================
// EQXHI - Isolated AC/DC Voltage-Presence Input Expansion Module
// ==========================
// Ten isolated inputs reporting whether AC or DC field voltage is present, each with a
// frequency quality/error byte and a measured frequency. EQXHI is input-only: it has no
// outputs and no configurable pin modes.
//
// Channels 1-10 are the physical inputs. Read them with readPin(), optionally with a
// trigger mode (STATE / ON_RISING / ON_FALLING / ON_TOGGLE). Positive logic, so 1 means
// field voltage is present on that input.
//
// Channels 11-30 are virtual channels. They are not pins and have no pin mode. They exist
// only to give readPin() an address for a value of the matching input:
// - Channels 11-20 hold the frequency quality/error byte, so EQXHI_QUALITY_3 reports on
//   EQXHI_IN_3. Decode the returned byte with EQXHI_GET_FREQ_QUALITY() and
//   EQXHI_HAS_DELAYED_FREQ_ERROR(), declared further below together with the
//   EQXHI_FREQ_QUALITY_* codes.
// - Channels 21-30 hold the measured frequency in Hz * 10, so EQXHI_FREQ_3 reports on
//   EQXHI_IN_3 and 500 means 50.0 Hz. Convert it with CONVERT_FREQ(). The value is
//   refreshed every 100 ms. 0 means there is no valid periodic measurement: the input is
//   absent, still acquiring, or DC, and the input state and quality channels tell these
//   apart. The supported range is 25-1000 Hz. A signal too far outside it is not
//   measured: the input reads present with quality ACQUIRING for as long as the signal
//   lasts, and below 25 Hz its state also drops out once per cycle. Treat ACQUIRING that
//   lasts longer than about 0.5 s, or a state that keeps toggling, as an unusable signal.
//
// Being input-only means pinValue() is always rejected, pinMode() accepts only DIN and
// treats it as a no-op, and readMode() returns DIN for channels 1-10 and INIT_NA for the
// virtual channels 11-30.
#define EQXHI_IN_1          1
#define EQXHI_IN_2          2
#define EQXHI_IN_3          3
#define EQXHI_IN_4          4
#define EQXHI_IN_5          5
#define EQXHI_IN_6          6
#define EQXHI_IN_7          7
#define EQXHI_IN_8          8
#define EQXHI_IN_9          9
#define EQXHI_IN_10         10

#define EQXHI_QUALITY_1     11
#define EQXHI_QUALITY_2     12
#define EQXHI_QUALITY_3     13
#define EQXHI_QUALITY_4     14
#define EQXHI_QUALITY_5     15
#define EQXHI_QUALITY_6     16
#define EQXHI_QUALITY_7     17
#define EQXHI_QUALITY_8     18
#define EQXHI_QUALITY_9     19
#define EQXHI_QUALITY_10    20

#define EQXHI_FREQ_1        21
#define EQXHI_FREQ_2        22
#define EQXHI_FREQ_3        23
#define EQXHI_FREQ_4        24
#define EQXHI_FREQ_5        25
#define EQXHI_FREQ_6        26
#define EQXHI_FREQ_7        27
#define EQXHI_FREQ_8        28
#define EQXHI_FREQ_9        29
#define EQXHI_FREQ_10       30

#define EQXHI_NUM_INPUTS    10      // Physical inputs
#define EQXHI_CHANNELS      30      // All logical channels: 10 physical inputs + 10 virtual quality + 10 virtual frequency channels

// Frequency-monitor configuration is shared per common group; group 1 covers IN1-IN5
// and group 2 covers IN6-IN10. These are the representative pins to pass to configFREQ(),
// but any input pin of a group configures that entire group.
#define EQXHI_COM_GROUP_1   EQXHI_IN_1
#define EQXHI_COM_GROUP_2   EQXHI_IN_6

// ==========================
// EQXRA - Relay and Analog Output Expansion Module
// ==========================
//
// Relay terminal grouping:
// RL1 and RL2 have independent OUT/NO + COM.
// RL3-RL8 are paired with shared COM: 3-4, 5-6, 7-8.
    //  Physical channels - Terminals
#define EQXRA_RL_1        1   // Relay 1, independent COM
#define EQXRA_RL_2        2   // Relay 2, independent COM
#define EQXRA_RL_3        3   // Relay 3, shared COM 3-4
#define EQXRA_RL_4        4   // Relay 4, shared COM 3-4
#define EQXRA_RL_5        5   // Relay 5, shared COM 5-6
#define EQXRA_RL_6        6   // Relay 6, shared COM 5-6
#define EQXRA_RL_7        7   // Relay 7, shared COM 7-8
#define EQXRA_RL_8        8   // Relay 8, shared COM 7-8
#define EQXRA_AO_1        9   // Analog output 1 target
#define EQXRA_AO_2        10  // Analog output 2 target
    //  Internal channels - Feedback
#define EQXRA_AOFB_1      11  // Analog output 1 feedback
#define EQXRA_AOFB_2      12  // Analog output 2 feedback
#define EQXRA_RL_SUPPLY   13  // Relay coil supply voltage feedback
#define EQXRA_SYSSTAT     14  // Module system status
#define EQXRA_AOSTAT      15  // Analog output status

#define EQXRA_CHANNELS    15  // Total user-facing logical channels


// EQSP32 IoT expansion modules - Masks
#define PIN_SHIFT(id)           ((id) << 0)       // Bits 0-7
                                                // Bits 8-11 (Reserved)
#define MODULE_IDX_SHIFT(id)    ((id) << 12)      // Bits 12-15
#define MODULE_SHIFT(id)        ((id) << 16)      // Bits 16-23
#define SLAVE_SHIFT(id)         ((id) << 24)      // Bits 24-31

#define PIN_MASK            PIN_SHIFT(0xFF)         // 8-bit
#define MODULE_IDX_MASK     MODULE_IDX_SHIFT(0xF)   // 4-bit        (EQX Modules)
#define MODULE_MASK         MODULE_SHIFT(0xFF)      // 8-bit        (EQX Modules)
#define SLAVE_MASK          SLAVE_SHIFT(0xFF)       // 8-bit

#define PIN_UNSHIFT(id)         (((id) & PIN_MASK) >> 0)
#define MODULE_IDX_UNSHIFT(id)  (((id) & MODULE_IDX_MASK) >> 12)    // (EQX Modules)
#define MODULE_UNSHIFT(id)      (((id) & MODULE_MASK) >> 16)        // (EQX Modules)
#define SLAVE_UNSHIFT(id)       (((id) & SLAVE_MASK) >> 24)

// EQSP32 IoT expansion modules - Index Codes
#define COMBINED_MASK       (MODULE_MASK | MODULE_IDX_MASK | PIN_MASK)
#define MASTER(pin)         (SLAVE_SHIFT(0) | (pin & MODULE_MASK) | (pin & MODULE_IDX_MASK) | (pin & PIN_MASK))
#define SLAVE_1(pin)        (SLAVE_SHIFT(1) | (pin & MODULE_MASK) | (pin & MODULE_IDX_MASK) | (pin & PIN_MASK))
// #define SLAVE_1(pin)        (SLAVE_SHIFT(1) | (pin & COMBINED_MASK))
#define SLAVE_2(pin)        (SLAVE_SHIFT(2) | (pin & MODULE_MASK) | (pin & MODULE_IDX_MASK) | (pin & PIN_MASK))
#define SLAVE_3(pin)        (SLAVE_SHIFT(3) | (pin & MODULE_MASK) | (pin & MODULE_IDX_MASK) | (pin & PIN_MASK))
#define SLAVE_4(pin)        (SLAVE_SHIFT(4) | (pin & MODULE_MASK) | (pin & MODULE_IDX_MASK) | (pin & PIN_MASK))

#define EQ_MAIN(pin)        MASTER(pin)
#define EQ_AUX_1(pin)       SLAVE_1(pin)
#define EQ_AUX_2(pin)       SLAVE_2(pin)
#define EQ_AUX_3(pin)       SLAVE_3(pin)
#define EQ_AUX_4(pin)       SLAVE_4(pin)


// ==============================================================
//              EQX Module IDs      (EQX Modules)
// ==============================================================
//
// Module ID ranges:
// 0x01-0x0F : General I/O and mixed-signal modules
// 0x10-0x3F : Input sensor modules
// 0xA0-0xAF : Custom/combined modules
// 0xE0-0xEF : Communication / IoT modules

// I/O modules
#define EQXM_MAX_MODULE_TYPES   0xFF
#define EQXIO_ID                0x01        // DIO module                       (Supported)
#define EQXAI_ID                0x02        // Analog input voltage and 4-20mA  (Supported)
// #define EQXAO_ID             0x03        // Analog output voltage and 4-20mA
#define EQXHI_ID                0x04        // Isolated AC/DC voltage-presence input (Supported)

// Input sensor modules
// ===== Chemical / liquid sensing modules | 0x10 - 0x1F =====
#define EQXPH_ID            0x10        // PH sensor module             (Supported)
// ===== Thermocouple / high-temperature sensing modules | 0x20 - 0x2F =====
#define EQXTC_ID            0x20        // Thermocouple sensor module   (Supported)
// ===== RTD / resistance temperature sensing modules | 0x30 - 0x3F =====
#define EQXPT_ID            0x30        // PT100 sensor module          (Supported)

// Custom modules
// ===== Combined / application-specific / local-control modules | 0xA0 - 0xBF =====
#define EQXRA_ID            0xA0        // Relay + analog output combo module   (Supported)

// IoT modules
// #define EQXLORA_ID          0xE0      // Lora/LoraWan module
#if EQSP32_IOT_ENABLED
#define EQX2G_ID            0xE1      // 2G GSM/GPRS module             (Supported)
// 0xE2 reserved
#define EQX4G_ID            0xE3      // 4G LTE module                  (Supported)
// 0xE4 reserved
#define EQXNB_ID            0xE5      // NB-IoT / LTE-M module          (Supported)
#endif
// ==============================================================


#define EQXIO_MACRO(idx, pin)     (MODULE_SHIFT(EQXIO_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)
#define EQXAI_MACRO(idx, pin)     (MODULE_SHIFT(EQXAI_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)
#define EQXHI_MACRO(idx, pin)     (MODULE_SHIFT(EQXHI_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)

#define EQXPH_MACRO(idx, pin)     (MODULE_SHIFT(EQXPH_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)
#define EQXTC_MACRO(idx, pin)     (MODULE_SHIFT(EQXTC_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)
#define EQXPT_MACRO(idx, pin)     (MODULE_SHIFT(EQXPT_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)

#define EQXRA_MACRO(idx, pin)     (MODULE_SHIFT(EQXRA_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)

#if EQSP32_IOT_ENABLED
#define EQX2G_MACRO(idx, pin)     (MODULE_SHIFT(EQX2G_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)
#define EQX4G_MACRO(idx, pin)     (MODULE_SHIFT(EQX4G_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)
#define EQXNB_MACRO(idx, pin)     (MODULE_SHIFT(EQXNB_ID) | (MODULE_IDX_SHIFT(idx & 0x0F)) | (pin & PIN_MASK))        // (EQX Modules)
#endif

// Inline wrappers with default pin = 0. Modules are numbered from 1 per type, in scan order.
// Pin 0 addresses the module itself, as isModuleDetected() takes it; readPin(), pinValue() and pinMode()
// need the channel, for example EQXPH(1, EQXPH_PH_1), EQXTC(1, EQXTC_CH_1) or EQXPT(1, EQXPT_M_1).
inline uint32_t EQXIO(int idx, int pin = 0) { return EQXIO_MACRO(idx, pin); }
inline uint32_t EQXAI(int idx, int pin = 0) { return EQXAI_MACRO(idx, pin); }
inline uint32_t EQXHI(int idx, int pin = 0) { return EQXHI_MACRO(idx, pin); }

inline uint32_t EQXPH(int idx, int pin = 0) { return EQXPH_MACRO(idx, pin); }
inline uint32_t EQXTC(int idx, int pin = 0) { return EQXTC_MACRO(idx, pin); }
inline uint32_t EQXPT(int idx, int pin = 0) { return EQXPT_MACRO(idx, pin); }

inline uint32_t EQXRA(int idx, int pin = 0) { return EQXRA_MACRO(idx, pin); }

#if EQSP32_IOT_ENABLED
inline uint32_t EQX2G(int idx = 1, int pin = 0) { return EQX2G_MACRO(idx, pin); }
inline uint32_t EQX4G(int idx = 1, int pin = 0) { return EQX4G_MACRO(idx, pin); }
inline uint32_t EQXNB(int idx = 1, int pin = 0) { return EQXNB_MACRO(idx, pin); }
#endif

// Maximum UTF-8 name text, excluding its terminating zero.
#define EQ_PIN_NAME_MAX_BYTES 64

// EQSP32 pin modes
enum EQ_PinMode : uint8_t {
    NO_MODE = 0xFF,
    CUSTOM  = 0xFE,
    INIT_NA = 0xFD,
    DIN     = 0,        //
    DOUT,               // N/A (Do NOT use)
    AIN,                //
    CIN,                // Current input mode, returns mA x 100
    PCC,                // Pulse Capture Counter mode, counted pulses are cleared on each readPin() call for the respective pin, unless configPCC() sets clearOnRead to false
    POUT,               //
    AOUT,               // EQXRA (EQX Modules)  | 0 mV - 10000 mV (value range)

        // Special modes
    SWT     = 8,        // Special DIN mode with debouncing timer
    TIN,                // Special AIN mode, automatic temperature conversion
    RELAY,              // Special POUT mode, starts with set power and after set time drops to holding power
    RAIN,               // Relative analog input, this returns a value of 0-1000 representing the % of read value versus the VOut reference voltage
    SAOUT,              // EQXRA (EQX Modules)  | 0 mV - 10000 mV (value range) | Sync AOUT, special AOUT mode; Sync with the local AOUT grouped channels, ex. in EQXRA if AO1 is in SAOUT, then AO2 is also in SAOUT
    QENC,               // Quadrature encoder, special pulse counter mode on a terminal pair (A on 9, 11, 13 or 15, B on the next terminal); readPin() returns the signed position, which reading does not clear

    PH      = 0x10,     // pH measurement       (EQX Modules)
    TC,                 // thermocouple         (EQX Modules)
    PT100_24W,          // PT100 RTD in 2/4 wire configuration      (EQX Modules)
    PT100_3W,           // PT100 RTD in 3 wire configuration        (EQX Modules)
};


/** =========================================
 * 
 *      Value conversions based on pin modes
 *    
 * Divide the respective readPin() value 
 * with the respective multiplier for conversion.
 * 
 *   =========================================*/
#define AIN_TO_V_MULT       1000.0      // AIN values are by default in mV (V * 1000)
#define TIN_TO_C_MULT       10.0        // TIN values are in C * 10
#define CIN_TO_mA_MULT      100.0       // CIN values are in mA * 100

#define PH_TO_PH_MULT       100.0       // PH values are in pH * 100
#define TC_TO_C_MULT        10.0        // TC values are in C * 10
#define PT_TO_C_MULT         100.0       // PT values are in C * 100 (higher precision temperature measurements that the other modes)
#define FREQ_TO_HZ_MULT     10.0        // EQXHI frequency values are in Hz * 10

inline float CONVERT_AIN(int readPinValue) { return ( (float)readPinValue / AIN_TO_V_MULT ); }
inline float CONVERT_TIN(int readPinValue) { return ( (float)readPinValue / TIN_TO_C_MULT ); }
inline float CONVERT_CIN(int readPinValue) { return ( (float)readPinValue / CIN_TO_mA_MULT ); }
inline float CONVERT_PH(int readPinValue) { return ( (float)readPinValue / PH_TO_PH_MULT ); }
inline float CONVERT_TC(int readPinValue) { return ( (float)readPinValue / TC_TO_C_MULT ); }
inline float CONVERT_PT(int readPinValue) { return ( (float)readPinValue / PT_TO_C_MULT ); }
inline float CONVERT_FREQ(int readPinValue) { return ( (float)readPinValue / FREQ_TO_HZ_MULT ); }

// ====================================


// ============================================================================
//              EQSP32 / EQX error and status definitions
// ============================================================================

// --------------------------------------------------------------------
//              EQXAI / CIN errors
// --------------------------------------------------------------------
#define CIN_OC_ERROR        -1          // CIN over-current protection is active (current above 21 mA for longer than 250 ms); the input retries automatically

// --------------------------------------------------------------------
//              TIN errors
// --------------------------------------------------------------------
#define TIN_OPEN_CIRCUIT    -9999       // Open circuit detected
#define TIN_SHORT_CIRCUIT   9999        // Short circuit detected
#define IS_TIN_VALID(value) ((value) != TIN_OPEN_CIRCUIT && (value) != TIN_SHORT_CIRCUIT)

// --------------------------------------------------------------------
//              TC errors (EQXTC)
// --------------------------------------------------------------------
#define TC_FAULT_OPEN       0x8001      // Thermocouple open circuit
#define TC_FAULT_SHORT_GND  0x8002      // Thermocouple shorted to GND
#define TC_FAULT_SHORT_VCC  0x8004      // Thermocouple shorted to VCC
#define IS_TC_VALID(value) (((value) & 0xFF8000) != 0x8000)        // Macro to check if a Thermocouple (TC) sensor value is valid (we check if error bit or if negative temperature)

// --------------------------------------------------------------------
//              PT errors (EQXPT)
// --------------------------------------------------------------------
#define PT_FAULT_THR_HIGH   0x800080    // PT sensor RTD > High allowed threshold   (Wrong sensor value)
#define PT_FAULT_THR_LOW    0x800040    // PT sensor RTD < Low allowed threshold    (Wrong sensor value)
#define PT_FAULT_REFIN_LOW  0x800020    // PT sensor REF under expected             (No sensor)
#define PT_FAULT_REFIN_HIGH 0x800010    // PT sensor open circuit or REF over expected  (Open circuit)
#define PT_FAULT_RTDIN_LOW  0x800008    // PT sensor M- or I- open, or damaged RTD sensor   (Open or damaged circuit)
#define PT_FAULT_OVUV       0x800004    // PT sensor Over/Under voltage             (Voltage error)
#define IS_PT_VALID(value) (((value) & 0xFF800000) != 0x800000)      // Macro to check if a PT sensor value is valid (we check error bit or if negative temperature)

// --------------------------------------------------------------------
//              PH range (EQXPH)
// --------------------------------------------------------------------
// A pH probe gives no reading outside pH 0-14, so these mean "check the calibration and the probe", not a
// specific fault: a shorted or open probe usually reads near pH 7. The module also reads above range for the
// first seconds after it starts.
#define PH_RANGE_MIN            0           // pH 0.00, as readPin() reports it (pH x 100)
#define PH_RANGE_MAX            1400        // pH 14.00, as readPin() reports it (pH x 100)
#define PH_FAULT_BELOW_RANGE    -9999       // Reading below PH_RANGE_MIN
#define PH_FAULT_ABOVE_RANGE    9999        // Reading above PH_RANGE_MAX
#define IS_PH_VALID(value) ((value) >= PH_RANGE_MIN && (value) <= PH_RANGE_MAX)       // Also false for readPin()'s -1

// --------------------------------------------------------------------
//             Relay and analog output module errors (EQXRA)
// --------------------------------------------------------------------
//              System status bits
// General module-level status. Specific bits report the source of the fault.
// GENERAL_FAULT is a summary bit set when any fault bit is active.
#define EQXRA_SYS_STATUS_OK                 0x00
#define EQXRA_SYS_STATUS_SW_WDG_TRIP        0x01
#define EQXRA_SYS_STATUS_RL_WDG_TRIP        0x02
#define EQXRA_SYS_STATUS_AO_WDG_TRIP        0x04
#define EQXRA_SYS_STATUS_SUPPLY_UV          0x08
#define EQXRA_SYS_STATUS_SUPPLY_OV          0x10
#define EQXRA_SYS_STATUS_DAC_ERR            0x20
#define EQXRA_SYS_STATUS_AOUT_FAULT         0x40
#define EQXRA_SYS_STATUS_GENERAL_FAULT      0x80

//              AOUT status bits
// --------------------------------------------------------------------
// One byte [AOUT2 status << 4 | AOUT1 status]:
// bits 0..3 = AOUT1 status
// bits 4..7 = AOUT2 status

// DEV = abs(target - feedback) > threshold for longer than delay
// OV  = feedback > overvoltage threshold
// SC  = target is meaningfully above zero, but feedback remains near zero

#define EQXRA_AOUT_STATUS_OK                0x00
#define EQXRA_AOUT_STATUS_CH_DEV            0x01
// #define RSRV1                            0x02        // RESERVED
#define EQXRA_AOUT_STATUS_CH_OV             0x04
#define EQXRA_AOUT_STATUS_CH_SC             0x08
#define EQXRA_AOUT_STATUS_CH_NA             0x0F

#define EQXRA_AOUT_STATUS_AO1_SHIFT         0
#define EQXRA_AOUT_STATUS_AO2_SHIFT         4

#define EQXRA_AOUT_STATUS_AO1_MASK          0x0F
#define EQXRA_AOUT_STATUS_AO2_MASK          0xF0
#define EQXRA_AOUT_STATUS_NA                0xFF        // All flags set indicating DAC Not Available

#define EQXRA_AOUT_STATUS_AO1(status)            (((status) & EQXRA_AOUT_STATUS_AO1_MASK) >> EQXRA_AOUT_STATUS_AO1_SHIFT)
#define EQXRA_AOUT_STATUS_AO2(status)            (((status) & EQXRA_AOUT_STATUS_AO2_MASK) >> EQXRA_AOUT_STATUS_AO2_SHIFT)
#define EQXRA_SAOUT_APPLY(aout)                  ((aout & 0x3FFF) | 0x8000)     // Set the apply bit for Sync AOUT mode

// --------------------------------------------------------------------
//             Isolated voltage-presence input module status (EQXHI)
// --------------------------------------------------------------------
//              Frequency quality bits
// Value returned by the quality channels EQXHI_QUALITY_1 - EQXHI_QUALITY_10.
// Bits 0..2 hold the live quality code and bit 7 is the delayed frequency
// deviation error, set once the input has been off target for the configured
// delay (see EQXHI_HAS_DELAYED_FREQ_ERROR()).
// Bits 3..6 are reserved and always read zero.
//
// With monitoring enabled, an AC input inside target +- deviation grades EXCELLENT, GOOD
// or MARGINAL by its distance from the target and the steadiness of its period. An input
// off target grades BAD: a frequency outside the band, DC on an AC target, or an AC signal
// on a DC target. A DC input on a DC target grades GOOD.

#define EQXHI_FREQ_QUALITY_NOT_AVAILABLE    0x00U       // No quality information: the input is absent
#define EQXHI_FREQ_QUALITY_ACQUIRING        0x01U       // Signal present but not measured yet; a signal outside the measurable range stays here
#define EQXHI_FREQ_QUALITY_BAD              0x02U       // Off target (monitoring enabled)
#define EQXHI_FREQ_QUALITY_MARGINAL         0x03U       // On target, near the edge of the band or with an unsteady period
#define EQXHI_FREQ_QUALITY_GOOD             0x04U       // On target
#define EQXHI_FREQ_QUALITY_EXCELLENT        0x05U       // On target, close to it with a steady period
#define EQXHI_FREQ_QUALITY_NOT_MONITORED    0x06U       // Monitoring disabled, input measured or qualified DC; absent reads NOT_AVAILABLE, not yet measured reads ACQUIRING

#define EQXHI_FREQ_QUALITY_BASE_MASK        0x07U       // Live quality code
#define EQXHI_FREQ_QUALITY_DELAYED_ERROR_MASK   0x80U   // Delayed frequency deviation error

/**
 * @brief Extracts the live frequency-quality code from an EQXHI quality channel read.
 *
 * A quality channel packs two independent pieces of information into one byte, so read the
 * channel once and pass the same value to both helpers.
 *
 * @param readPinValue The value returned by `readPin()` on an EQXHI quality channel.
 * @return One of the `EQXHI_FREQ_QUALITY_*` codes.
 *
 * @example
 * @code
 * int q = eqsp32.readPin(EQXHI(1, EQXHI_QUALITY_3));   // Quality of input IN3
 * uint8_t quality = EQXHI_GET_FREQ_QUALITY(q);
 *
 * // Compare codes for equality: NOT_MONITORED (0x06) is numerically above EXCELLENT
 * if (quality == EQXHI_FREQ_QUALITY_GOOD || quality == EQXHI_FREQ_QUALITY_EXCELLENT)
 *     Serial.println("Input is on target");
 *
 * if (EQXHI_HAS_DELAYED_FREQ_ERROR(q))
 *     Serial.println("Input has been off target for the configured delay");
 * @endcode
 */
inline uint8_t EQXHI_GET_FREQ_QUALITY(int readPinValue) { return (uint8_t)((readPinValue) & EQXHI_FREQ_QUALITY_BASE_MASK); }

/**
 * @brief Reports the delayed frequency-deviation error from an EQXHI quality channel read.
 *
 * The error asserts once an input has stayed off target for the configured trigger delay:
 * a frequency outside target ± deviation, DC on an AC target, or an AC signal on a DC
 * target. It clears only after the input has been back on target for the same delay.
 * Each input reports its own error; the target, deviation and delay are set per common
 * group with `configFREQ()`.
 *
 * The error is kept while the input is absent or not yet measured, because neither proves
 * that the signal came back on target. A set bit therefore does not mean the input is
 * present now: read it together with the input state and the quality code. Changing the
 * group's configuration, or setting its deviation to `0`, clears the error at once.
 *
 * @param readPinValue The value returned by `readPin()` on an EQXHI quality channel.
 * @return `true` while the delayed frequency-deviation error is asserted.
 */
inline bool EQXHI_HAS_DELAYED_FREQ_ERROR(int readPinValue) { return ( ((readPinValue) & EQXHI_FREQ_QUALITY_DELAYED_ERROR_MASK) != 0 ); }
// ============================================================================

enum EQ_InitStatus : uint8_t {
    INIT_NOT_STARTED,    // `begin()` has not been called yet.
    INIT_STARTED,        // `begin()` has been called and initialization is still in progress.
    INIT_OK,        // Initialization completed successfully; the EQSP32 core is ready.
    INIT_ERROR      // Initialization finished but one or more errors occurred during startup.
};

enum EQ_TrigMode : uint8_t {
    STATE,
    ON_RISING,
    ON_FALLING,
    ON_TOGGLE
};

// Formats of a QENC terminal pair for configQENC(): what the two terminals carry
enum EQ_QencResolution : int {
    QENC_X1 = 1,            // Encoder signals A and B: one count per signal period
    QENC_X2 = 2,            // Encoder signals A and B: two counts per signal period
    QENC_X4 = 4,            // Encoder signals A and B: four counts per signal period, every edge of A and B (default)
    QENC_PULSE_DIR = 10,    // Pulses on the first terminal, direction on the second (high counts up): one count per pulse
    QENC_UP_DOWN = 11       // Pulses on the first terminal count up, pulses on the second count down: one count per pulse
};

enum EQ_EthernetStatus : uint8_t {
    EQ_ETH_DISCONNECTED  = 0,   // Ethernet cable disconnected
    EQ_ETH_CONNECTED,           // Online
    EQ_ETH_PLUGGED_IN,          // Plugged in, not yet online
    EQ_ETH_STOPPED
};

#if EQSP32_IOT_ENABLED
enum EQ_WifiStatus : uint8_t {
    EQ_WF_DISCONNECTED  = 0,
    EQ_WF_CONNECTED,
    EQ_WF_RECONNECTING,
    EQ_WF_SCANNING
};

enum EQ_MQTTBrokerStatus : uint8_t {
    EQ_MQTT_DISCONNECTED  = 0,   // No connection with broker, not trying
    EQ_MQTT_CONNECTED,           // Connected on MQTT broker
    EQ_MQTT_CONNECTING,          // No connection with broker, system is trying to connect
    EQ_MQTT_NO_INIT = 0xFF       // MQTT has not been setup
};

enum EQ_BleStatus : uint8_t {
    EQ_BLE_DISCONNECTED = 0,   // BLE initialized, NOT connected, and NOT advertising
    EQ_BLE_CONNECTED,          // BLE client connected, but NO active notification subscription
    EQ_BLE_ADVERTISING,        // BLE advertising and discoverable
    EQ_BLE_SUBSCRIBED,         // BLE client connected and subscribed to notifications
    EQ_BLE_NO_INIT = 0xFF      // BLE NOT initialized or NOT managed by EQSP32 library
};

// EQSP32Configs.bleBroadcastingMins: the library does not start Bluetooth at begin(), and the BOOT button and the
// maintenance web page do not start it. The program starts it with startBle() and stops it with stopBle().
#define EQ_BLE_MANUAL   -1
#endif

enum EQ_WeekDay : uint8_t {
    EQ_SUNDAY = 0,
    EQ_MONDAY,    // 1
    EQ_TUESDAY,   // 2
    EQ_WEDNESDAY, // 3
    EQ_THURSDAY,  // 4
    EQ_FRIDAY,    // 5
    EQ_SATURDAY   // 6
};

// Time zones for setTimezone(): POSIX TZ strings, the format of the Arduino core's configTzTime().
// Format: STD offset [DST [,start,end]]. The offset is the hours WEST of UTC, so UTC+2 is written "-2".
// start/end: Mm.w.d[/hour] = month, week (5 = last), weekday (0 = Sunday), local hour of the switch (default 2).
// Strings for other places: the POSIX table of the IANA time zone database (for example the zones.csv of the
// posix_tz_db project).
#define EQ_TZ_UTC               "UTC0"                              // UTC, no daylight saving
#define EQ_TZ_CENTRAL_EUROPE    "CET-1CEST,M3.5.0,M10.5.0/3"        // Germany, France, Italy, Spain, Netherlands, Poland, ...
#define EQ_TZ_EASTERN_EUROPE    "EET-2EEST,M3.5.0/3,M10.5.0/4"      // Greece, Cyprus, Romania, Bulgaria, Finland, ...
#define EQ_TZ_UK                "GMT0BST,M3.5.0/1,M10.5.0"          // United Kingdom (Ireland and Portugal keep the same clock time)
#define EQ_TZ_US_EASTERN        "EST5EDT,M3.2.0,M11.1.0"            // New York, Toronto
#define EQ_TZ_US_PACIFIC        "PST8PDT,M3.2.0,M11.1.0"            // Los Angeles, Vancouver
#define EQ_TZ_POSIX_MAX_LEN     64                                  // The longest string setTimezone() accepts

// CAN Bus
#define CanMessage      twai_message_t

enum CanBitRates
{
    CAN_25K = 0,    // Enumerator for 25 kbps
    CAN_50K,        // Enumerator for 50 kbps
    CAN_100K,       // Enumerator for 100 kbps
    CAN_125K,       // Enumerator for 125 kbps
    CAN_250K,       // Enumerator for 250 kbps
    CAN_500K,       // Enumerator for 500 kbps
    CAN_800K,       // Enumerator for 800 kbps
    CAN_1000K       // Enumerator for 1000 kbps (1 Mbps)
};


enum EQSerialMode {
    RS232,
    RS232_INV,
    RS485_TX,
    RS485_RX,
};

#if !EQSP32_IOT_ENABLED
// EQSP32_Lite: the two no-effect fields below are deprecated. GCC would also warn at the end of this struct (its
// implicit constructor and copy use them) wherever an EQSP32Configs is made; only a program that sets one should.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
typedef struct
{
#if EQSP32_IOT_ENABLED
    std::string mqttBrokerIp = "homeassistant.local";
    int mqttBrokerPort = 1883;          // 1883: plain MQTT. 8883: MQTT over TLS
    std::string mqtt_broker_ca = "";    // CA certificate (PEM) for port 8883. Empty on 8883: the link is encrypted, but the broker's certificate is not checked
    std::string devSystemID = "";        // Developer system ID (assigned by the system's developer, hardcoded by developer, READ ONLY access by external app)
#endif
    std::string userDevName = "";        // Device name (assigned by the end user, default value assigned on first flash, user has READ/WRITE access). EQSP32_Lite: the Ethernet host name
#if EQSP32_IOT_ENABLED
    std::string wifiSSID = "";          // (Optional) Default network SSID
    std::string wifiPassword = "";      // (Optional) Default network password
#endif
    std::string staticIP = "0.0.0.0";   // (Default) (Optional) Ethernet static IP; leave as 0.0.0.0 to use DHCP. EQSP32: applies with disableErqosIoT = true. EQSP32_Lite: always applies
    std::string gateway = "0.0.0.0";
    std::string subnet = "0.0.0.0";
    std::string DNS = "0.0.0.0";
    bool relaySequencer = false;
#if EQSP32_IOT_ENABLED
    bool mqttDiscovery = false;
    bool disableErqosIoT = false;
    bool disableArduinoOTA = false;     // (Optional) true: Arduino OTA does not start. No program update from the IDE's network port, and the unit does not answer to <name>.local (mDNS). About 7 KB more free RAM. With disableErqosIoT == true it is always off
    bool disableMaintenancePage = false; // (Optional) true: the maintenance web page does not start. Nothing answers on port 8000: no page, no program upload, no restart or Bluetooth start from the page. About 1.5 KB more free RAM; with disableArduinoOTA also true, about 14 KB in all. With disableErqosIoT == true it is always off
    bool disableNetSwitching = false;
    bool disableSystemMQTTEntities = false; // (Optional) Set to true to disable the automatic publication and update of system entities (In/Out supply voltages, heartbeat, uptime, signal strength); any of these may be implemented in the developer's code
    bool mqttAutoUpdateStateFromCommand = true; // When enabled, for every received MQTT command topic the system will automatically update/publish the received value to the corresponding state topic. When disabled, the state topic of the entity is only updated by calling the corresponding update function ex. updateControl_Switch().
    int bleBroadcastingMins = 3;        // Only if disableErqosIoT == false. BLE will broadcast for these many mins before turning off (setting to 0 makes BLE always available). If BLE turns off, pressing the BOOT button or webserver access (not with disableMaintenancePage) is needed to reenable it. EQ_BLE_MANUAL: Bluetooth stays off (about 64 KB more free RAM) until the program calls startBle(); the program alone starts and stops it, and the BOOT button is free for the program
#else
    // EQSP32_Lite: kept so a program written for EQSP32 builds unchanged. They have no effect, and setting them gives a
    // compiler warning: Lite has no IoT core, and it never starts or stops Wi-Fi.
    [[deprecated("EQSP32_Lite has no IoT core: disableErqosIoT has no effect")]] bool disableErqosIoT = true;
    [[deprecated("EQSP32_Lite never starts or stops Wi-Fi: disableNetSwitching has no effect")]] bool disableNetSwitching = true;
#endif
} EQSP32Configs;
#if !EQSP32_IOT_ENABLED
#pragma GCC diagnostic pop
#endif


class EQ_Private;       // Forward declaration of the nested private class


#if ESP_ARDUINO_VERSION_MAJOR > 2
#undef Serial  // 🛡️ protect the header itself
#endif

/**
 * @brief EQSP32 ESP32-based Industrial IoT PLC Controller.
 *
 * The EQSP32 class is the main interface for configuring, controlling, and monitoring
 * the EQSP32 Industrial IoT controller.
 *
 * It provides APIs for:
 * - System initialization and lifecycle management (see `begin()`)
 * - Configuring and controlling onboard ADIO pins (digital/analog and special modes)
 * - Interfacing with EQX expansion modules (e.g., EQXIO, EQXAI, EQXPH, EQXTC, EQXPT, EQX2G)
 * - Industrial communication interfaces (RS232, RS485, CAN bus)
 * - Device/network status accessors (Wi-Fi/Ethernet state, IP address, device name/ID)
 * - Integrated MQTT device interfacing for platforms such as Home Assistant / Node-RED
 *   (MQTT topic handling and discovery are managed internally by the library)
 *
 * The EQSP32 library can manage Wi-Fi and BLE provisioning (via EQConnect) and runs
 * background system tasks required for connectivity and device services. In typical
 * applications, user code should not initialize Wi-Fi manually unless the internal IoT
 * core is explicitly disabled using `EQSP32Configs::disableErqosIoT`.
 *
 * @note
 * It is mandatory to call `begin()` before using any other EQSP32 functionality.
 *
 * @example
 * @code
 * #include <EQSP32.h>
 *
 * EQSP32 eqsp32;
 *
 * void setup() {
 *     EQSP32Configs configs;
 *
 *     // MQTT broker configuration (defaults shown)
 *     configs.mqttBrokerIp   = "homeassistant.local";
 *     configs.mqttBrokerPort = 1883;
 *     configs.mqtt_broker_ca = "";              // Optional CA certificate for port 8883 (empty: encrypted, broker not verified)
 *
 *     // Device identity (optional)
 *     configs.devSystemID = "SYSTEM_ID";        // Developer/system identifier
 *     configs.userDevName = "Device Name";      // User-visible device name
 *
 *     // Optional Wi-Fi defaults (can also be provisioned via EQConnect)
 *     configs.wifiSSID     = "YourSSID";
 *     configs.wifiPassword = "YourPassword";
 *
 *     // Optional static IP (leave "0.0.0.0" to use DHCP)
 *     configs.staticIP = "0.0.0.0";
 *     configs.gateway  = "0.0.0.0";
 *     configs.subnet   = "0.0.0.0";
 *     configs.DNS      = "0.0.0.0";
 *
 *     // Features / behavior
 *     configs.relaySequencer      = true;       // Default false
 *     configs.mqttDiscovery       = true;       // Default false
 *     configs.disableErqosIoT     = false;      // Default false (library manages Wi-Fi/BLE)
 *     configs.disableNetSwitching = false;      // Default false
 *
 *     // BLE advertising window (only used when disableErqosIoT == false)
 *     configs.bleBroadcastingMins = 3;          // 0 = always advertise, default 3 minutes, EQ_BLE_MANUAL = the program starts it (startBle())
 *
 *     // Program updates over the network (only used when disableErqosIoT == false)
 *     configs.disableArduinoOTA      = false;   // Default false; true = no Arduino OTA and no <name>.local
 *     configs.disableMaintenancePage = false;   // Default false; true = no maintenance web page (port 8000)
 *
 *     eqsp32.begin(configs, true);              // true enables verbose debug logs
 * }
 *
 * void loop() {
 *     // User application logic
 *     delay(10);
 * }
 * @endcode
 */
class EQSP32 {
public:
    HardwareSerial& Serial;  // Reference to Serial2

    EQSP32();
    ~EQSP32();

        // Main EQ initialization
    /**
     * @brief Initializes the EQSP32 core and starts required background services.
     *
     * Call this once before using hardware I/O and runtime services. pinName()
     * can register names before begin(); beginHil() must select HIL before begin().
     *
     * What `begin()` does (high level):
     * - Initializes internal drivers and peripherals used by the library (I/O, comms, etc.).
     * - Places onboard ADIO pins into a safe default state (Digital Input) until the user configures them.
     * - Initializes serial interfaces used by EQSP32 (e.g., Serial2 reference in the class, and default comm setup).
     * - Starts the EQSP32 internal system/background tasks required for runtime services and module handling.
     *
     * Networking / IoT core behavior:
     * - If `EQSP32Configs::disableErqosIoT == false` (default), the library may manage connectivity services
     *   such as Wi-Fi/BLE provisioning (EQConnect workflow), network switching, and MQTT interfacing
     *   (including discovery when enabled).
     * - If `disableErqosIoT == true`, those internal IoT services are disabled, and the user application
     *   is responsible for any external networking behavior it needs.
     * - OTA updates: with the IoT core on, the unit takes a new program over the network from Arduino OTA
     *   (the IDE's network port, the device name) and from the maintenance web page (`http://<unit IP>:8000`).
     *   The program can switch either one off: `EQSP32Configs::disableArduinoOTA`, `EQSP32Configs::disableMaintenancePage`.
     *   NOTE: During an OTA update, any secure MQTT connection (TLS) is closed. A restart will be needed to start it again.
     *   A successful update restarts the unit. After a failed update the unit keeps running the current program,
     *   and the update can be tried again.
     *
     * @param eq_configs Optional startup configuration (MQTT broker, device identity, Wi-Fi defaults,
     *                   static IP settings, feature flags such as relay sequencer, discovery, etc.).
     *                   If omitted, defaults from the struct are used.
     * @param verboseEnabled Enable verbose debug logs printed to Serial.
     *
     * @note
     * - Create only one `EQSP32` instance in your program and reuse it. Multiple instances can conflict
     *   due to shared hardware resources and background tasks.
     * - Call `initStatus()` if you have other tasks that might run concurrently and need to gate logic
     *   until initialization has finished.
     *
     * @example
     * @code
     * #include <EQSP32.h>
     *
     * EQSP32 eqsp32;
     *
     * void setup() {
     *   EQSP32Configs cfg;
     *   cfg.devSystemID = "SYSTEM_ID";
     *   cfg.userDevName = "Device Name";
     *   cfg.mqttBrokerIp = "homeassistant.local";
     *   cfg.mqttBrokerPort = 1883;
     *   cfg.mqttDiscovery = true;
     *   cfg.relaySequencer = true;
     *
     *   // Optional Wi-Fi defaults (can also be provisioned via EQConnect)
     *   cfg.wifiSSID = "YourSSID";
     *   cfg.wifiPassword = "YourPassword";
     *
     *   eqsp32.begin(cfg, true);   // true enables verbose logs
     * }
     *
     * void loop() {
     *   // Your application logic
     * }
     * @endcode
     */
    void begin(EQSP32Configs eq_configs = {}, bool verboseEnabled = false);

    /**
     * @brief Initializes the EQSP32 core (convenience overload).
     *
     * Equivalent to calling `begin(EQSP32Configs{}, verboseEnabled)`.
     *
     * @param verboseEnabled Enable verbose debug logs printed to Serial.
     */
    void begin(bool verboseEnabled);

    /**
     * @brief Enables Hardware-in-the-Loop (HIL) test mode.
     *
     * HIL allows an external tester to run the real user sketch without real sensors
     * or expansion-module inputs. The sketch remains unchanged: normal APIs such as
     * readPin(), readUserButton(), pinValue(), getLocalHour(), getLocalMins(), etc.
     * are still used.
     *
     * Call this before begin(). A call after begin() is refused and changes nothing.
     *
     * Output mode, selected here and fixed until reboot:
     * - beginHil() or beginHil(true)   Safe: the real outputs stay off. The sketch runs as usual and
     *                                  readPin() on an output returns the value the sketch set.
     * - beginHil(false)                Live: the outputs switch as in a normal run.
     *
     * Safe mode covers the main unit terminals in POUT and RELAY mode, the EQXIO pins in POUT
     * and RELAY mode, and the EQXRA relays and analog outputs. A pin that the sketch drives
     * itself after getPin() is not covered. The EQXRA status and feedback channels stay real
     * measurements: in safe mode the feedback voltage reads the real output, 0 V.
     *
     * Forcing from EQMonitor (see readPin()) is not available in a HIL run, safe or live: the HIL
     * has control of the pin values, and EQMonitor's force commands are refused with the HIL mode
     * as the reason.
     *
     * In HIL mode, test data is sent over USB Serial using text frames terminated by
     * newline:
     *
     * Commands:
     * -!EQ.1=1                         Set main EQ input pin 1
     * -!EQ.9=1234                      Set the position of an encoder pair in QENC mode (either pin of the pair, negative values allowed)
     * -!BTN=1                          Press the simulated user/BOOT button; use 0 to release
     * -!XIO.1.3=1                      Set EQXIO module 1, pin 3 input state
     * -!XAI.1.2=2450                   Set EQXAI module 1, channel 2 returned value
     * -!XTC.1.1=235                    Set EQXTC module 1, channel 1 returned value
     * -!XPT.1.1=2415                   Set EQXPT module 1, channel 1 returned value
     * -!XPH.1.1=700                    Set EQXPH module 1 pH returned value
     * -!XHI.1.3=1                      Set EQXHI module 1, stable input channel 3 (1-10, value 0/1)
     * -!XHI.1.12=4                     Set EQXHI module 1, quality channel 12 (11-20, EQXHI_FREQ_QUALITY_* value)
     * -!XHI.1.23=500                   Set EQXHI module 1, frequency channel 23 (21-30, Hz * 10, 500 = 50.0 Hz)
     * -!TIME=2026-06-13T08:00:00       Set ESP32 system time
     * -!TIMERS=1000                    Advance EQTimer objects by 1000 ms
     * -!ECHO=1                         Enable command echo; use 0 to disable
     * -!RST                            Restart the device
     *
     * Queries:
     * -?EQ.1                           Read main EQ pin 1
     * -?BTN                            Read simulated user/BOOT button state
     * -?XAI.1.2                        Read EQXAI module 1, channel 2
     * -?TIME                           Read current system time
     * -?STATUS                         Read active HIL command/query buffer status
     *
     * Multiple items may be separated with '/':
     * -!EQ.1=1/XIO.1.3=0/XAI.1.2=2450
     * -?EQ.1/XAI.1.2/TIME
     *
     * Periodic frames use #period_ms:
     * -?#500/EQ.1/XAI.1.2              Query every 500 ms
     * -!#1000/EQ.1=1                   Apply command every 1000 ms
     * -!#250/TIMERS=750                Run EQTimer time at about 4x speed
     * -!#1000/TIMERS=3000              Run EQTimer time at about 4x speed
     *
     * The periodic frame period must be greater than zero. Periods below
     * HIL_MIN_PERIOD_MS are clamped to HIL_MIN_PERIOD_MS.
     *
     * TIMERS adds virtual elapsed time in milliseconds on top of real elapsed time.
     * It affects EQTimer objects, but internal EQSP32 system timers are unaffected.
     *
     * The following periodic commands both simulate approximately 4x EQTimer speed,
     * but use different sampling intervals:
     * -!#250/TIMERS=750                250 ms sampling interval
     * -!#1000/TIMERS=3000              1000 ms sampling interval
     *
     * Send "-!" to clear the command buffer and "-?" to clear the query buffer.
     * 
     * HIL overrides input and sensor values only. Output reads still return the
     * normal EQSP32 output cache set by pinValue(). EQXRA and EQX2G are not
     * input-injected.
     *
     * BTN uses semantic button values: 1 is pressed and 0 is released. Its
     * state starts released and remains unchanged until another BTN command or
     * a reboot. BTN affects readUserButton() only; it does not trigger the
     * internal BLE or network-reset BOOT-button actions.
     *
     * Uninitialized HIL sensor values default to -1.
     *
     * @param safeMode true (default) selects the safe output mode, false selects the live output mode.
     * @return true if HIL mode was enabled, false if begin() was already called.
     */
#if EQSP32_IOT_ENABLED
    bool beginHil(bool safeMode = true);
#endif

    /**
     * @brief Retrieves the current initialization status of the EQSP32 core.
     *
     * This function reports the state of the internal EQSP32 startup sequence
     * that begins when `begin()` is called.
     *
     * Before `begin()` is invoked, this function always returns `INIT_NOT_STARTED`.
     * While `begin()` is actively executing, the state becomes `INIT_STARTED`,
     * which is only observable if queried from another task running concurrently.
     * Once `begin()` exits, the state transitions to either `INIT_OK` or
     * `INIT_ERROR`.
     *
     * In typical applications, all user logic and tasks are started after
     * `eqsp32.begin()` completes. In these cases, only `INIT_NOT_STARTED`
     * (before `begin()`) and `INIT_OK` (after `begin()`) will normally be seen.
     * The `INIT_STARTED` state exists primarily for advanced use cases where
     * other tasks need to monitor EQSP32 initialization asynchronously.
     *
     * Returned values:
     * - `INIT_NOT_STARTED`: `begin()` has not been called yet.
     * - `INIT_STARTED`: Initialization is currently in progress.
     * - `INIT_OK`: Initialization completed successfully; the EQSP32 core is ready.
     * - `INIT_ERROR`: Initialization finished but one or more errors occurred.
     *
     * @return The current EQSP32 initialization status as an `EQ_InitStatus` value.
     *
     * @note
     * - This function is non-blocking and may be called repeatedly.
     * - It is recommended to start user logic and additional tasks only after
     *   `eqsp32.begin()` has completed.
     */
    EQ_InitStatus initStatus();


    // Only for self-testing, NOT to be used by the user
#if EQSP32_IOT_ENABLED
    void beginTest(std::string command);
#ifdef PRODUCTION_TEST_FW
    void beginEQXMTesting(std::string command);
#else
    void beginEQXMTesting(std::string command) __attribute__((error("beginEQXMTesting() requires PRODUCTION_TEST_FW. Define PRODUCTION_TEST_FW before using this function.")));
#endif
#endif


    /**
     * @brief DEPRECATED
     */
    bool isLocalPin(uint32_t idMaskCode);


    /**
     * @brief Checks if a given pin identifier corresponds to an expansion module pin/channel.
     *
     * This function determines whether the provided encoded pin/channel identifier refers to an EQX expansion module rather than the EQSP32 main unit.
     *
     * @param idMaskCode The encoded pin/channel identifier to check.
     *
     * @return `true` if the identifier refers to an EQX expansion-module pin/channel; otherwise `false`.
     *
     * @example
     * @code
     * uint32_t pinCode = EQXIO(1, EQXIO_PIN_3);  // EQXIO module 1, pin 3
     *
     * if (eqsp32.isExpModulePin(pinCode)) {
     *     Serial.println("The pin/channel is on an expansion module.");
     * } else {
     *     Serial.println("The pin/channel is on the EQSP32 main unit.");
     * }
     * @endcode
     */
    bool isExpModulePin(uint32_t idMaskCode);


    /**
     * @brief Checks whether a specific EQX expansion module is detected on the system.
     * 
     * This function allows you to check if a particular EQSP32 expansion module (EQX) is currently connected and recognized
     * by the EQSP32 controller. It verifies the presence of the module based on the provided `moduleCode`, which should
     * be constructed using the appropriate macros like `EQXTC(idx)`, `EQXPH(idx)`, `EQXIO(idx, pin)`, etc.
     * 
     * @param moduleCode The encoded module identifier. Use macros like `EQXPH(idx)`, `EQXTC(idx)`, `EQXIO(idx, pin)` to generate this value.
     *                  The `idx` argument must be in the range 1–15. Index 0 is not valid and should not be used.
     * 
     * @return true if the module is detected and properly initialized, false otherwise.
     * 
     * @note
     * - The EQSP32 system supports up to 15 expansion modules of each type.
     * - Indexing is 1-based, meaning the first module uses index 1.
     * - Indexing is per module type, not based on physical daisy-chain order.
     *   For example, if you have 2 EQXPH modules and 2 EQXIO modules connected in any order,
     *   the first detected pH module will be `EQXPH(1)` and the second will be `EQXPH(2)`, regardless of where the EQXIO modules are placed.
     *   Likewise, the first detected IO module will be `EQXIO(1)` and the second `EQXIO(2)`, even if they appear later in the chain physically.
     * 
     * @example
     * @code
     * if (eqsp32.isModuleDetected(EQXPH(1))) {
     *     Serial.println("pH module 1 detected.");
     * } else {
     *     Serial.println("ph module 1 NOT detected.");
     * }
     * @endcode
     */
    bool isModuleDetected(uint32_t moduleCode);


    /**
     * @brief Checks whether the onboard SX1262 LoRa module is available and ready for use.
     *
     * This function reports the result of the internal LoRa initialization process
     * performed during `eqsp32.begin()`. It returns `true` only if an SX1262-based
     * LoRa module was successfully detected, its variant was identified, and the
     * module was initialized correctly.
     *
     * If this function returns `false`, LoRa functionality is not available and
     * calls to `eqsp32LoRa.begin()` or other LoRa operations should be avoided.
     *
     * @return `true` if the SX1262 LoRa module is available and ready for use;
     *         `false` otherwise.
     *
     * @note
     * - This function reflects the LoRa initialization status established during
     *   `eqsp32.begin()`.
     * - Supported SX1262 variants are automatically detected by the library.
     * - A return value of `false` may indicate that no supported LoRa module is
     *   installed, the module could not be identified, or initialization failed.
     *
     * @example
     * @code
     * eqsp32.begin();
     *
     * if (eqsp32.isLoRaAvailable()) {
     *     int16_t state = eqsp32LoRa.begin();
     *
     *     if (state == RADIOLIB_ERR_NONE) {
     *         Serial.println("LoRa ready.");
     *     }
     * } else {
     *     Serial.println("LoRa module not available.");
     * }
     * @endcode
     */
#if EQSP32_IOT_ENABLED
    bool isLoRaAvailable();
#endif


    /**
     * @brief Retrieves the corresponding ESP32 pin number for a given EQSP32 pin index.
     * 
     * This function maps a high-level EQSP32 pin index to the actual ESP32 GPIO number or peripheral pin.
     * It supports mapping for ADIO pins, RS232, RS485, and CAN bus pins. For ADIO pins, it sets the pin mode to CUSTOM.
     * For serial communication pins (RS232 and RS485), it configures the hardware appropriately to support the respective RS232 or RS485 protocol.
     * For CAN pins, it returns the native ESP32 pin mapped on the CAN driver and deinitializes the CAN peripheral. It is up to the user to initialize the CAN peripheral based on their needs.
     *
     * Continuous (DMA) ADC sampling on an ADIO pin: terminals 1-8 are ESP32-S3 ADC1 channels, and the library itself
     * uses ADC1 for its analog pin modes and for the supply monitoring. Use the ESP-IDF continuous ADC API
     * (`adc_continuous_new_handle()`, `adc_continuous_config()`, `adc_continuous_start()`, `adc_continuous_read()`),
     * started after `begin()` on terminals taken with this function. Arduino's `analogContinuous()` cannot start while
     * the library runs: Arduino-ESP32 core 3 refuses continuous mode while ADC1 pins are set up for single reads, and the
     * library always has some. Starting a capture before `begin()` does not help either: `begin()` sets every terminal
     * pin, which stops it.
     * An application that starts a continuous capture takes ADC1 from the library. The library detects it and releases
     * ADC1 for the rest of the run: it stops every internal ADC read, switches every terminal 1-8 in `AIN`, `RAIN`, `CIN`,
     * `TIN` and, on hardware v1.2, `DIN` and `SWT` to `CUSTOM` (they read `-1`; a `CIN` shunt leaves the circuit), stops the
     * supply monitoring (`readInputVoltage()` and `readOutputVoltage()` return `-1`) and keeps the under/over-voltage flags
     * as they were. Nothing resumes when the DMA stops; a reboot restores normal operation. One system message announces
     * the release when verbose output is enabled. One-shot reads (`analogRead()`, `analogReadMilliVolts()`) on a `CUSTOM`
     * pin do not trigger this and work alongside the library.
     *
     * Start the continuous capture from `setup()`, `loop()` or a task running on core 1, where the library's system
     * manager also runs. A start issued from a task on core 0 can overlap one of the library's own ADC reads in time,
     * and a read that lands inside `adc_digi_start()` leaves the capture frozen until the application stops and
     * restarts the driver. From core 1 the library detects the start before it can read, so the capture comes up clean.
     *
     * Pulse-counter hardware (PCNT) in your own code: terminals 9-16 can feed the four PCNT units of the ESP32-S3, and
     * the library uses those units for its `PCC` pins and `QENC` pairs, one each, from unit 3 downward. Your own PCNT
     * code (the `pcnt_*` API, or an encoder library built on it) can run next to them on a `getPin()` terminal:
     * - Use a unit that no `PCC` pin or `QENC` pair uses. The library never takes a unit your code has already set
     *   up. If your code sets up a unit that a `PCC` pin or a `QENC` pair is using, the library releases that pin or
     *   pair: it becomes `DIN`, with one system message when verbose output is enabled, and the unit stays as your
     *   code set it.
     * - A unit your code has set up counts as in use until your code switches its count modes off (`pcnt_set_mode()`
     *   with `PCNT_COUNT_DIS` for both edges of each channel it used). Until then the library has one counter fewer.
     * - Read your counter by polling. The PCNT interrupt has one owner. While any pin is in `PCC` or `QENC` it is the
     *   library's, and `pcnt_isr_service_install()` or `pcnt_isr_register()` fails. If your code installs the
     *   interrupt first, `pinMode()` returns `false` for `PCC` and `QENC`. The library gives the interrupt back when
     *   its last `PCC` pin or `QENC` pair is released.
     *
     * @param pinIndex The index of the EQSP32 pin (e.g., EQ_RS232_TX, EQ_RS485_RX).
     * Master/Slave and Expansion module masks are handled automatically.
     * @return The corresponding ESP32 pin number if the pin is valid, or -1 if the pin index does not match any known configuration.
     * 
     * @example
     * @code
     * int rs232Tx = eqsp32.getPin(EQ_RS232_TX); // Gets the ESP32 pin number for RS232 transmission.
     * int rs232Rx = eqsp32.getPin(EQ_RS232_RX); // Gets the ESP32 pin number for RS232 transmission.
     * @endcode
     */
    int getPin(int pinIndex);


        // EQ pin configurations
    /**
     * @brief Sets the mode for an EQSP32 main-unit pin or supported EQX expansion-module channel.
     *
     * This function configures a pin/channel for one of the available `EQ_PinMode` modes.
     * Supported modes depend on the selected pin/channel, hardware version, and installed expansion module.
     *
     * Supported mode categories:
     *
     * General I/O modes:
     * - `DIN`: Digital input. Used by EQSP32 main pins and supported EQX digital-input channels.
     * - `AIN`: Analog voltage input. On the EQSP32 main unit this is available on pins 1–8; also used by supported analog-input expansion modules.
     * - `CIN`: Current input, 0-21 mA. A current above 21 mA is tolerated for up to 250 ms, so 2-wire 4-20 mA transmitters can start through their inrush; a longer over-current triggers the protection, `readPin()` returns `CIN_OC_ERROR`, and the input retries automatically. Transmitters that signal a fault with a current above 21 mA are not supported on CIN. Also used by EQX analog-input modules.
     * - `POUT`: Power PWM output. Used by EQSP32 main pins and supported EQX output channels.
     * - `PCC`: Pulse Capture Count input. On the EQSP32 main unit this is available on pins 9–16, with up to four active PCC channels.
     * - `QENC`: Quadrature encoder input on a terminal pair of the EQSP32 main unit. Set it on pin 9, 11, 13 or 15 (signal A); the next pin (signal B) is taken automatically and reports `QENC` as well. Any other pin returns `false`. The four hardware pulse counters are shared with `PCC`, so the call returns `false` when none is free. Setting another mode on either pin of the pair releases the encoder and leaves the other pin in `DIN`. See `configQENC()`.
     *
     * Special I/O modes:
     * - `SWT`: Debounced digital input. Call `configSWT()` after `pinMode()`.
     * - `TIN`: NTC temperature input. On the EQSP32 main unit this is available on pins 1–8. `pinMode()` sets the default thermistor (Beta 3435, 10 kΩ); for another one call `configTIN()` after `pinMode()`. With `begin(true)`, the first `readPin()` of a terminal still on the default thermistor prints one system message as a reminder. `readPin()` returns Celsius × 10.
     * - `RELAY`: Relay-optimized POUT mode. Call `configRELAY()` after `pinMode()`.
     * - `RAIN`: Relative analog input. On the EQSP32 main unit this is available on pins 1–8 and returns 0–1000 relative to 5V VOut.
     *
     * EQX module-specific modes:
     * - `AOUT`: Analog voltage output, used by supported analog-output expansion modules such as EQXRA.
     * - `SAOUT`: Synchronized analog voltage output, used by supported analog-output expansion modules such as EQXRA.
     * - `PH`: pH measurement mode, used by EQXPH.
     * - `TC`: Thermocouple temperature mode, used by EQXTC.
     * - `PT100_24W`: PT100 RTD mode for 2-wire / 4-wire configurations, used by EQXPT.
     * - `PT100_3W`: PT100 RTD mode for 3-wire configuration, used by EQXPT.
     *
     * @param pinIndex The EQSP32 pin index or encoded EQX channel code. Master/Slave and expansion-module masks are handled automatically.
     * @param mode The mode to set for the pin/channel. Unsupported mode/pin combinations return `false`.
     * @param freq Deprecated and ignored. Use `configPOUTFreq()` to set the shared POUT/RELAY PWM frequency.
     *
     * @return `true` if the mode was applied successfully; `false` if the pin/channel is invalid, unsupported, unavailable, or the requested mode is not allowed.
     *
     * @note Some expansion-module channels have a fixed function and cannot be reconfigured. EQXHI is one: its physical inputs accept `DIN`, which is
     * what they already are, so the call succeeds without changing anything, and every other mode is rejected. Its virtual quality and frequency channels reject all modes.
     * @note A mode change ends a force from EQMonitor on that pin (see `readPin()`), on both pins of a `QENC` pair. `pinMode()` is never refused because of a force, and a call with the mode the pin already has keeps the force.
     *
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_3, AIN);              // Main-unit analog input
     * eqsp32.pinMode(EQ_PIN_12, PCC);             // Main-unit pulse counter input
     * eqsp32.pinMode(EQXAI(1, 1), CIN);           // EQXAI channel 1 current input, if supported
     * eqsp32.pinMode(EQXRA(1, EQXRA_AO_1), AOUT); // EQXRA analog output
     * @endcode
     */
    bool pinMode(int pinIndex, EQ_PinMode mode, int freq = 500);

    /**
     * @brief Sets a sketch-defined name for a main-unit or EQX pin.
     *
     * Uses the same pin identifiers as pinMode(): 1-16, EQ_PIN_n, or an EQX
     * family/instance/channel code. Only physical pins take a name: the 16
     * main-unit terminals and the pins of the seven I/O module families (for
     * example EQXHI pins 1-10, EQXRA relays 1-8 and analog outputs 9-10).
     * Virtual channels, such as the EQXHI quality and frequency channels or the
     * EQXRA feedback and status channels, are refused.
     * Names are independent of the pin mode and copied into a shared library
     * table in RAM, like the pin state. They remain until replaced; reboot
     * starts with no names. No name is written to flash or to a module.
     *
     * Optionally call once per named pin in setup(), before or after begin().
     * Leave out the call for pins that need no name. A valid module pin can be named before it is
     * discovered or while disconnected. Module identity uses the instance number
     * within its family, as the EQX macros do, not its physical chain position.
     * Mode changes and reconnects keep names. Each terminal of a QENC pair has
     * its own name. Remote slave pins and getPin()-only peripheral pins are not supported.
     *
     * @param pinIndex Main-unit pin or encoded EQX channel identifier.
     * @param name Null-terminated UTF-8 text, at most EQ_PIN_NAME_MAX_BYTES (64)
     *             bytes excluding the terminating zero. Text must not be empty.
     * @return true if accepted. false for an invalid identifier, null pointer, empty text,
     *         invalid UTF-8, control characters, oversized text, or allocation
     *         failure. Rejection retains the previous name; text is never truncated.
     *
     * @note Available in full and Lite builds. In the full build EQConnect can
     *       request names separately; names are not part of periodic telemetry.
     *
     * @code
     * eqsp32.pinName(EQ_PIN_3, "Tank level");
     * eqsp32.pinName(EQXIO(1, 3), "Pump 1");
     * eqsp32.pinName(EQXRA(2, EQXRA_AO_1), "Valve demand");
     * @endcode
     */
    bool pinName(int pinIndex, const char* name);


    /**
     * @brief Reads the current mode of an EQSP32 main-unit pin or supported EQX expansion-module channel.
     *
     * This function returns the currently configured `EQ_PinMode` for the selected pin/channel.
     *
     * @param pinIndex The EQSP32 pin index or encoded EQX channel code to check.
     *
     * @return The current `EQ_PinMode`, such as `DIN`, `AIN`, `CIN`, `PCC`, `QENC` (on both pins of an encoder pair), `POUT`, `AOUT`, `SAOUT`, `SWT`, `TIN`, `RELAY`, `RAIN`, `PH`, `TC`, `PT100_24W`, `PT100_3W`,
     * or `NO_MODE` if the pin/channel is invalid, unavailable, unsupported, or not configured.
     *
     * @note Virtual channels return `INIT_NA`. These are channels that carry a measured or diagnostic value rather than
     * representing a physical terminal, so they have no pin mode at all. Examples are the EQXHI quality and frequency channels
     * `EQXHI_QUALITY_1` - `EQXHI_QUALITY_10` and `EQXHI_FREQ_1` - `EQXHI_FREQ_10`, and the EQXRA feedback and status channels such as `EQXRA_AOFB_1`,
     * `EQXRA_RL_SUPPLY`, `EQXRA_SYSSTAT` and `EQXRA_AOSTAT`. Test for `INIT_NA`, not `NO_MODE`, when checking these.
     *
     * @example
     * @code
     * EQ_PinMode mode = eqsp32.readMode(EQ_PIN_3);
     *
     * if (mode == AIN) {
     *     Serial.println("Pin is configured as analog input.");
     * }
     *
     * EQ_PinMode eqxMode = eqsp32.readMode(EQXAI(1, 1));
     *
     * if (eqxMode == CIN) {
     *     Serial.println("EQXAI channel is configured as current input.");
     * }
     * @endcode
     */
    EQ_PinMode readMode(int pinIndex);


    /**
     * @brief Sets the commanded output value for an EQSP32 main-unit output pin or supported EQX expansion-module output channel.
     *
     * This function writes an output command to a pin/channel that was previously configured with `pinMode()`. The meaning and valid range of `value` depend on the configured output mode and selected hardware.
     *
     * EQSP32 main-unit outputs are open-drain / low-side pull-down outputs. In `POUT` and `RELAY` modes, the output switches the connected load to GND using PWM or ON/OFF control; it does not drive a push-pull voltage output.
     *
     * Typical value ranges:
     * - `POUT`: low-side PWM duty command, 0–1000 representing 0–100%.
     * - `RELAY`: relay power command, 0–1000. The initial power is set by `pinValue()`, then `configRELAY()` controls the drop to hold power after the derate delay.
     * - `AOUT`: analog output target voltage in millivolts, typically 0–10000 mV on supported EQX analog-output modules.
     * - `SAOUT`: synchronized analog output target voltage in millivolts, typically 0–10000 mV on supported EQX analog-output modules.
     * - Digital or relay-style EQX outputs: 0 means OFF; non-zero means ON, where supported. PWM-capable EQX outputs use the mode-specific value range.
     *
     * Two input modes also take a value:
     * - `PCC` with a running total (`configPCC()` with `clearOnRead` set to `false`): `value` sets the total, 0 to zero it or any preset from 0 to 2,147,483,647. A negative value returns `false`. On a `PCC` pin in the default read-and-clear setting the function returns `false`.
     * - `QENC`: `value` sets the encoder position of the terminal pair, 0 to zero it or a preset within the range of the selected resolution (see `configQENC()`). Either terminal of the pair can be used.
     *
     * @param pinIndex The EQSP32 pin index or encoded EQX output channel code.
     * @param value The output command value. Valid range depends on the configured output mode/channel.
     *
     * @return `true` if the output command was accepted; `false` if the pin/channel is invalid, unavailable, not configured as a supported output, or the value is outside the allowed range.
     *
     * @note Input-only expansion modules always return `false`, since they have no outputs to command. EQXHI, EQXAI, EQXPH, EQXTC and EQXPT are input-only.
     * @note Forcing from EQMonitor (see `readPin()`): while an output (`POUT`, `RELAY`, an EQXIO output, an EQXRA relay or analog output) is forced, it keeps the forced value, with the relay pick-up and hold as usual. `pinValue()` on it still returns `true` and the value is remembered; the last value the sketch set goes out when the force ends. A force ends when it is released in EQMonitor, when EQMonitor disconnects, when the pin's mode changes, and at a restart; it is never stored.
     *
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_5, POUT);
     * eqsp32.pinValue(EQ_PIN_5, 750);              // 75% low-side PWM duty
     *
     * eqsp32.pinMode(EQ_PIN_6, RELAY);
     * eqsp32.configRELAY(EQ_PIN_6, 300, 1500);
     * eqsp32.pinValue(EQ_PIN_6, 1000);             // Start relay at full power
     *
     * eqsp32.pinMode(EQXRA(1, EQXRA_AO_1), AOUT);
     * eqsp32.pinValue(EQXRA(1, EQXRA_AO_1), 5000); // 5.000 V analog output target
     *
     * eqsp32.pinMode(EQ_PIN_12, PCC);
     * eqsp32.configPCC(EQ_PIN_12, ON_RISING, false);
     * eqsp32.pinValue(EQ_PIN_12, 0);               // Zero the running pulse total
     * @endcode
     */
    bool pinValue(int pinIndex, int value);


    /**
     * @brief Reads the value of an EQSP32 main-unit pin or supported EQX expansion-module channel.
     *
     * This function returns a value based on the pin/channel mode previously set with `pinMode()`. For digital input modes, the optional `trigMode` parameter can be used to detect state, rising edge, falling edge, or toggle events. For analog, sensor, counter, and output modes, `trigMode` is ignored unless otherwise documented.
     *
     * Return values by mode:
     * - `DIN` / `SWT`: digital state or trigger event, depending on `trigMode`.
     * - `PCC`: accumulated pulse count since the last read; reading clears the count. With `configPCC()` and `clearOnRead` set to `false` it is a running total instead, which reading does not clear (see `configPCC()`).
     * - `QENC`: the quadrature encoder position of the terminal pair, read from either terminal, as a signed count that reading does not clear. Here `-1` is a valid position, not an error (see `configQENC()`).
     * - `AIN`: measured voltage in millivolts (mV).
     * - `CIN`: measured current in mA × 100, or `CIN_OC_ERROR` while the over-current protection is active. During the 250 ms tolerance the measured value is still returned.
     * - `RAIN`: relative analog value from 0–1000, referenced to the monitored 5V VOut rail.
     * - `TIN`: temperature in Celsius × 10, or `TIN_OPEN_CIRCUIT` / `TIN_SHORT_CIRCUIT`.
     * - `PH`: pH × 100 from `PH_RANGE_MIN` (0) to `PH_RANGE_MAX` (1400), or `PH_FAULT_BELOW_RANGE` / `PH_FAULT_ABOVE_RANGE` for a reading outside pH 0-14: check the calibration and the probe (the module also reads above range for the first seconds after it starts). Test with `IS_PH_VALID()`.
     * - `TC`: thermocouple temperature in Celsius × 10, or a `TC_FAULT_*` code.
     * - `PT100_24W` / `PT100_3W`: PT100 temperature in Celsius × 100, or a `PT_FAULT_*` code.
     * - Output modes such as `POUT`, `RELAY`, `AOUT`, and `SAOUT` generally return the last commanded value; feedback/status channels may return module-specific values.
     * - EQXHI physical inputs (`EQXHI_IN_1` - `EQXHI_IN_10`): voltage-presence state or trigger event, depending on `trigMode`. Positive logic, so 1 means field voltage is present.
     * - EQXHI quality channels (`EQXHI_QUALITY_1` - `EQXHI_QUALITY_10`): the frequency quality/error byte of the matching input. Decode it with `EQXHI_GET_FREQ_QUALITY()` and `EQXHI_HAS_DELAYED_FREQ_ERROR()`; `trigMode` is ignored.
     * - EQXHI frequency channels (`EQXHI_FREQ_1` - `EQXHI_FREQ_10`): the measured frequency of the matching input in Hz × 10, refreshed every 100 ms, or `0` when there is no valid periodic measurement. Convert it with `CONVERT_FREQ()`; `trigMode` is ignored.
     *
     * @param pinIndex The EQSP32 pin index or encoded EQX channel code to read.
     * @param trigMode Trigger mode for digital input reads. Options are `STATE`, `ON_RISING`, `ON_FALLING`, and `ON_TOGGLE`. Default is `STATE`.
     *
     * @return The pin/channel value according to its configured mode, or `-1` if the pin/channel is invalid, unavailable, or unsupported.
     *
     * @note An expansion-module channel needs its channel number: `EQXPH(1, EQXPH_PH_1)`, `EQXTC(1, EQXTC_CH_1)`, `EQXPT(1, EQXPT_M_1)`. `EQXPH(1)` alone addresses the module, not a channel, and `readPin()` returns `-1` for it. Module numbers start at 1.
     * @note For `PCC`, pulse trigger behavior is configured using `configPCC()`, not the `trigMode` parameter of `readPin()`.
     * @note Only the edge trigger modes (`ON_RISING`, `ON_FALLING`, `ON_TOGGLE`) update the internal previous-state tracking. A `STATE` read, which is the default, reports the level without moving it, so polling a pin for its value never disarms edge detection on that same pin. The edge modes share one previous-state record per pin, so reading with one edge mode still affects the result of a later read using another.
     * @note While HIL test mode is active, EQXHI reads return the injected value directly on every channel, including the physical inputs, so `trigMode` is ignored and no edge detection runs. An injected value is treated as the already-processed result that `readPin()` should return. See `beginHil()`.
     * @note If the application runs the ESP32-S3 ADC in continuous (DMA) mode, the library releases ADC1 to it until reboot (see `getPin()`): terminals 1-8 in `AIN`, `RAIN`, `CIN`, `TIN` and, on hardware v1.2, `DIN` and `SWT` are switched to `CUSTOM` and read `-1` from then on. Note that `-1` is non-zero, so test for it explicitly on a digital input.
     * @note Forcing from EQMonitor (EQConnect app): with the PLC force function, a person at the machine can force a main-unit terminal or a module pin to a value and release it again while the sketch runs. While an input is forced, `readPin()` returns the forced value in the units of its mode, and edge reads see the forced level. The real input keeps being read, and counters keep counting, so after the release `readPin()` continues from the real state. A forced `PCC` total is not cleared by reading. While an output is forced, `readPin()` returns the value the output has, the forced one. Forcing is not available in a HIL run (see `beginHil()`) or in the Lite library.
     *
     * @example
     * @code
     * int digitalState = eqsp32.readPin(EQ_PIN_1);              // DIN/SWT state
     * int risingEdge   = eqsp32.readPin(EQ_PIN_1, ON_RISING);   // Digital rising-edge event
     * int voltage_mV   = eqsp32.readPin(EQ_PIN_2);              // AIN in mV
     * int temp_raw     = eqsp32.readPin(EQ_PIN_3);              // TIN in Celsius × 10
     * int pulseCount   = eqsp32.readPin(EQ_PIN_12);             // PCC count, clears after read
     * int ph_x100      = eqsp32.readPin(EQXPH(1, EQXPH_PH_1));  // First EQXPH, pH x 100, or PH_FAULT_BELOW_RANGE / PH_FAULT_ABOVE_RANGE
     *
     * float temperature_C = CONVERT_TIN(temp_raw);
     * @endcode
     */
    int readPin(int pinIndex, EQ_TrigMode trigMode = STATE);


    /**
     * @brief Configures the PWM frequency for the Power PWM Output (POUT) mode on the EQSP32.
     * 
     * This function allows you to set the PWM frequency for the Power PWM Output (POUT) mode and all special POUT modes.
     * A change on power PWM frequency will affect all pins configured in POUT mode or any special POUT mode.
     * The PWM frequency determines the rate at which the power is pulsed.
     * The valid frequency range is between 50 Hz and 3000 Hz.
     * The default frequency is set to 1000 Hz after EQ is initialized.
     * 
     * Affected pin modes:
     * 
     * - Power PWM Output (POUT)
     *      //Special Modes
     * - Relay (RELAY)
     * 
     * @attention All pins in POUT or special POUT mode share the same POUT frequency.
     *
     * @attention Call it in setup(), before setting any POUT values, to ensure proper operation.
     *
     * @param freq The PWM frequency to set for the Power PWM Output (POUT) mode. By default the frequency is set to 1000 Hz.
     * 
     * @return true if the configuration is successful, false otherwise. Returns false if the provided frequency is outside the valid range (50 Hz to 3000 Hz).
     * 
     * @note The frequency range of the power PWM output is within audible range.
     * 
     * @example
     * bool success = eqsp32.configPOUTFreq(500); // Sets the PWM frequency for Power PWM Output (POUT) mode to 500 Hz
     */
    bool configPOUTFreq(int freq);
    #define configPOUT(x)   configPOUTFreq(x)


        // Special mode configurations
    /**
     * @brief Configures the Switch (SWT) debounce settings on the EQSP32.
     * 
     * This function allows you to configure the Switch (SWT) mode for a specified pin on the EQSP32.
     * In SWT mode, the pin operates as a special digital input with a debouncing timer.
     * You can set the debounce time in milliseconds using the 'debounceTime_ms' parameter.
     * 
     * @param pinIndex The index of the pin to configure for Switch (SWT) mode (1 to 16).
     * @param debounceTime_ms The debounce time in milliseconds. This parameter determines the time window during which rapid changes in the pin state are filtered to prevent false triggering. Default is 100 milliseconds.
     * 
     * @return true if the configuration is successful, false otherwise. Returns false if the provided pin index is out of range (1 to 16).
     * 
     * @note This function does not set the pin mode. Configure the pin first using `pinMode(pinIndex, SWT)`; this function only adjusts additional settings for a pin already configured in SWT mode.
     * 
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_3, SWT);
     * bool success = eqsp32.configSWT(EQ_PIN_3, 150); // Configures pin 3 for Switch (SWT) mode with a debounce time of 150 milliseconds
     * @endcode
     */
    bool configSWT(int pinIndex, int debounceTime_ms = 100);


    /**
     * @brief Configures the Temperature Input (TIN) conversion settings on the EQSP32.
     * 
     * This function allows you to configure the Temperature Input (TIN) conversion settings for a specified pin on the EQSP32.
     * The pin must already be configured in TIN mode using `pinMode(pinIndex, TIN)`.
     * In TIN mode, the pin operates as a special analog input mode designed for automatic temperature conversion.
     * You can set the beta coefficient and reference resistance values using the 'beta' and 'referenceResistance' parameters, respectively.
     * 
     * @param pinIndex The index of the pin to configure TIN conversion settings for (1 to 8).
     * @param beta The beta coefficient value for temperature conversion. Default is 3435.
     * @param referenceResistance The reference resistance value for temperature conversion, in ohms. Default is 10000.
     * 
     * @return true if the configuration is successful, false otherwise. Returns false if the provided pin index is out of range (1 to 8).
     * The pin mode is not checked: call this function after `pinMode(pinIndex, TIN)`, because `pinMode()` sets the default thermistor again.
     *
     * @note This function does not set the pin mode.
     * Configure the pin first using `pinMode(pinIndex, TIN)`;
     * this function only adjusts additional settings for a pin already configured in TIN mode.
     * `readPin(pinIndex)` returns the converted temperature in Celsius × 10.
     * 
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_2, TIN);
     * bool success = eqsp32.configTIN(EQ_PIN_2, 4000, 12000); // Beta 4000, reference resistance 12000 ohms
     * @endcode
     */
    bool configTIN(int pinIndex, int beta = 3435, int referenceResistance = 10000);


    /**
     * @brief Configures TIN temperature conversion using Steinhart-Hart coefficients.
     *
     * Use this overload when your NTC thermistor datasheet provides standard Steinhart-Hart A, B, and C coefficients instead of a Beta value.
     *
     * The pin must already be configured in `TIN` mode. This function only sets the temperature-conversion coefficients used by `readPin(pinIndex)`.
     *
     * @param pinIndex The EQSP32 input pin to configure. Valid range is 1 to 8 for EQSP32 main-unit pins.
     * @param A The Steinhart-Hart A coefficient from the thermistor datasheet.
     * @param B The Steinhart-Hart B coefficient from the thermistor datasheet.
     * @param C The Steinhart-Hart C coefficient from the thermistor datasheet.
     *
     * @return `true` if the TIN conversion settings were applied successfully; otherwise `false`.
     *
     * @note This function does not set the pin mode.
     * Configure the pin first using `pinMode(pinIndex, TIN)`;
     * this function only adjusts additional settings for a pin already configured in TIN mode.
     * `readPin(pinIndex)` returns the converted temperature in Celsius × 10.
     *
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_2, TIN);
     * bool success = eqsp32.configTIN(EQ_PIN_2, 0.001129148, 0.000234125, 0.0000000876741);
     *
     * int temp_raw = eqsp32.readPin(EQ_PIN_2);   // Celsius × 10
     * float temp_C = CONVERT_TIN(temp_raw);
     * @endcode
     */
    bool configTIN(int pinIndex, double A, double B, double C);


    /**
     * @brief Configures TIN temperature conversion using normalized Steinhart-Hart coefficients.
     *
     * Use this overload when your NTC thermistor datasheet provides normalized Steinhart-Hart coefficients referenced to the thermistor nominal resistance.
     * This form is commonly used by some thermistor manufacturers, where the logarithmic term is based on the ratio between the measured thermistor resistance and its reference resistance at 25 °C.
     *
     * The normalized Steinhart-Hart equation is:
     *
     *     1/T = nA + nB*ln(R/Rref) + nC*(ln(R/Rref))^3
     *
     * where T is the temperature in Kelvin, R is the measured thermistor resistance in ohms, Rref is the thermistor reference resistance in ohms, typically specified at 25 °C,
     * and nA, nB, and nC are the normalized Steinhart-Hart coefficients provided by the thermistor manufacturer.
     *
     * The pin must already be configured in `TIN` mode.
     * This function only sets the normalized temperature-conversion coefficients used by `readPin(pinIndex)`.
     * `readPin(pinIndex)` returns the converted temperature in Celsius × 10.
     *
     * @param pinIndex The EQSP32 input pin to configure. Valid range is 1 to 8 for EQSP32 main-unit pins.
     * @param nA The normalized Steinhart-Hart nA coefficient from the thermistor datasheet.
     * @param nB The normalized Steinhart-Hart nB coefficient from the thermistor datasheet.
     * @param nC The normalized Steinhart-Hart nC coefficient from the thermistor datasheet.
     * @param referenceResistance The thermistor reference resistance (Rref) in ohms at 25 °C.
     *
     * @return `true` if the TIN conversion settings were applied successfully; otherwise `false`.
     *
     * @note This function does not set the pin mode. Configure the pin first using `pinMode(pinIndex, TIN)`;
     * this function only adjusts additional settings for a pin already configured in TIN mode.
     * `readPin(pinIndex)` returns the converted temperature in Celsius × 10.
     * @note This overload uses the normalized Steinhart-Hart equation based on `ln(R/Rref)`.
     * It is different from the standard Steinhart-Hart overload, which uses `ln(R)` directly and does not require a reference resistance.
     * @note Some manufacturers provide an additional D coefficient using `1/T = nA + nB*x + nC*x² + nD*x³`, where `x = ln(R/Rref)`.
     * This overload ignores the D coefficient and uses only the nA, nB, and nC terms.
     *
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_2, TIN);
     *
     * bool success = eqsp32.configTIN(
     *     EQ_PIN_2,
     *     3.354016E-03,
     *     2.569850E-04,
     *     2.620131E-06,
     *     10000
     * );
     *
     * int temp_raw = eqsp32.readPin(EQ_PIN_2);   // Celsius × 10
     * float temp_C = CONVERT_TIN(temp_raw);
     * @endcode
     */
    bool configTIN(int pinIndex, double nA, double nB, double nC, int referenceResistance);

    /**
     * @brief Configures the Relay (RELAY) output settings on the EQSP32.
     * 
     * This function allows you to configure the Relay (RELAY) mode for a specified pin on the EQSP32.
     * In RELAY mode, the pin operates as a special Power PWM Output (POUT) mode designed for relay control.
     * You can set the hold value and derate delay using the 'holdValue' and 'derateDelay' parameters, respectively.
     * When operating in RELAY mode, the initial power is set by 'pinValue' function and when the configured derateDelay
     * has passed, the power will automatically drop to the specified holdValue.
     * 
     * @param pinIndex The index of the pin to configure for Relay (RELAY) mode (1 to 16).
     * @param holdValue The hold value for relay control. This is the power level to maintain after the derate delay. Default is 500 meaning 50% of max power.
     * @param derateDelay The derate delay in milliseconds. This is the time delay before dropping to the holding power level. Default is 1000 milliseconds.
     * 
     * @return true if the configuration is successful, false otherwise. Returns false if the provided pin index is out of range (1 to 16).
     *
     * @note This function does not set the pin mode. Configure the pin first using `pinMode(pinIndex, RELAY)`; this function only adjusts additional settings for a pin already configured in RELAY mode.
     * 
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_4, RELAY);
     * bool success = eqsp32.configRELAY(EQ_PIN_4, 300, 1500); // Configures pin 4 for Relay (RELAY) mode with a hold value of 300 and a derate delay of 1500 milliseconds
     * @endcode
     */    
    bool configRELAY(int pinIndex, int holdValue = 500, int derateDelay = 1000);


    /**
     * @brief Configures the trigger behavior and the read behavior for a pin already set to PCC (Pulse Capture Count) mode.
     *
     * PCC mode counts input pulses on selected EQSP32 terminal pins (9–16) using hardware-level pulse counters. Before calling this function, the pin must first be configured as PCC:
     *     eqsp32.pinMode(pinIndex, PCC);
     *
     * Hardware limitations:
     * - Only terminal pins 9 through 16 support PCC mode.
     * - A maximum of four PCC pins can be active at the same time.
     * - If you attempt to configure a fifth PCC pin, the function returns `false`.
     *
     * Supported trigger modes:
     * - `ON_RISING` counts rising edges only. This is the default.
     * - `ON_FALLING` counts falling edges only.
     * - `ON_TOGGLE` counts both rising and falling edges.
     *
     * Read behavior, selected by `clearOnRead`:
     * - `true` (default): `readPin(pinIndex)` returns the pulses counted since the last read and clears the count. Up to 250,000,000 unread pulses are kept.
     * - `false`: `readPin(pinIndex)` returns a running total and does not clear it, so the pin can be read from several places. The total counts from 0 to 2,147,483,647 and then restarts from 0; it is never negative. `pinValue(pinIndex, value)` zeroes or presets it.
     *
     * With a running total, a reading lower than the previous one means the total has restarted: the pulses since the previous reading are then `current - previous + 2147483648`. Read at least once within one full range (about 2 h 23 min at 250 kHz, about 25 days at 1 kHz) so that a restart is never missed.
     *
     * Any unsupported pin, a pin that is not in PCC mode, or an invalid trigger mode causes the function to return `false`.
     *
     * @param pinIndex Terminal pin index to configure. Must be between 9 and 16.
     * @param pulseCaptureMode Pulse counting trigger mode. Default is `ON_RISING`.
     * @param clearOnRead `true` (default) to clear the count on each `readPin()`; `false` to keep a running total.
     * @return `true` if the PCC configuration was applied successfully; otherwise `false`.
     *
     * @note This function does not set the pin mode. Configure the pin first using `pinMode(pinIndex, PCC)`; this function only adjusts additional settings for a pin already configured in PCC mode.
     * @note Every call sets both settings: a call without `clearOnRead` selects read-and-clear again. Changing `clearOnRead` does not change the count; it carries on from where it is.
     * @note The four hardware pulse counters are shared with `QENC` pairs, and with your own PCNT code if the application has any: see `getPin()` for the rule.
     *
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_12, PCC);
     * eqsp32.configPCC(EQ_PIN_12);              // Uses default ON_RISING, read-and-clear
     *
     * eqsp32.pinMode(EQ_PIN_14, PCC);
     * eqsp32.configPCC(EQ_PIN_14, ON_FALLING);  // Falling edge counting
     *
     * int pulses = eqsp32.readPin(EQ_PIN_12);   // Reads and clears accumulated count
     *
     * eqsp32.pinMode(EQ_PIN_16, PCC);
     * eqsp32.configPCC(EQ_PIN_16, ON_RISING, false);    // Running total, not cleared by reading
     * int total = eqsp32.readPin(EQ_PIN_16);    // Total since the start, or since the last pinValue()
     * eqsp32.pinValue(EQ_PIN_16, 0);            // Zero the total
     * @endcode
     */
    bool configPCC(int pinIndex, EQ_TrigMode pulseCaptureMode = ON_RISING, bool clearOnRead = true);

    /**
     * @brief Configures what a terminal pair already set to QENC (quadrature encoder) mode reads, and its count direction.
     *
     * QENC mode reads an incremental encoder with two signals, A and B, a quarter period apart, on a fixed pair of EQSP32 terminals: 9/10, 11/12, 13/14 or 15/16. The mode is set on the first terminal of the pair, which is A; the next terminal becomes B automatically:
     *     eqsp32.pinMode(EQ_PIN_9, QENC);
     *
     * Reading and setting the position:
     * - `readPin()` on either terminal of the pair returns the position as a signed count. Reading does not clear it.
     * - `pinValue()` on either terminal sets the position: 0 to zero it, or any other value within the range of the selected resolution as a preset.
     * - The position wraps around. With `QENC_X4` it uses the full signed 32-bit range, -2,147,483,648 to 2,147,483,647, and the difference of two readings stays correct across the wrap. With `QENC_X2` it runs from -1,073,741,824 to 1,073,741,823 and with `QENC_X1` from -536,870,912 to 536,870,911. At every resolution the wrap is 2,147,483,648 signal edges away from zero.
     * - In this mode `-1` is a valid position, not an error code. Nothing can fail once the pair is in QENC, so check the return values of `pinMode()` and `configQENC()` instead.
     *
     * Resolution, in counts per signal period:
     * - `QENC_X4` (4, default): every edge of A and of B counts.
     * - `QENC_X2` (2) and `QENC_X1` (1): the same count divided by 2 or by 4, counted from the point where the position was last set.
     * A change of resolution rescales the reported position. A change of direction keeps the count so far and counts the other way from then on.
     *
     * Two pulse formats, for devices that are not encoders, on the same terminal pairs. One count per pulse, on its rising edge; the position uses the full signed 32-bit range:
     * - `QENC_PULSE_DIR`: pulses on the first terminal of the pair, a direction level on the second. Direction high counts up, low counts down. Stepper drives and some sensors give this signal.
     * - `QENC_UP_DOWN`: pulses on the first terminal count up, pulses on the second terminal count down.
     * `readPin()`, `pinValue()` and `reverse` work as for an encoder. A change between an encoder setting and a pulse format keeps the reported position.
     *
     * Hardware limitations:
     * - Only the terminal pairs 9/10, 11/12, 13/14 and 15/16, with QENC set on terminal 9, 11, 13 or 15.
     * - The four hardware pulse counters are shared with PCC: every PCC pin in use leaves one encoder fewer, and the other way round. Up to four encoders with no PCC pin.
     * - Setting another mode on either terminal of the pair releases the encoder; the other terminal becomes `DIN`.
     * - Your own PCNT code, if the application has any, uses the same hardware counters: see `getPin()` for the rule.
     *
     * @param pinIndex Either terminal of a pair that is in QENC mode.
     * @param format For an encoder, the counts per signal period: `QENC_X1`, `QENC_X2` or `QENC_X4` (the numbers 1, 2 and 4 work as well). For the pulse formats: `QENC_PULSE_DIR` or `QENC_UP_DOWN`. Default is `QENC_X4`.
     * @param reverse `false` (default): A leading B counts up. `true`: B leading A counts up.
     * @return `true` if the configuration was applied; `false` if the pair is not in QENC mode or the format is not one of the five values above.
     *
     * @note This function does not set the pin mode. Set the pair first using `pinMode(pinIndex, QENC)`.
     * @note Every call sets both the format and the direction. `configQENC(pinIndex, QENC_X2)` therefore also sets `reverse` back to `false`.
     * @note Power the EQSP32 through VIn before pulses arrive on the pair. This ensures safe voltage levels on the pins and reliable counts.
     *
     * @example
     * @code
     * eqsp32.pinMode(EQ_PIN_9, QENC);              // Terminal 9 = A, terminal 10 = B
     * eqsp32.configQENC(EQ_PIN_9, QENC_X4, false); // Optional: 4 counts per signal period, direction not reversed
     * eqsp32.configQENC(EQ_PIN_11, 2);             // The plain number works as well: 2 counts per signal period
     *
     * eqsp32.pinMode(EQ_PIN_13, QENC);
     * eqsp32.configQENC(EQ_PIN_13, QENC_PULSE_DIR); // Not an encoder: pulses on terminal 13, direction on terminal 14
     * eqsp32.pinMode(EQ_PIN_15, QENC);
     * eqsp32.configQENC(EQ_PIN_15, QENC_UP_DOWN);   // Not an encoder: up pulses on terminal 15, down pulses on terminal 16
     *
     * int position = eqsp32.readPin(EQ_PIN_9);     // Signed position, not cleared by reading
     * eqsp32.pinValue(EQ_PIN_9, 0);                // Zero the position
     * @endcode
     */
    bool configQENC(int pinIndex, int format = QENC_X4, bool reverse = false);


    /**
     * @brief Configures watchdog behavior for the selected supported channel.
     *
     * This function configures a watchdog-related setting for the selected channel.
     * The meaning of the watchdog value depends on the channel type.
     *
     * Typical uses include enabling/disabling a system watchdog or setting an output
     * watchdog timeout. A timeout value of `0` commonly disables the respective watchdog,
     * where supported.
     *
     * @param pinIndex Encoded channel code.
     * @param triggerDelay_ms Watchdog enable/timeout value in milliseconds.
     *                        The accepted range and exact meaning are channel dependent.
     *
     * @return `true` if the configuration was accepted,
     *         `false` if the channel does not support watchdog configuration,
     *         is not available, or the value is invalid.
     *
     * @note Unsupported channels return `false`.
     * @note On EQXRA the module keeps this setting in RAM only. The library keeps it and sends
     *       it again when the module answers after a disconnect or a module reset.
     *
     * @example
     * @code
     * // EQXRA examples:
     *
     * // Enable EQXRA system/software watchdog.
     * // If the EQSP32 does not poll the EQXRA within the required time window,
     * // all relays and analog outputs are disabled.
     * eqsp32.configWDG(EQXRA(1, EQXRA_SYSSTAT), 1); // It is strongly recommended to NOT disable the system WDG.
     *
     * // Configure the shared EQXRA relay watchdog to 200 ms.
     * // Any relay channel can be used because the relay watchdog is shared.
     * // If no relay command is received within 200 ms, all relays are disabled.
     * // Every successful pinValue() on a relay channel counts, even one that repeats the current value.
     * eqsp32.configWDG(EQXRA(1, EQXRA_RL_1), 200);
     *
     * // Configure EQXRA AO watchdogs independently.
     * // If no AO command is received within the configured time,
     * // the respective AO channel is disabled. Every successful pinValue() on
     * // that channel counts, even one that repeats the current value.
     * eqsp32.configWDG(EQXRA(1, EQXRA_AO_1), 1000);
     * eqsp32.configWDG(EQXRA(1, EQXRA_AO_2), 2000);
     *
     * // Disable AO1 watchdog.
     * eqsp32.configWDG(EQXRA(1, EQXRA_AO_1), 0);
     * @endcode
     */
    bool configWDG(int pinIndex, int triggerDelay_ms);


    /**
     * @brief Configures feedback deviation monitoring for a supported channel.
     *
     * This function configures a feedback-deviation guard for a channel that supports
     * comparing a commanded value against a measured feedback value.
     *
     * The deviation threshold defines the allowed difference between the commanded value
     * and the measured feedback value. The trigger delay defines how long the deviation
     * must persist before the channel reports a deviation fault or diagnostic condition.
     *
     * Passing `0` for the threshold or delay commonly disables the respective part of
     * the check, where supported. The accepted ranges and exact behavior are channel
     * dependent.
     *
     * @param pinIndex Encoded channel code.
     * @param deviationThr_mV Allowed commanded-versus-feedback deviation threshold in mV.
     * @param triggerDelay_ms Time in milliseconds that the deviation must persist before
     *                        it is reported.
     *
     * @return `true` if the configuration was accepted,
     *         `false` if the channel does not support feedback deviation configuration,
     *         is not available, or the value is invalid.
     *
     * @note Unsupported channels return `false`.
     * @note On EQXRA the module keeps this setting in RAM only. The library keeps it and sends
     *       it again when the module answers after a disconnect or a module reset.
     *
     * @example
     * @code
     * // EQXRA examples:
     *
     * // Report AO1 feedback deviation if error exceeds 300 mV for 100 ms
     * eqsp32.configFBDEV(EQXRA(1, EQXRA_AO_1), 300, 100);
     *
     * // Configure AO2 with the same feedback deviation guard
     * eqsp32.configFBDEV(EQXRA(1, EQXRA_AO_2), 300, 100);
     *
     * // Disable AO1 feedback deviation monitoring
     * eqsp32.configFBDEV(EQXRA(1, EQXRA_AO_1), 0, 0);
     * @endcode
     */
    bool configFBDEV(int pinIndex, int deviationThr_mV, int triggerDelay_ms);

    /**
     * @brief Configures frequency-deviation monitoring for a supported channel.
     *
     * The target frequency defines the expected input frequency, the deviation defines how
     * far the measured frequency may drift from it, and the trigger delay defines how long
     * the deviation must persist before the channel reports a delayed frequency error. The
     * same delay applies on the way back: the error clears only after the input has been
     * on target for that long.
     *
     * On EQXHI this configuration is shared per common group, so any input pin of a group
     * configures that entire group. Group 1 covers IN1-IN5 and group 2 covers IN6-IN10.
     * Use `EQXHI_COM_GROUP_1` and `EQXHI_COM_GROUP_2` to make that intent explicit.
     *
     * Passing `0` as the target selects DC expectation, otherwise the target is 25-1000 Hz.
     * A deviation of `0` disables frequency-deviation monitoring for the group. A signal the
     * module cannot measure, such as one too far outside the supported range, stays
     * `EQXHI_FREQ_QUALITY_ACQUIRING` and raises no deviation error, so watch the quality
     * code as well as the error bit.
     *
     * A deviation of `0` overrides the target completely. `targetHz = 50, deviationHz = 0` is not
     * "50 Hz with zero tolerance", it is simply off, and the group will never raise a frequency
     * error however far the signal drifts. Deviation is whole Hz, so the tightest band is ±1 Hz.
     * Writing `0` also clears any latched error and cancels pending trigger-delay timing immediately.
     *
     * Changing the target, deviation or delay to a different value restarts monitoring for
     * the whole group: its errors and pending delays clear at once, even while the signal is
     * still off target. Writing the values already in use changes nothing, so the
     * configuration can be reapplied without clearing an error.
     *
     * The configuration is RAM-only on the module and returns to defaults after a module
     * reset. The library keeps it and sends it again when the module answers after a
     * disconnect or a module reset.
     *
     * @param pinIndex Encoded channel code.
     * @param targetHz Expected frequency in whole Hz. `0` selects DC expectation.
     * @param deviationHz Allowed deviation from the target in whole Hz. `0` disables monitoring.
     * @param triggerDelay_ms Time in milliseconds that the input must stay off target before
     *                        the error is reported, and back on target before it clears,
     *                        0 to 60000 ms. `0` makes both immediate.
     *
     * @return `true` if every value is valid and every write reached the module (the
     *         module's copy is not read back),
     *         `false` if the channel does not support frequency configuration,
     *         is not available, or a value is invalid.
     *
     * @note Unsupported channels return `false`.
     * @note Each value is written separately. If only part of the configuration is accepted
     *       the function returns `false` while the accepted values remain applied, so the
     *       call should be retried.
     * @note On a DC group (target `0`) any nonzero deviation arms monitoring and the value
     *       itself is not used: a qualified DC input is graded good and a periodic input bad.
     *       A deviation of `0` still disables monitoring on a DC group.
     * @note The measured frequency does not depend on this configuration. Read it with
     *       `readPin()` on `EQXHI_FREQ_1` - `EQXHI_FREQ_10`.
     *
     * @example
     * @code
     * // EQXHI examples:
     *
     * // Report a delayed frequency error on IN1-IN5 if 50 Hz drifts by over 2 Hz for 500 ms
     * eqsp32.configFREQ(EQXHI(1, EQXHI_COM_GROUP_1), 50, 2, 500);
     *
     * // Configure IN6-IN10 for 60 Hz mains with the same guard
     * eqsp32.configFREQ(EQXHI(1, EQXHI_COM_GROUP_2), 60, 2, 500);
     *
     * // Any pin of a group configures that whole group, this is identical to the call above
     * eqsp32.configFREQ(EQXHI(1, EQXHI_IN_8), 60, 2, 500);
     *
     * // Disable frequency monitoring on IN1-IN5
     * eqsp32.configFREQ(EQXHI(1, EQXHI_COM_GROUP_1), 0, 0, 0);
     * @endcode
     */
    bool configFREQ(int pinIndex, int targetHz, int deviationHz, int triggerDelay_ms);

    
        // Buzzer
    /**
     * @brief Activates the buzzer with a specified frequency and optional duration.
     * 
     * This function turns on the buzzer on the EQSP32 module at a specified frequency within a valid range. 
     * The frequency can be set between 50 Hz and 20 KHz. If the frequency is outside this range, the 
     * buzzer will not be activated. Additionally, a duration can be specified for how long the buzzer 
     * will remain on. If no duration is specified (default is 0), the buzzer will remain on until the 
     * `buzzerOff()` function is called.
     * 
     * @param freq The frequency in Hertz (Hz) at which to operate the buzzer. The valid range is 50 Hz 
     *        to 20 KHz. The default frequency is 500 Hz.
     * @param duration_ms The duration in milliseconds for which the buzzer should remain on. If set to 0 
     *        (or not specified), the buzzer will remain on indefinitely until `buzzerOff()` is called. 
     *        The default value is 0.
     * 
     * @note If the frequency is outside the valid range of 50 Hz-20 KHz, the buzzer will not be activated.
     * 
     * @example
     * EQSP32 eqsp32;
     * eqsp32.buzzerOn(); // Activates the buzzer at the default frequency of 500 Hz, stays on indefinitely
     * delay(200);
     * eqsp32.buzzerOn(1000, 500); // Activates the buzzer at 1000 Hz for 500 ms after 200 ms delay
     * delay(600);
     * eqsp32.buzzerOff(); // Deactivates the buzzer (in this case, no effect since the buzzer turned off after 500 ms)
     */
    void buzzerOn(uint32_t freq = 500, uint32_t duration_ms = 0);

    /**
     * @brief Turns off the buzzer on the EQSP32 module.
     * 
     * This function stops the buzzer and ensures it is no longer emitting any sound. 
     * It should be used to turn off the buzzer after it has been activated with `buzzerOn()`, 
     * especially if no duration was specified or if the buzzer needs to be turned off early.
     * 
     * @example
     * EQSP32 eqsp32;
     * eqsp32.buzzerOn(1000, 0);  // Turns on the buzzer at 1000 Hz, remains on indefinitely
     * delay(200);
     * eqsp32.buzzerOff();        // Turns off the buzzer after 200 ms
     */
    void buzzerOff();


    /**
     * @brief Turns on the BLE communication LED if EQSP32 is not managing it internally.
     * 
     * This function manually turns on the BLE status LED, but only if the `disableErqosIoT` flag
     * in the `EQSP32Configs` structure is set to `true`. When this flag is enabled, EQSP32's
     * internal background tasks will not control the BLE or Wi-Fi LEDs, allowing the developer
     * to reflect connection states or events manually.
     * 
     * - Has no effect if `disableErqosIoT` is `false` (i.e., EQSP32 is actively managing BLE LED state).
     * - The LED remains on until changed via `resetBleLed()` or `toggleBleLed()`.
     * 
     * @return `true` if the LED was successfully turned on; `false` otherwise.
     * 
     * @example
     * eqsp32.setBleLed();  // Manually turns on the BLE LED
     */
    bool setBleLed();
    #define setBLELed()     setBleLed()


    /**
     * @brief Turns off the BLE communication LED if EQSP32 is not managing it internally.
     * 
     * This function manually turns off the BLE status LED, but only if the `disableErqosIoT` flag
     * in the `EQSP32Configs` structure is set to `true`. When this flag is enabled, EQSP32's
     * internal background tasks will not control the BLE or Wi-Fi LEDs, allowing the developer
     * to reflect connection states or events manually.
     * 
     * - Has no effect if `disableErqosIoT` is `false` (i.e., EQSP32 is actively managing BLE LED state).
     * - The LED remains off until changed via `setBleLed()` or `toggleBleLed()`.
     * 
     * @return `true` if the LED was successfully turned off; `false` otherwise.
     * 
     * @example
     * eqsp32.resetBleLed();  // Manually turns off the BLE LED
     */
    bool resetBleLed();
    #define resetBLELed()    resetBleLed()


    /**
     * @brief Toggles the current state of the BLE communication LED if EQSP32 is not managing it internally.
     * 
     * This function manually toggles the BLE LED — turning it ON if it was OFF, or OFF if it was ON —
     * but only if the `disableErqosIoT` flag in the `EQSP32Configs` structure is set to `true`.
     * 
     * - Has no effect if `disableErqosIoT` is `false` (i.e., EQSP32 is actively managing BLE LED state).
     * - This is a single toggle action; it does not cause blinking or continuous toggling.
     * - The resulting LED state remains until changed by another `toggleBleLed()` or other LED control function.
     * 
     * @return `true` if the LED state was successfully toggled; `false` otherwise.
     * 
     * @example
     * eqsp32.toggleBleLed();  // Inverts BLE LED state (ON → OFF or OFF → ON)
     */
    bool toggleBleLed();
    #define toggleBLELed()    toggleBleLed()


    /**
     * @brief Turns on the Wi-Fi communication LED if EQSP32 is not managing it internally.
     * 
     * This function manually turns on the Wi-Fi status LED, but only if the `disableErqosIoT` flag
     * in the `EQSP32Configs` structure is set to `true`. When this flag is enabled, EQSP32's
     * internal background tasks will not control the BLE or Wi-Fi LEDs, allowing the developer
     * to reflect connection states or events manually.
     * 
     * - Has no effect if `disableErqosIoT` is `false` (i.e., EQSP32 is actively managing Wi-Fi LED state).
     * - The LED remains on until changed via `resetWifiLed()` or `toggleWifiLed()`.
     * 
     * @return `true` if the LED was successfully turned on; `false` otherwise.
     * 
     * @example
     * eqsp32.setWifiLed();  // Manually turns on the Wi-Fi LED
     */
    bool setWifiLed();
    #define setWiFiLed()    setWifiLed()
    #define setWIFILed()    setWifiLed()


    /**
     * @brief Turns off the Wi-Fi communication LED if EQSP32 is not managing it internally.
     * 
     * This function manually turns off the Wi-Fi status LED, but only if the `disableErqosIoT` flag
     * in the `EQSP32Configs` structure is set to `true`. When this flag is enabled, EQSP32's
     * internal background tasks will not control the BLE or Wi-Fi LEDs, allowing the developer
     * to reflect connection states or events manually.
     * 
     * - Has no effect if `disableErqosIoT` is `false` (i.e., EQSP32 is actively managing Wi-Fi LED state).
     * - The LED remains off until changed via `setWifiLed()` or `toggleWifiLed()`.
     * 
     * @return `true` if the LED was successfully turned off; `false` otherwise.
     * 
     * @example
     * eqsp32.resetWifiLed();  // Manually turns off the Wi-Fi LED
     */
    bool resetWifiLed();
    #define resetWiFiLed()      resetWifiLed()
    #define resetWIFILed()      resetWifiLed()


    /**
     * @brief Toggles the current state of the Wi-Fi communication LED if EQSP32 is not managing it internally.
     * 
     * This function manually toggles the Wi-Fi LED — turning it ON if it was OFF, or OFF if it was ON —
     * but only if the `disableErqosIoT` flag in the `EQSP32Configs` structure is set to `true`.
     * 
     * - Has no effect if `disableErqosIoT` is `false` (i.e., EQSP32 is actively managing Wi-Fi LED state).
     * - This is a single toggle action; it does not cause blinking or continuous toggling.
     * - The resulting LED state remains until changed by another `toggleWifiLed()` or other LED control function.
     * 
     * @return `true` if the LED state was successfully toggled; `false` otherwise.
     * 
     * @example
     * eqsp32.toggleWifiLed();  // Inverts Wi-Fi LED state (ON → OFF or OFF → ON)
     */
    bool toggleWifiLed();
    #define toggleWiFiLed()    toggleWifiLed()
    #define toggleWIFILed()    toggleWifiLed()


        // Power sensing
    /**
     * @brief Reads the input voltage supplied to the EQSP32 module in millivolts.
     * 
     * This function retrieves the current input voltage level supplied to the EQSP32 module and returns the value in millivolts (mV).
     * Monitoring the input voltage is crucial for understanding the power supply status and ensuring the module is operating within safe voltage limits.
     * 
     * @return The input voltage level supplied to the EQSP32 module, measured in millivolts (mV), or `-1` once the
     * library has released ADC1 to the application (see `getPin()`): the supply is then no longer monitored until reboot.
     *
     * @example
     * EQSP32 eqsp32;
     * int inputVoltage = eqsp32.readInputVoltage();
     */
    int readInputVoltage();


    /**
     * @brief Reads the monitored external 5V VOut rail voltage in millivolts.
     *
     * This function returns the voltage of the EQSP32 `5V VOut` rail, measured in millivolts (mV).
     * `5V VOut` is the external 5V output supply available for powering connected sensors or devices; it is not the USB-C 5V supply.
     *
     * The `5V VOut` rail is also used as the reference voltage for modes such as `TIN` and `RAIN`.
     *
     * @note The external `5V VOut` rail is activated only when the EQSP32 main input supply (`VIn`) is present.
     * If the EQSP32 is powered only from USB-C, and `VIn` is not supplied, the external `5V VOut` rail is not activated.
     * USB-C 5V is used internally and does not power the external `5V VOut` rail.
     * For a normal reading near 5000 mV, power the EQSP32 from `VIn` and ensure the 5V output is not overloaded or shorted.
     *
     * @return The measured external `5V VOut` rail voltage in millivolts (mV), or `-1` once the library has released
     * ADC1 to the application (see `getPin()`): the supply is then no longer monitored until reboot.
     *
     * @example
     * @code
     * EQSP32 eqsp32;
     *
     * int vout_mV = eqsp32.readOutputVoltage();  // External 5V VOut rail, not USB 5V
     * @endcode
     */
    int readOutputVoltage();

    /**
     * @brief Reads the state of the onboard user button (BOOT).
     * 
     * This function returns the current state of the EQSP32 onboard user (BOOT) button.
     * The button serves dual purposes depending on whether the EQSP32 IoT core
     * is enabled or disabled.
     * 
     * Behavior when HIL is enabled:
     * - `-!BTN=1` makes this function return `true`; `-!BTN=0` makes it return
     *   `false`.
     * - The simulated state is held until changed or until the device restarts;
     *   `-?BTN` reports the current simulated state.
     * - This override is application-facing only. It does not activate BLE or
     *   clear network credentials through the internal BOOT-button handler.
     *
     *Behavior when EQSP32 IoT core is ENABLED (`disableErqosIoT = false`)
     * - A short press or tap enables BLE advertising, allowing discovery and
     *   configuration via the EQConnect application.
     * - A long press (press duration ≥ 3 seconds) resets all network-related
     *   parameters to factory defaults, including:
     *   - Wi-Fi SSID and password
     *   - MQTT discovery configuration
     *   - IP configuration (static IP, gateway, subnet, DNS)
     * 
     * These system-level actions are handled internally by the EQSP32 core.
     * The user application may still read the button state, but the button
     * is actively used by the system.
     *
     *Behavior with `bleBroadcastingMins = EQ_BLE_MANUAL` (IoT core enabled)
     * - The EQSP32 core takes no action on the button: a press does not start
     *   BLE, and a long press does not reset the network parameters.
     * - The button is free for the application, as with the IoT core disabled.
     *   The application can start BLE (`startBle()`) or clear the stored Wi-Fi
     *   network (`clearWiFi()`) on a press itself.
     *
     *Behavior when EQSP32 IoT core is DISABLED (`disableErqosIoT = true`)
     * - The EQSP32 core does not assign any system functionality to the button.
     * - The button state is fully available to the user application.
     * - The button may be freely used for custom logic such as triggering modes,
     *   diagnostics, safety actions, or visual indicators.
     * 
     * Additional notes:
     * - The function is non-blocking.
     * - The returned state reflects the instantaneous button condition.
     * - Debouncing, press-duration tracking, or edge detection must be handled
     *   by the user in application code if required.
     * 
     * @return true if the user button is currently pressed, false otherwise.
     * 
     * @example
     * @code
     * if (eqsp32.readUserButton()) {
     *     Serial.println("User button pressed");
     * }
     * @endcode
     */
    bool readUserButton();


        // RS232/RS485 serial communication
    /**
     * @brief Configures the EQSP32 onboard serial interface mode and baud rate.
     *
     * This function configures the shared onboard serial interface for RS232 or RS485 operation.
     * Use this when you want the EQSP32 library to prepare the onboard transceiver mode for the selected serial protocol.
     *
     * Supported serial modes:
     * - `RS232`: Standard RS232 mode.
     * - `RS232_INV`: Inverted RS232 mode, for devices/signals that require inverted logic.
     * - `RS485_TX`: RS485 transmit mode.
     * - `RS485_RX`: RS485 receive mode.
     *
     * @param mode Serial interface mode: `RS232`, `RS232_INV`, `RS485_TX`, or `RS485_RX`. Default is `RS232`.
     * @param baud Serial baud rate. Default is `115200`.
     *
     * @return `true` if the serial configuration was applied successfully; otherwise `false`.
     * 
     * @attention When switching RS485 direction, pass the baud rate each time if it is not 115200.
     *
     * @example
     * @code
     * eqsp32.configSerial(RS232, 9600);
     * eqsp32.configSerial(RS485_RX, 19200);
     * @endcode
     */
    bool configSerial(EQSerialMode mode = RS232, int baud = 115200);


        // CAN-Bus communication
    /**
     * @brief Configures the CAN bus interface on the EQSP32.
     * 
     * This function sets up the CAN bus peripheral using the specified bit rate,
     * with optional filtering based on the provided CAN ID and loopback operation.
     * It supports both normal and self-receiving (loopback) modes and allows you
     * to filter incoming messages to only those matching a specific 11-bit standard CAN identifier.
     * 
     * - If `canID` is set to `0` (default), the EQSP32 will accept all incoming CAN messages.
     * - If a specific `canID` is provided, only messages with that exact 11-bit ID will be received.
     * - If `loopBack` is set to `true` (default is `false`), the controller enters self-test mode
     *   and will also receive its own transmitted messages (useful for testing and development).
     * 
     * The CAN interface will be initialized at the specified bitrate using the internal TWAI controller.
     * 
     * @param CAN_BITRATE The bit rate to initialize the CAN interface with (e.g., CAN_500K).
     * @param canID The 11-bit identifier to filter incoming messages. Default is 0 (accept all).
     * @param loopBack Enable loopback mode for internal testing. Default is false (normal operation).
     * 
     * @return true if the configuration is successful, false otherwise.
     * 
     * @example
     * eqsp32.configCAN(CAN_500K);                        // Accept all messages
     * eqsp32.configCAN(CAN_125K, 0x120);                 // Accept only messages with ID 0x120
     * eqsp32.configCAN(CAN_250K, 0x000, true);           // Enable loopback (self-receive)
     */
    bool configCAN(CanBitRates CAN_BITRATE, uint32_t canID = 0, bool loopBack = false);


    /**
     * @brief Configures the CAN bus to filter messages by Node ID only (CANopen-style).
     * 
     * This setup accepts all Function Codes for the specified Node ID,
     * making it ideal for CANopen-style or other node-addressed protocols.
     * 
     * @note Broadcast messages like NMT (0x000) or SYNC (0x080) are NOT received,
     * since they use Node ID 0 and are outside this filter.
     * For accepting broadcast messages like NMT, configCAN() should be used to accept ALL IDs and implement software filtering
     * for function codes, NMT (0x000), SYNC (0x080), etc.
     * 
     * This filter always runs in normal mode (for loopback testing use configCAN()).
     * 
     * @param CAN_BITRATE The bit rate to initialize the CAN interface with (e.g., CAN_500K).
     * @param nodeID The Node ID to filter for (1–127).
     * 
     * @return true if configuration is successful and node ID within valid range, false otherwise.
     * 
     * @example
     * eqsp32.configCANNode(CAN_500K, 0x21);    // Accepts all PDOs, SDOs, EMCY for Node ID 33 (0x21).
     */
    bool configCANNode(CanBitRates CAN_BITRATE, uint8_t nodeID);


    /**
     * @brief Transmits a CAN message using the EQSP32 CAN interface.
     * 
     * This function sends a standard 11-bit CAN message using the built-in TWAI controller.
     * The message structure must be pre-filled with an identifier, data payload, and data length.
     * Transmission is automatically handled, including support for loopback mode if enabled.
     * 
     * The function is non-blocking—if the CAN bus is not ready or the transmit queue is full,
     * it returns immediately with `false`.
     * 
     * @param canMessage A `CanMessage` struct containing the CAN ID, data bytes, and data length.
     *                   Extended and remote frames are not supported with this transmission method.
     * 
     * @return true if the message was successfully queued for transmission, false otherwise.
     * 
     * @example
     * CanMessage msg = {};
     * msg.identifier = 0x120;
     * msg.data_length_code = 3;
     * msg.data[0] = 0xAA;
     * msg.data[1] = 0xBB;
     * msg.data[2] = 0xCC;
     * 
     * bool success = eqsp32.transmitCANFrame(msg);  // Transmit the CAN message
     */
    bool transmitCANFrame(CanMessage canMessage);


    /**
     * @brief Receives a CAN message using the EQSP32 CAN interface.
     * 
     * This function attempts to retrieve a standard 11-bit CAN frame from the TWAI receive queue.
     * It operates in a non-blocking manner; if no message is available, the function returns immediately with `false`.
     * 
     * The received data, including the identifier, payload, and length, is stored in the provided `CanMessage` structure.
     * 
     * @param canMessage A reference to a `CanMessage` struct where the received data will be stored.
     * 
     * @return true if a message was successfully received and stored in the struct, false otherwise.
     * 
     * @example
     * CanMessage msg;
     * if (eqsp32.receiveCANFrame(msg)) {
     *     Serial.printf("Received CAN frame: ID=0x%03X DLC=%d\n", msg.identifier, msg.data_length_code);
     * }
     */
    bool receiveCANFrame(CanMessage &canMessage);


    /**
     * @brief Retrieves the current Wi-Fi connection status of the EQSP32 module.
     * 
     * This function returns the current Wi-Fi status, indicating whether the EQSP32 is connected, disconnected,
     * reconnecting, or scanning for available networks. The returned value corresponds to the `EQ_WifiStatus` enum.
     * 
     * The possible return values are:
     * - EQ_WF_DISCONNECTED (0): Not connected to any Wi-Fi network.
     * - EQ_WF_CONNECTED (1): Successfully connected to a Wi-Fi network.
     * - EQ_WF_RECONNECTING (2): Attempting to reconnect after disconnection.
     * - EQ_WF_SCANNING (3): Scanning for available networks.
     * 
     * @return The current Wi-Fi status as an `EQ_WifiStatus` enum.
     * 
     * @example
     * EQSP32 eqsp32;
     * EQ_WifiStatus wifiStatus = eqsp32.getWiFiStatus();
     * if (wifiStatus == EQ_WF_CONNECTED) {
     *     Serial.println("Wi-Fi is connected.");
     * } else {
     *     Serial.println("Wi-Fi is not connected.");
     * }
     */
#if EQSP32_IOT_ENABLED
    EQ_WifiStatus getWiFiStatus();
#endif


    /**
     * @brief Retrieves the current Ethernet connection status of the EQSP32 module.
     * 
     * This function returns the current Ethernet status of the EQSP32, indicating whether a cable is plugged in,
     * whether the Ethernet connection is established and online, or if the Ethernet interface has been stopped.
     * The returned value corresponds to the `EQ_EthernetStatus` enum.
     * 
     * The possible return values are:
     * - EQ_ETH_DISCONNECTED (0): No Ethernet cable detected or no link.
     * - EQ_ETH_CONNECTED (1): Ethernet is connected and online.
     * - EQ_ETH_PLUGGED_IN (2): Cable is detected, but connection is not yet online (e.g., IP not acquired).
     * - EQ_ETH_STOPPED (3): Ethernet interface is stopped, disabled or not detected (might be non-ethernet EQSO32 version).
     * 
     * @return The current Ethernet status as an `EQ_EthernetStatus` enum.
     * 
     * @example
     * EQSP32 eqsp32;
     * EQ_EthernetStatus ethStatus = eqsp32.getEthernetStatus();
     * if (ethStatus == EQ_ETH_CONNECTED) {
     *     Serial.println("Ethernet is online.");
     * } else {
     *     Serial.println("Ethernet is not connected or not ready.");
     * }
     */
    EQ_EthernetStatus getEthernetStatus();
#if EQSP32_IOT_ENABLED

    /**
     * @brief Retrieves the current MQTT broker connection status of the EQSP32 module.
     *
     * This function returns the current MQTT status of the EQSP32, indicating whether the device is connected
     * to an MQTT broker, currently attempting to connect, disconnected (and not trying), or if MQTT has not been
     * initialized/configured yet. The returned value corresponds to the `EQ_MQTTBrokerStatus` enum.
     *
     * The possible return values are:
     * - EQ_MQTT_DISCONNECTED (0): No connection with broker, not trying.
     * - EQ_MQTT_CONNECTED (1): Connected to the MQTT broker.
     * - EQ_MQTT_CONNECTING (2): Not connected yet; the system is currently trying to connect.
     * - EQ_MQTT_NO_INIT (0xFF): MQTT has not been initialized or setup.
     *
     * @return The current MQTT broker status as an `EQ_MQTTBrokerStatus` enum.
     *
     * @example
     * EQSP32 eqsp32;
     * EQ_MQTTBrokerStatus mqttStatus = eqsp32.getMQTTStatus();
     * if (mqttStatus == EQ_MQTT_CONNECTED) {
     *     Serial.println("MQTT is connected.");
     * } else if (mqttStatus == EQ_MQTT_CONNECTING) {
     *     Serial.println("MQTT is connecting...");
     * } else if (mqttStatus == EQ_MQTT_NO_INIT) {
     *     Serial.println("MQTT not initialized.");
     * } else {
     *     Serial.println("MQTT disconnected.");
     * }
     */
    EQ_MQTTBrokerStatus getMQTTStatus();

    /**
     * @brief Retrieves the current Bluetooth Low Energy (BLE) status of the EQSP32 module.
     * 
     * This function returns the current BLE state of the EQSP32, indicating whether the BLE
     * subsystem is advertising, connected to a client, subscribed to notifications, or
     * not initialized. The returned value corresponds to the `EQ_BleStatus` enum.
     * 
     * The possible return values are:
     * - EQ_BLE_DISCONNECTED (0): BLE is initialized but not connected and not advertising.
     * - EQ_BLE_CONNECTED (1): BLE is connected to a client, but no active notification
     *   subscriptions are present.
     * - EQ_BLE_ADVERTISING (2): BLE is advertising and discoverable by nearby BLE devices.
     * - EQ_BLE_SUBSCRIBED (3): BLE is connected to a client and the client has subscribed
     *   to notification streams.
     * - EQ_BLE_NO_INIT (255): BLE has not been initialized or is not managed by the EQSP32
     *   library (for example when Erqos IoT services are disabled, or with
     *   `bleBroadcastingMins = EQ_BLE_MANUAL` until the first `startBle()` has started it).
     * 
     * @return The current BLE status as an `EQ_BleStatus` enum.
     * 
     * @example
     * EQ_BleStatus bleStatus = eqsp32.getBleStatus();
     * 
     * if (bleStatus == EQ_BLE_ADVERTISING) {
     *     Serial.println("BLE advertising and ready for connection.");
     * } else if (bleStatus == EQ_BLE_CONNECTED) {
     *     Serial.println("BLE client connected.");
     * } else if (bleStatus == EQ_BLE_SUBSCRIBED) {
     *     Serial.println("BLE notifications active.");
     * } else if (bleStatus == EQ_BLE_DISCONNECTED) {
     *     Serial.println("BLE initialized but not connected.");
     * } else if (bleStatus == EQ_BLE_NO_INIT) {
     *     Serial.println("BLE not initialized.");
     * }
     */
    EQ_BleStatus getBleStatus();


    // WiFi control
    /**
     * @brief Enables Wi-Fi connectivity on the EQSP32.
     * 
     * This function attempts to start Wi-Fi and connect the EQSP32 to a wireless
     * network.
     * 
     * This function is intended for use when Erqos IoT handling is enabled,
     * allowing the application to control Wi-Fi while the EQSP32 library
     * manages the connection workflow internally.
     * 
     * If Erqos IoT handling is disabled and custom Wi-Fi management is used
     * instead, this function is not used and always returns `false`.
     * 
     * If `newSSID` and `newPASS` are left empty, the function tries to connect
     * using the Wi-Fi credentials currently stored in flash memory, if available.
     * 
     * If `newSSID` and `newPASS` are provided, they overwrite any previously
     * stored Wi-Fi credentials and the EQSP32 attempts to connect using the new
     * values.
     * 
     * The function returns `false` if Wi-Fi cannot begin a connection attempt,
     * such as when no valid credentials are available or another condition is
     * preventing Wi-Fi startup.
     * 
     * Wi-Fi power save: with Erqos IoT handling enabled, the library runs Wi-Fi
     * without power-save sleep, also while Bluetooth is on, so the EQSP32
     * answers requests over Wi-Fi (ping, Modbus TCP, HTTP) in a few milliseconds.
     * A program that prefers lower power can call `WiFi.setSleep(true)` after
     * `begin()`; each request to the EQSP32 then waits for the router's next
     * DTIM beacon (often 100 ms or more).
     * 
     * @param newSSID Optional new Wi-Fi SSID to use and store. If left empty,
     *                the EQSP32 uses the saved SSID & password from flash memory.
     * @param newPASS Optional new Wi-Fi password to use and store. If left empty,
     *                the EQSP32 uses the saved SSID & password from flash memory.
     * 
     * @return `true` if Wi-Fi was successfully allowed to start and is attempting
     *         to connect, `false` if Wi-Fi could not begin the connection process.
     * 
     * @example
     * if (eqsp32.startWiFi()) {
     *     Serial.println("Wi-Fi is starting with saved credentials.");
     * } else {
     *     Serial.println("Wi-Fi could not start.");
     * }
     * 
     * @example
     * if (eqsp32.startWiFi("MySSID", "MyPassword")) {
     *     Serial.println("Wi-Fi is starting with new credentials.");
     * } else {
     *     Serial.println("Wi-Fi could not start with the provided credentials.");
     * }
     */
    bool startWiFi(String newSSID = "", String newPASS = "");
    #define startWIFI() startWiFi()

    /**
     * @brief Disables Wi-Fi connectivity on the EQSP32.
     * 
     * This function attempts to stop Wi-Fi and disconnect the EQSP32 from the
     * currently active wireless network.
     * 
     * This function is intended for use when Erqos IoT handling is enabled,
     * allowing the application to control Wi-Fi while the EQSP32 library
     * manages the connection workflow internally.
     * 
     * If Erqos IoT handling is disabled and custom Wi-Fi management is used
     * instead, this function is not used and always returns `false`.
     * 
     * If Wi-Fi is currently active, the function attempts to disconnect it and
     * stop the Wi-Fi interface.
     * 
     * @return `true` if Wi-Fi was successfully disconnected and stopped,
     *         `false` if Wi-Fi was not active or could not be stopped.
     * 
     * @example
     * if (eqsp32.stopWiFi()) {
     *     Serial.println("Wi-Fi stopped successfully.");
     * } else {
     *     Serial.println("Wi-Fi was not active or could not be stopped.");
     * }
     */
    bool stopWiFi();
    #define stopWIFI() stopWiFi()

    /**
     * @brief Clears the stored Wi-Fi credentials on the EQSP32.
     * 
     * This function deletes the Wi-Fi credentials currently stored in flash
     * memory.
     * 
     * This function is intended for use when Erqos IoT handling is enabled,
     * allowing the application to control Wi-Fi while the EQSP32 library
     * manages the connection workflow internally.
     * 
     * If Erqos IoT handling is disabled and custom Wi-Fi management is used
     * instead, this function is not used and always returns `false`.
     * 
     * Clearing Wi-Fi credentials automatically stops Wi-Fi and disconnects the
     * EQSP32 from the current wireless network, if Wi-Fi is active.
     * 
     * After clearing the stored credentials, the EQSP32 resets the Wi-Fi
     * credentials to the default values defined in `EQSP32Configs`, which may
     * be empty if no developer defaults were provided.
     * 
     * @return `true` if the stored Wi-Fi credentials were successfully cleared,
     *         `false` if the credentials could not be cleared.
     * 
     * @example
     * if (eqsp32.clearWiFi()) {
     *     Serial.println("Wi-Fi credentials cleared.");
     * } else {
     *     Serial.println("Wi-Fi credentials could not be cleared.");
     * }
     */
    bool clearWiFi();
    #define clearWIFI() clearWiFi()


    // BLE control
    /**
     * @brief Enables Bluetooth Low Energy (BLE) advertising on the EQSP32.
     * 
     * This function enables BLE advertising, allowing nearby BLE clients
     * (such as the EQConnect mobile application) to discover and connect
     * to the EQSP32.
     * 
     * If BLE is already advertising, connected, or has an active client
     * subscription, the function does not restart advertising and returns `false`.
     * 
     * Advertising starts within about 50 ms and lasts a full advertising window
     * (`bleBroadcastingMins`), as after a short press of the BOOT button.
     *
     * With `bleBroadcastingMins = EQ_BLE_MANUAL` the application alone starts
     * and stops BLE:
     * - The first call starts the BLE stack and advertising (within about
     *   50 ms; `getBleStatus()` is `EQ_BLE_NO_INIT` until then). The stack
     *   takes about 64 KB of RAM and keeps it until the next restart, also
     *   after `stopBle()`.
     * - It is refused (`false`) when less than 65 KB of RAM is free. With
     *   verbose on, a system message gives the free RAM; with less than 80 KB
     *   free, the start goes ahead with a warning.
     * - Advertising has no window: it stays on until `stopBle()`, and it
     *   starts again after an EQConnect client disconnects.
     * - Called during a connection after `stopBle()`, it returns `true` and
     *   advertising starts again after the disconnect.
     *
     * @return `true` if BLE was ready and successfully started advertising,
     *         `false` if BLE was already advertising, connected, subscribed,
     *         or could not start advertising (also: too little free RAM for
     *         the first start with `EQ_BLE_MANUAL`).
     * 
     * @example
     * if (eqsp32.startBle()) {
     *     Serial.println("BLE started and advertising.");
     * } else {
     *     Serial.println("BLE was already active or failed to start.");
     * }
     */
    bool startBle();
    #define startBLE() startBle()


    /**
     * @brief Stops Bluetooth Low Energy (BLE) advertising on the EQSP32.
     * 
     * This function stops BLE advertising and makes the EQSP32 no longer
     * discoverable over BLE.
     * 
     * For advertising to stop successfully, BLE must currently be in the
     * `EQ_BLE_ADVERTISING` state. If there is an active BLE connection or
     * an active client subscription, the function returns `false` and BLE
     * remains active.
     * 
     * After stopping BLE advertising, the BLE status transitions from
     * `EQ_BLE_ADVERTISING` to `EQ_BLE_DISCONNECTED`, within about 50 ms.
     *
     * With `bleBroadcastingMins = EQ_BLE_MANUAL`:
     * - Advertising stays off until the next `startBle()`. The BLE stack keeps
     *   its RAM until the next restart.
     * - During a connection it returns `true`: the client stays connected, and
     *   advertising does not start again after the disconnect.
     *
     * @return `true` if BLE advertising was successfully stopped,
     *         `false` if BLE was not advertising, was not initialized,
     *         had an active connection/subscription, or could not be stopped
     *         (with `EQ_BLE_MANUAL`: `false` only if BLE was already off).
     * 
     * @example
     * if (eqsp32.stopBle()) {
     *     Serial.println("BLE advertising stopped.");
     * } else {
     *     Serial.println("BLE was not advertising or could not be stopped.");
     * }
     */
    bool stopBle();
    #define stopBLE() stopBle()

    /**
     * @brief Updates MQTT credentials and enable/disable behavior, persisting settings to flash.
     *
     * This function updates the MQTT broker authentication credentials (username/password) and the MQTT enabled
     * state, and stores them in flash memory. The stored values are automatically applied after reset and will be
     * used for subsequent MQTT connection attempts.
     *
     * Username and password are allowed to be empty strings, to support brokers that do not require authentication.
     *
     * @important
     * - Any values provided for `mqttUserName` and `mqttPassword` will overwrite the currently stored credentials.
     * - If the developer does not want to overwrite the stored credentials, they must pass the existing credentials.
     * - If only the enabled state needs to change, use the overloaded function `updateMQTT(bool enableMqtt)`
     *   to avoid modifying stored credentials.
     *
     * The `enableMqtt` flag is also stored in flash and applied after reset. When enabled, the EQSP32 will attempt
     * to connect to the configured MQTT broker. When disabled, the EQSP32 will ignore MQTT and will not attempt
     * connections.
     *
     * With the Erqos IoT core disabled (`disableErqosIoT` in `EQSP32Configs`), this call does nothing: MQTT does
     * not run in that mode, and the stored settings are left as they are.
     *
     * @param mqttUserName MQTT username to store (may be empty).
     * @param mqttPassword MQTT password to store (may be empty).
     * @param enableMqtt   Enables or disables MQTT auto-connection behavior (persisted to flash).
     *
     * @example
     * // Enable MQTT with credentials:
     * eqsp32.updateMQTT("user", "pass", true);
     *
     * @example
     * // Enable MQTT without authentication:
     * eqsp32.updateMQTT("", "", true);
     *
     * @example
     * // Disable MQTT without changing credentials (preferred):
     * eqsp32.updateMQTT(false);
     *
     * @example
     * // Keep existing credentials but enable MQTT (pass existing values explicitly):
     * eqsp32.updateMQTT(existingUser, existingPass, true);
     */
    void updateMQTT(String mqttUserName, String mqttPassword, bool enableMqtt);

    /**
     * @brief Enables or disables MQTT behavior, persisting the setting to flash.
     *
     * This overload updates only the MQTT enabled state without modifying stored MQTT credentials.
     * The `enableMqtt` value is stored in flash and applied after reset. When enabled, the EQSP32 will
     * attempt MQTT connections; when disabled, it will ignore MQTT and will not attempt to connect.
     *
     * With the Erqos IoT core disabled (`disableErqosIoT` in `EQSP32Configs`), this call does nothing: MQTT does
     * not run in that mode, and the stored settings are left as they are.
     *
     * @param enableMqtt Enables (`true`) or disables (`false`) MQTT auto-connection behavior (persisted to flash).
     */
    void updateMQTT(bool enableMqtt);
    

    /**
     * @brief Returns the current IP address of the EQSP32 device.
     *
     * If the device is not online (neither Ethernet nor Wi-Fi connected), the function returns "0.0.0.0".
     * If the device is online, it returns the IP address of the active interface:
     * - Ethernet IP address if Ethernet is connected.
     * - Wi-Fi IP address if Wi-Fi is connected and Ethernet is not.
     *
     * @return String representing the device's current IP address, or "0.0.0.0" if offline.
     */
    String localIP();
#endif


    /**
     * @brief Returns the current Ethernet IP address of the EQSP32 device.
     *
     * If the device is connected to Ethernet, this function returns its assigned
     * Ethernet IP address as a String.
     *
     * If Ethernet is not connected, the function returns "0.0.0.0", even if the device
     * is online via Wi-Fi.
     *
     * @return String representing the Ethernet IP address, or "0.0.0.0" if Ethernet is not connected.
     */
    String ethernetIP();


    /**
     * @brief Checks if the EQSP32 device is currently online via either Wi-Fi or Ethernet.
     *
     * This function determines whether the EQSP32 module is currently connected to a network.
     * It returns true if either the Wi-Fi interface is connected (`EQ_WF_CONNECTED`) or the Ethernet interface
     * is connected and online (`EQ_ETH_CONNECTED`). If neither interface is connected, it returns false.
     *
     * EQSP32_Lite: true if Ethernet is connected (`EQ_ETH_CONNECTED`), or if the program's own Wi-Fi station is
     * connected and has an IP address. The library only reads the Wi-Fi state; it never starts or stops Wi-Fi.
     * An access point that the program runs does not count as online.
     *
     * This is useful for checking network availability before attempting operations that require
     * internet access.
     *
     * @return true if either Wi-Fi or Ethernet is connected and online, false otherwise.
     *
     * @example
     * EQSP32 eqsp32;
     * if (eqsp32.isDeviceOnline()) {
     *     Serial.println("Device is online.");
     * } else {
     *     Serial.println("Device is offline.");
     * }
     */
    bool isDeviceOnline();
#if EQSP32_IOT_ENABLED


    /**
     * @brief Returns the current Wi-Fi IP address of the EQSP32 device.
     *
     * If the device is connected to Wi-Fi, this function returns its assigned
     * Wi-Fi IP address as a String.
     * 
     * If Wi-Fi is not connected, the function returns "0.0.0.0", even if the device
     * is online via Ethernet.
     *
     * @return String representing the Wi-Fi IP address, or "0.0.0.0" if Wi-Fi is not connected.
     */
    String wifiIP();


    /**
     * @brief Retrieves the user-defined name of the EQSP32 device.
     * 
     * This function returns the current name assigned to the EQSP32 device by the end user.
     * The name is stored persistently and used across various services and interfaces for
     * identification and presentation.
     * 
     * The device name is internally applied in:
     * - BLE advertising and identification (takes effect only after reboot)
     * - Web server hostname: access via `http://DeviceName.local:8000` (answered by the unit itself, mDNS, while the IoT core and Arduino OTA are on), via `http://DeviceName.home:8000` where the router uses .home, or via the IP address. Spaces from DeviceName are replaced with dashes and special characters are removed. After a device name change, a restart of the device might be needed
     * - Arduino OTA (used as the OTA target name)
     * - Home Assistant auto-discovery (used as the device name in the discovered MQTT device)
     * 
     * @note This name is editable by the end user at any time from EQConnect.
     * 
     * @return The user-defined device name as an Arduino `String`.
     * 
     * @example
     * EQSP32 eqsp32;
     * String name = eqsp32.getDeviceName();
     * Serial.print("Device Name: ");
     * Serial.println(name);
     */
    String getDeviceName();

    
    /**
     * @brief Sets the user-defined device name of the EQSP32.
     * 
     * This function validates and applies a new device name for the EQSP32.
     * 
     * If the new name is valid, it is saved internally and the required system
     * updates are triggered, such as persistence to flash memory and refresh of
     * services that use the device name, for example the OTA host name.
     * 
     * If the provided name is the same as the current one, the function returns
     * `true` without making further changes.
     * 
     * @param newDeviceName The new device name to validate and apply.
     * 
     * @return `true` if the device name was accepted,
     *         `false` if the device name was rejected.
     * 
     * @example
     * if (eqsp32.setDeviceName("Boiler Room Controller")) {
     *     Serial.println("Device name updated.");
     * } else {
     *     Serial.println("Invalid device name.");
     * }
     */
    bool setDeviceName(String newDeviceName);


    /**
     * @brief Retrieves the generated Device ID used by the system.
     * 
     * This function returns the current Device ID used internally for
     * MQTT topic generation and system identification.
     * 
     * The Device ID is generated automatically using the device name
     * configured via EQConnect and follows this format:
     * 
     *     EQ_{sanitized_device_name}
     * 
     * Where:
     * - The prefix "EQ_" is added automatically.
     * - Spaces in the device name are replaced with underscores (_).
     * - Special characters are removed.
     * 
     * Example:
     * If the configured device name is:
     *     My EQSP32!
     * 
     * The generated Device ID becomes:
     *     EQ_My_EQSP32
     * 
     * The Device ID is persistent across reboots but will change
     * if the device name is modified in EQConnect.
     * 
     * This ID is internally used in MQTT topic generation and may
     * also be used by developers for external integrations.
     * 
     * @return The generated Device ID as an Arduino `String`.
     * 
     * @example
     * EQSP32 eqsp32;
     * String id = eqsp32.getDeviceID();
     * Serial.print("Device ID: ");
     * Serial.println(id); // Example output: EQ_My_EQSP32
     */
    String getDeviceID();
#endif



    /**
     * @brief Sets the time zone of the local-time functions, as the EQConnect app does.
     *
     * The zone is a POSIX TZ string, the format the Arduino core's configTzTime() takes. Use one of the
     * EQ_TZ_... presets (EQ_TZ_CENTRAL_EUROPE, EQ_TZ_EASTERN_EUROPE, ...) or a string of your own: the offset is the
     * hours west of UTC, so UTC+2 is written "-2" (see the presets for the format). A zone name such as
     * "Europe/Athens" is not a POSIX TZ string and is refused. The library stores the zone in flash, reads it back,
     * and only then applies it to the clock; the NTP time sync keeps running. The zone stays set after a restart.
     * In EQSP32 with the IoT core on, EQConnect sets the same zone: the last one set applies.
     * The call returns when this is done; it waits for the flash write, usually a few ms.
     * A program can also set its own zone with configTzTime() (or setenv("TZ") and tzset()) and never call this
     * function: with no zone set here or in EQConnect, the library leaves the zone of the clock as the program set it.
     * A zone stored here is applied again at every begin().
     *
     * @param posixTz  POSIX TZ string, at most EQ_TZ_POSIX_MAX_LEN characters, e.g. EQ_TZ_EASTERN_EUROPE.
     * @param country  (Optional) Country name, shown in EQConnect.
     * @param city     (Optional) City name, shown in EQConnect.
     * @return true when the zone is stored and in use. false when nothing changed: before begin(), for a string that
     *         is empty, too long or not a POSIX TZ string, when the flash write fails, in a HIL run (the clock takes
     *         no zone there), or when EQConnect is setting a zone at the same moment and does not finish within 1 s.
     *
     * @example
     * eqsp32.begin();
     * eqsp32.setTimezone(EQ_TZ_EASTERN_EUROPE, "Greece", "Athens");
     * eqsp32.setTimezone("CST6CDT,M3.2.0,M11.1.0");     // US Central, a string of your own
     */
    bool setTimezone(String posixTz, String country = "", String city = "");

    /**
     * @brief Returns the time zone the clock uses, as a POSIX TZ string.
     *
     * The zone in use, whether setTimezone() or EQConnect set it (also after a restart) or the program set it with
     * configTzTime(). A zone that was not applied never shows here, so comparing this string with the zone you set
     * tells you whether that zone is in use.
     *
     * @return The POSIX TZ string, or "" when no zone is set (the clock then uses UTC).
     */
    String getTimezone();

    /**
     * @brief Prints the current local time to the serial output in a human-readable format.
     * 
     * This function retrieves the current local time using the configured NTP server or default system time if the NTP is not synchronized. 
     * If the local time cannot be obtained, it logs an error message. Otherwise, it prints the time in the format:
     * "Day, Month Date Year Hour:Minute:Second".
     * 
     * @note The function uses a timeout to retrieve the local time. If synchronization fails within this time, 
     *       the function logs an error and exits.
     * 
     * @attention Ensure that the NTP server has been successfully configured and the system time is synchronized to get an accurate timestamp.
     * 
     * @example
     * EQSP32 eqsp32;
     * eqsp32.printLocalTime(); // Prints the current local time or logs an error if unavailable.
     */
    void printLocalTime();


    /**
     * @brief Checks if the local time is synchronized with the NTP server.
     * 
     * This function verifies whether the local system time has been synchronized with the NTP server
     * or if only the default system time is available.
     * 
     * @return true if the local time is synchronized with the NTP server, false only default time is available.
     * 
     * @attention This function is helpful to determine whether the timestamps used for logging and operations are accurate.
     * 
     * @example
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     // Proceed with time-dependent operations
     * } else {
     *     // Handle unsynchronized time
     * }
     */
    bool isLocalTimeSynced();

    
    /**
     * @brief Retrieves the current weekday from the local time.
     * 
     * This function returns the current day of the week based on the local system time. 
     * If the local time cannot be obtained within the timeout, the function logs an error and returns EQ_SUNDAY.
     * 
     * The return value corresponds to the EQ_WeekDay enum, where:
     * - EQ_SUNDAY = 0
     * - EQ_MONDAY = 1
     * - EQ_TUESDAY = 2
     * - EQ_WEDNESDAY = 3
     * - EQ_THURSDAY = 4
     * - EQ_FRIDAY = 5
     * - EQ_SATURDAY = 6
     * 
     * @return The current local weekday as an EQ_WeekDay enum. If unsuccessful, returns EQ_SUNDAY.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * EQ_WeekDay weekday = eqsp32.getLocalWeekDay();
     * ::Serial.printf("Current Weekday (Numeric): %d\n", weekday);
     * 
     * @example
     * // Check if today is Monday
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     if (eqsp32.getLocalWeekDay() == EQ_MONDAY) {
     *         ::Serial.println("Today is Monday!");
     *     } else {
     *         ::Serial.println("It is not Monday.");
     *     }
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual weekday.");
     * }
     */
    EQ_WeekDay getLocalWeekDay();


    /**
     * @brief Retrieves the current day of the year from the local time.
     * 
     * This function returns the current day of the year (1-366) based on the local system time.
     * If the local time cannot be obtained within the timeout, the function logs an error and returns 0.
     * 
     * The returned value represents the day count from the start of the year:
     * - January 1st returns 1
     * - December 31st returns 365 (or 366 in a leap year)
     * 
     * @return The current local day of the year (1-366). If unsuccessful, returns 0.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int yearDay = eqsp32.getLocalYearDay();
     *     ::Serial.printf("Today is the %dth day of the year.\n", yearDay);
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual day of the year.");
     * }
     * 
     * @example
     * // Check if today is the first day of the year
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     if (eqsp32.getLocalYearDay() == 1) {
     *         ::Serial.println("Happy New Year!");
     *     } else {
     *         ::Serial.printf("We are on day %d of the year.\n", eqsp32.getLocalYearDay());
     *     }
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual day of the year.");
     * }
     */
    int getLocalYearDay();


    /**
     * @brief Retrieves the current year from the local time.
     * 
     * This function returns the current year based on the local system time.
     * If the local time cannot be obtained within the timeout, the function logs an error and returns 0.
     * 
     * The returned value is the full four-digit year (e.g., 2024).
     * 
     * @return The current local year (e.g., 2024). If unsuccessful, returns 0.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int year = eqsp32.getLocalYear();
     *     ::Serial.printf("Current Year: %d\n", year);
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual year.");
     * }
     * 
     * @example
     * // Check if the current year is valid and synchronized
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int year = eqsp32.getLocalYear();
     *     if (year > 2000) {
     *         ::Serial.printf("The current year is: %d\n", year);
     *     } else {
     *         ::Serial.println("Invalid year, time may not be correctly set.");
     *     }
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual year.");
     * }
     */
    int getLocalYear();


    /**
     * @brief Retrieves the current month from the local time.
     * 
     * This function returns the current month (1-12) based on the local system time.
     * If the local time cannot be obtained within the timeout, the function logs an error and returns 0.
     * 
     * The returned value represents the month as:
     * - January returns 1
     * - February returns 2
     * - ...
     * - December returns 12
     * 
     * @return The current local month (1-12). If unsuccessful, returns 0.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int month = eqsp32.getLocalMonth();
     *     ::Serial.printf("Current Month: %d\n", month);
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual month.");
     * }
     * 
     * @example
     * // Check if it is December
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     if (eqsp32.getLocalMonth() == 12) {
     *         ::Serial.println("It is December!");
     *     } else {
     *         ::Serial.printf("The current month is: %d\n", eqsp32.getLocalMonth());
     *     }
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual month.");
     * }
     */
    int getLocalMonth();


    /**
     * @brief Retrieves the current day of the month from the local time.
     * 
     * This function returns the current day of the month (1-31) based on the local system time.
     * If the local time cannot be obtained within the timeout, the function logs an error and returns 0.
     * 
     * The returned value represents the specific day in the current month:
     * - The first day of the month returns 1
     * - The last day of the month (varies from 28 to 31) returns the respective value
     * 
     * @return The current local day of the month (1-31). If unsuccessful, returns 0.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int day = eqsp32.getLocalMonthDay();
     *     ::Serial.printf("Current Day of the Month: %d\n", day);
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual day of the month.");
     * }
     * 
     * @example
     * // Check if today is the first of the month
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     if (eqsp32.getLocalMonthDay() == 1) {
     *         ::Serial.println("Today is the first day of the month!");
     *     } else {
     *         ::Serial.printf("We are on day %d of the month.\n", eqsp32.getLocalMonthDay());
     *     }
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual day of the month.");
     * }
     */
    int getLocalMonthDay();


    /**
     * @brief Retrieves the current hour from the local time.
     * 
     * This function returns the current hour (0-23) based on the local system time. If the local time cannot be 
     * obtained within the timeout, the function logs an error and returns 0.
     * 
     * @return The current local hour (0-23) if successful, 0 otherwise.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * int hour = eqsp32.getLocalHour();
     * ::Serial.printf("Current Hour: %d\n", hour);
     * 
     * @example
     * // Check synchronization first
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int hour = eqsp32.getLocalHour();
     *     ::Serial.printf("Current Hour: %d\n", hour);
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual local hour.");
     * }
     */
    int getLocalHour();


    /**
     * @brief Retrieves the current minutes from the local time.
     * 
     * This function returns the current minutes (0-59) based on the local system time. If the local time cannot be 
     * obtained within the timeout, the function logs an error and returns 0.
     * 
     * @return The current local minutes (0-59) if successful, 0 otherwise.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * int mins = eqsp32.getLocalMins();
     * ::Serial.printf("Current Minutes: %d\n", mins);
     * 
     * @example
     * // Check synchronization first
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int mins = eqsp32.getLocalMins();
     *     ::Serial.printf("Current Minutes: %d\n", mins);
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual local minutes.");
     * }
     */
    int getLocalMins();


    /**
     * @brief Retrieves the current seconds from the local time.
     * 
     * This function returns the current seconds (0-59) based on the local system time.
     * If the local time cannot be obtained within the timeout, the function logs an error and returns 0.
     * 
     * The returned value represents the current second count within the minute:
     * - The start of a new minute returns 0
     * - The last second before the next minute returns 59
     * 
     * @return The current local seconds (0-59). If unsuccessful, returns 0.
     * 
     * @attention This function will return the default time if isLocalTimeSynced() is false!
     * 
     * @example
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     int seconds = eqsp32.getLocalSecs();
     *     ::Serial.printf("Current Seconds: %d\n", seconds);
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual seconds.");
     * }
     * 
     * @example
     * // Check if we are at the start of a new minute
     * EQSP32 eqsp32;
     * if (eqsp32.isLocalTimeSynced()) {
     *     if (eqsp32.getLocalSecs() == 0) {
     *         ::Serial.println("A new minute has started!");
     *     } else {
     *         ::Serial.printf("Current second: %d\n", eqsp32.getLocalSecs());
     *     }
     * } else {
     *     ::Serial.println("Local time is not synchronized. Unable to fetch actual seconds.");
     * }
     */
    int getLocalSecs();

    /**
     * @brief Retrieves the number of full days the EQSP32 has been running since power-up.
     * 
     * This function returns the number of whole days (24-hour periods) that have passed
     * since the EQSP32 was last powered on or reset.
     * 
     * It is based on the internal uptime counter and is useful for monitoring
     * system runtime, debugging, and diagnostics.
     * 
     * @return The uptime in full days as an `int`.
     * 
     * @example
     * EQSP32 eqsp32;
     * int days = eqsp32.getUptimeDays();
     * Serial.print("Uptime (days): ");
     * Serial.println(days);
     */
    int getUptimeDays();


    /**
     * @brief Retrieves the current hour value (0–23) from the uptime counter.
     * 
     * This function returns the number of full hours that have passed
     * since the last full 24-hour period (i.e., the hours within the current uptime day).
     * 
     * For example, if the device has been running for 1 day and 5 hours,
     * this function will return `5`.
     * 
     * It is useful for building a full uptime breakdown in days, hours, minutes, and seconds.
     * 
     * @return The number of uptime hours within the current day (0–23).
     * 
     * @example
     * EQSP32 eqsp32;
     * int h = eqsp32.getUptimeHours();
     * Serial.print("Hours today: ");
     * Serial.println(h);
     */
    int getUptimeHours();


    /**
     * @brief Retrieves the current minute value (0–59) from the uptime counter.
     * 
     * This function returns the number of full minutes that have passed
     * since the last full hour of uptime (i.e., the minutes within the current uptime hour).
     * 
     * For example, if the device has been running for 1 day, 5 hours, and 42 minutes,
     * this function will return `42`.
     * 
     * It is useful for building a complete uptime display in days, hours, minutes, and seconds.
     * 
     * @return The number of uptime minutes within the current hour (0–59).
     * 
     * @example
     * EQSP32 eqsp32;
     * int m = eqsp32.getUptimeMinutes();
     * Serial.print("Minutes this hour: ");
     * Serial.println(m);
     */
    int getUptimeMinutes();


    /**
     * @brief Retrieves the current second value (0–59) from the uptime counter.
     * 
     * This function returns the number of full seconds that have passed
     * since the last full minute of uptime (i.e., the seconds within the current uptime minute).
     * 
     * For example, if the device has been running for 1 day, 5 hours, 42 minutes, and 17 seconds,
     * this function will return `17`.
     * 
     * It is useful for building a complete uptime display in days, hours, minutes, and seconds.
     * 
     * @return The number of uptime seconds within the current minute (0–59).
     * 
     * @example
     * EQSP32 eqsp32;
     * int s = eqsp32.getUptimeSeconds();
     * Serial.print("Seconds this minute: ");
     * Serial.println(s);
     */
    int getUptimeSeconds();


    /**
     * @brief Prints the system uptime in a human-readable format.
     * 
     * This function retrieves the number of days, hours, minutes, and seconds
     * the EQSP32 has been running since power-up, and prints it to the default `Serial` output.
     * 
     * Format:
     * 
     *     Uptime: <days>d <hours>h <minutes>m <seconds>s
     * 
     * Example output:
     * 
     *     Uptime: 3d 12h 45m 8s
     * 
     * Useful for quick debugging, logging, or diagnostics from the serial console.
     * 
     * @note Output is printed to the global `Serial` object
     * 
     * @example
     * EQSP32 eqsp32;
     * eqsp32.printUptime();
     */
    void printUptime();


    /**
     * @brief Retrieves the current local time as a Unix timestamp.
     * 
     * This function returns the current local time (with timezone offset applied) as a Unix timestamp,
     * representing the number of seconds that have passed since January 1, 1970 (UTC).
     * 
     * It uses the EQSP32's internal timekeeping system, which is typically synchronized via NTP
     * if internet access is available. If the time is not synchronized, the returned value may be inaccurate
     * and based on the device's unsynchronized internal clock or default time after reboot.
     * 
     * This is useful for timestamping events, logging, scheduling tasks, or synchronizing with external systems.
     * 
     * @return The local time as a Unix timestamp (`long`, in seconds since Jan 1, 1970).
     * 
     * @example
     * EQSP32 eqsp32;
     * long ts = eqsp32.getLocalUnixTimestamp();
     * Serial.print("Current local timestamp: ");
     * Serial.println(ts);
     */
    long getLocalUnixTimestamp();


    /**
     * @brief Retrieves the current local time as a formatted string.
     * 
     * This function returns the local time as a human-readable string in the format:
     * 
     *     "MM-DD-YYYY HH:MM:SS"
     * 
     * The local time includes timezone offset and is typically synchronized via NTP when internet access is available.
     * If time synchronization has not occurred, the returned time may reflect the default RTC time since power-up.
     * 
     * This function is useful for logging, display on dashboards, or sending human-readable timestamps
     * over MQTT or to external systems.
     * 
     * @return The formatted local time as a `std::string` (in the format "MM-DD-YYYY HH:MM:SS").
     * 
     * @example
     * EQSP32 eqsp32;
     * std::string timeStr = eqsp32.getFormattedLocalTime();
     * Serial.print("Current local time: ");
     * Serial.println(timeStr.c_str());
     */
    std::string getFormattedLocalTime();


    /**
     * @brief Retrieves the current system time as a Unix timestamp (UTC).
     * 
     * This function returns the current system time in UTC (Coordinated Universal Time)
     * as a Unix timestamp — the number of seconds since January 1, 1970, 00:00:00 UTC.
     * 
     * Unlike `getLocalUnixTimestamp()`, this value does not include any timezone or daylight savings offset.
     * It reflects the raw system clock time, which is typically synchronized via NTP if internet access is available.
     * 
     * If time synchronization has not yet occurred, the result will be based on the default time of the internal RTC counter since boot.
     * 
     * @return The current UTC timestamp as a `long` (seconds since Jan 1, 1970).
     * 
     * @example
     * EQSP32 eqsp32;
     * long utc = eqsp32.getUnixTimestamp();
     * Serial.print("Current UTC timestamp: ");
     * Serial.println(utc);
     */
    long getUnixTimestamp();

    /**
     * @brief Retrieves the current UTC time as a formatted string.
     * 
     * This function returns the current UTC time in a human-readable string format:
     * 
     *     "MM-DD-YYYY HH:MM:SS"
     * 
     * This is useful for logging or display purposes where timestamps need to be
     * shown in Coordinated Universal Time, unaffected by local timezone offsets.
     * 
     * If time synchronization has not occurred, the result will reflect the default system time since power-up.
     * 
     * @return The formatted UTC time as a `std::string` (in the format "MM-DD-YYYY HH:MM:SS").
     * 
     * @example
     * EQSP32 eqsp32;
     * std::string utcStr = eqsp32.getFormattedUnixTimestamp();
     * Serial.print("UTC time: ");
     * Serial.println(utcStr.c_str());
     */
    std::string getFormattedUnixTimestamp();

private:
    class EQ_Private;       // Forward declaration of the nested private class
    EQ_Private* eqPrivate;
};

#if ESP_ARDUINO_VERSION_MAJOR > 2
#define Serial Serial0
#endif

/**
 * @brief EQTimer class for non-blocking timing operations.
 * 
 * EQTimer provides a lightweight elapsed-time timer for periodic actions,
 * timeouts, delays, and debounce-style logic without blocking the main loop.
 * 
 * A timer has an optional preset value in milliseconds. The preset is used by
 * isElapsed() and isExpiredDisabled() to evaluate timer state.
 * 
 */
class EQTimer {
public:
    /**
     * @brief Constructs an EQTimer object with an optional preset value.
     * 
     * Creates a stopped timer and stores the optional preset value. The timer
     * does not begin counting until start() is called.
     * 
     * @param preset Optional preset value in milliseconds. Default is 0.
     * 
     * @example
     * @code
     * EQTimer myTimer(5000); // Creates a stopped timer with a 5 second preset
     * @endcode
     */
    EQTimer(unsigned long preset = 0);

    /**
     * @brief Starts or resumes the timer.
     * 
     * Starts the timer if it is not already running.
     * If the timer was paused, timing resumes from the previously accumulated elapsed time.
     * 
     * If a non-zero preset value is provided, it updates the timer preset before starting or resuming.
     * Passing 0 or leaving the argument empty keeps the existing preset unchanged.
     * 
     * If resumed from pause with a new preset, the existing elapsed time is kept and compared against the new preset.
     * If the new preset is lower than or equal to the elapsed time, isExpired() will return true immediately.
     * 
     * @param preset Optional new preset value in milliseconds.
     *               Passing 0 or leaving the argument empty keeps the current preset.
     * @return true if the timer started or resumed successfully, false if it was already running.
     */
    bool start(unsigned long preset = 0);

    /**
     * @brief Stops the timer and clears elapsed time.
     * 
     * Stops the timer and resets the elapsed time to 0. The stored preset value is not changed.
     * Starting the timer again with preset 0 or no argument uses the stored preset value.
     * 
     * @example
     * @code
     * EQTimer myTimer(5000);
     * myTimer.start();
     * delay(2000);
     * myTimer.stop(); // Timer is stopped and elapsed time is cleared
     * @endcode
     */ 
    void stop();

    /**
     * @brief Pauses the timer.
     * 
     * Pauses the timer and preserves the elapsed time accumulated so far.
     * While paused, elapsed time does not increase.
     * Calling start() resumes the timer from the paused elapsed value.
     * 
     * Calling start() with a new non-zero preset after pause keeps the elapsed time and uses the new preset.
     * If the new preset is lower than or equal to the elapsed time, isExpired() will return true immediately.
     * 
     * Calling pause() when the timer is not running has no effect.
     * 
     * @example
     * @code
     * EQTimer myTimer(5000);
     * 
     * myTimer.start();
     * delay(3000);
     * myTimer.pause();
     * myTimer.start(2000); // Resumes with about 3000 ms elapsed, so isExpired() is immediately true
     * @endcode
     */
    void pause();

    /**
     * @brief Resets the timer with an optional preset value.
     * 
     * Resets the timer and optionally updates the preset value. The timer stops and can be restarted.
     * 
     * @param preset Optional preset value in milliseconds. Default is 0.
     * @return Returns true if the timer was running and has been reset, otherwise returns false.
     * 
     * @example
     * @code
     * EQTimer myTimer;
     * myTimer.start(5000); // Start the timer with a 5 second preset
     * delay(2000); // Wait for 2 seconds
     * bool reset = myTimer.reset(3000); // Reset the timer with a new 3 second preset
     * if (reset) {
     *     Serial.println("EQTimer reset successfully.");
     * } else {
     *     Serial.println("EQTimer was not running.");
     * }
     * @endcode
     */
    bool reset(unsigned long preset = 0);

    /**
     * @brief Retrieves the current elapsed time of the timer.
     * 
     * Returns the total elapsed time since the timer was started, including any paused periods. 
     * When the timer is paused, the elapsed time stops accumulating until the timer is resumed.
     * 
     * @return The elapsed time in milliseconds.
     * 
     * @example
     * @code
     * EQTimer myTimer;
     * myTimer.start(10000); // Start the timer with a 10 second preset
     * delay(3000); // Run for 3 seconds
     * myTimer.pause(); // Pause the timer
     * delay(2000); // Pause for 2 seconds (does not count towards the elapsed time)
     * myTimer.start(); // Resume the timer
     * delay(3000); // Run for another 3 seconds
     * unsigned long elapsedTime = myTimer.value(); // Retrieve the elapsed time
     * Serial.print("Elapsed time: ");
     * Serial.println(elapsedTime); // Should print 6000 (milliseconds)
     * @endcode
     */
    unsigned long value();


    /**
     * @brief Checks whether a running timer has elapsed.
     * 
     * Returns true only when the timer is running, has a non-zero preset, and the elapsed time has reached or exceeded the preset.
     * Returns false if the timer is stopped, paused, has no preset, or has not reached the preset yet.
     * 
     * If autoReset is true, the timer is reset immediately after an elapsed condition is detected.
     * This is useful for periodic actions that should run once per timer interval.
     * 
     * @param autoReset When true, automatically resets the timer after returning true. Default is false.
     * @return true if the running timer has elapsed, false otherwise.
     * 
     * @example
     * @code
     * EQTimer sampleTimer(1000);
     * 
     * void setup() {
     *     sampleTimer.start();
     * }
     * 
     * void loop() {
     *     if (sampleTimer.isElapsed(true)) {
     *         readSensors(); // Runs once every 1000 ms
     *     }
     * }
     * @endcode
     */
    bool isElapsed(bool autoReset = false);


    /**
     * @brief Checks whether the timer is expired or disabled.
     * 
     * When the timer is running and has a non-zero preset, this returns true once the elapsed time reaches or exceeds the preset.
     * The timer continues running after it expires until stop(), pause(), or reset() is called.
     * 
     * If the timer is stopped, paused, or has no preset value set, it is considered disabled and this function returns true.
     * Use isRunning() && isExpired() when you need to detect a real active timer expiration.
     * 
     * @return true if the timer has expired or is disabled.
     *         Returns false only while a running timer is still below its preset value.
     * 
     * @example
     * @code
     * EQTimer myTimer(3000);
     * myTimer.start();
     * 
     * if (myTimer.isRunning() && myTimer.isExpired()) {
     *     myTimer.reset(); // Real active timer expiration
     * }
     * @endcode
     */
    bool isExpiredDisabled();       // Preferred name (previously known as isExpired())
    bool isExpired();               // Deprecated compatibility alias


    /**
     * @brief Checks if the timer is currently running.
     * 
     * Determines if the timer is active and counting time. The timer will continue running even after reaching
     * its preset value, and this method will return true as long as the timer has not been stopped or paused.
     * 
     * @return Returns true if the timer is running, otherwise returns false.
     * 
     * @example
     * @code
     * EQTimer myTimer;
     * myTimer.start(5000); // Start the timer with a 5 second preset
     * delay(6000); // Wait for 6 seconds
     * if (myTimer.isRunning()) {
     *     Serial.println("EQTimer is running.");
     * } else {
     *     Serial.println("EQTimer is not running.");
     * }
     * @endcode
     */
    bool isRunning();

/** @cond INTERNAL */
protected:
    virtual unsigned long virtualElapsedTime();
    virtual unsigned long virtualMillis();
/** @endcond */

private:
    unsigned long startMillis;
    unsigned long presetValue;
    unsigned long elapsedTime;
    unsigned long virtualStartMillis;
    bool running;
};


/*  ***********************************************
     ---   ---   ---   ---   ---   ---   ---   ---
    MQTT Device Interfacing Entities for Home Assistant (Node-RED or other MQTT platforms)
     ---   ---   ---   ---   ---   ---   ---   ---
    ***********************************************   */

#if EQSP32_IOT_ENABLED
struct SwitchEntityConfig {
    const char* entity;     /* "Unnamed" */
    const char* icon;       /* "" */

    constexpr SwitchEntityConfig(const char* entity_ = "Unnamed",
                                const char* icon_ = "")
        : entity(entity_), icon(icon_) {}
};

struct ValueEntityConfig {
    const char* entity;     /* "Unnamed" */
    int32_t min_value;      /* 0*/
    int32_t max_value;      /* 1000 */
    uint8_t decimals;       /* 0 */
    const char* icon;       /* "" */

    constexpr ValueEntityConfig(const char* entity_ = "Unnamed",
                                int32_t min_value_ = 0,
                                int32_t max_value_ = 1000,
                                uint8_t decimals_ = 0,
                                const char* icon_ = "")
        : entity(entity_), min_value(min_value_), max_value(max_value_), decimals(decimals_), icon(icon_) {}
};

struct TextEntityConfig {
    const char* entity;      /* "Unnamed" */
    int32_t min_length;      /* 0 */
    int32_t max_length;      /* 32 */
    bool hidden_text;        /* false */
    const char* pattern;     /* "" */
    const char* icon;        /* "" */

    constexpr TextEntityConfig(const char* entity_ = "Unnamed",
                               int32_t min_length_ = 0,
                               int32_t max_length_ = 32,
                               bool hidden_text_ = false,
                               const char* pattern_ = "",
                               const char* icon_ = "")
        : entity(entity_), min_length(min_length_), max_length(max_length_), hidden_text(hidden_text_), pattern(pattern_), icon(icon_) {}
};

struct BinarySensorEntityConfig {
    const char* entity;         /* "Unnamed" */
    const char* icon;           /* "" */
    const char* device_class;   /* "" */     // optional: a binary sensor type from https://www.home-assistant.io/integrations/binary_sensor/

    constexpr BinarySensorEntityConfig(const char* entity_ = "Unnamed",
                                        const char* icon_ = "",
                                        const char* device_class_ = "")
        : entity(entity_), icon(icon_), device_class(device_class_) {}
};

struct SensorEntityConfig {
    const char* entity;         /* "Unnamed" */
    int32_t decimals;           /* 0 */
    const char* unit;           /* "" */
    const char* icon;           /* "" */
    const char* device_class;   /* "" */     // optional: a sensor type from https://www.home-assistant.io/integrations/sensor/

    constexpr SensorEntityConfig(const char* entity_ = "Unnamed",
                                int32_t decimals_ = 0,
                                const char* unit_ = "",
                                const char* icon_ = "",
                                const char* device_class_ = "")
        : entity(entity_), decimals(decimals_), unit(unit_), icon(icon_), device_class(device_class_) {}
};

/**
 * 
 *      Control and Display entities for Home Assistant integration over MQTT
 *      {These entities will read/write MQTT topics which may be used in other integration like Node-RED}
 * 
 */
        //  ------------------------
        //      Control entities
        //  ------------------------
void createControl_Switches(const SwitchEntityConfig* items, size_t count);
void createControl_Values(const ValueEntityConfig* items, size_t count);
void createControl_Texts(const TextEntityConfig* items, size_t count);

bool readControl_Switch(const std::string& entityName);
float readControl_Value(const std::string& entityName);
String readControl_Text(const std::string& entityName);

bool updateControl_Switch(const std::string& entityName, bool value, bool retain = false);
bool updateControl_Value(const std::string& entityName, float value, bool retain = false);
bool updateControl_Text(const std::string& entityName, String value, bool retain = false);


        //  ------------------------
        //      Monitoring entities
        //  ------------------------
void createDisplay_BinarySensors(const BinarySensorEntityConfig* items, size_t count);
void createDisplay_Sensors(const SensorEntityConfig* items, size_t count);

bool readDisplay_BinarySensor(const std::string& entityName);
float readDisplay_Sensor(const std::string& entityName);

bool updateDisplay_BinarySensor(const std::string& entityName, bool value, bool retain = false);
bool updateDisplay_Sensor(const std::string& entityName, float value, bool retain = false);

        //  ------------------------------------------------------------------------
        //      Global MQTT topics (Plain MQTT topics. No UID used for these.)
        //  ------------------------------------------------------------------------
void createGlobal_Topic(const String& topic);               // Global topic registration

String readGlobal_Topic(const String& topicName);           // Read raw received topic payload as String
bool   readGlobal_TopicBOOL(const String& topicName);       // Auto conversion to true/false
float  readGlobal_TopicFLOAT(const String& topicName);      // Will try to convert the value to float

bool updateGlobal_Topic(const String& topicName, const String& payload, bool retain = false);   // false = nothing sent: empty topic, client refused it, client busy for over 100 ms (broker reconnect), or an EQConnect Wi-Fi scan is running; retry later

#endif

#endif
