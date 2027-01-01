/* =====================================================================
   HASAN SMART HOME  —  ESP8266 স্মার্ট হোম অটোমেশন ফার্মওয়্যার
   সংস্করণ : 4.1.0
   v4.1.0: (১) রিস্টার্ট-ডায়াগনস্টিক: প্রতিটি রিস্টার্টের কারণ, ক্র্যাশের ঠিকানা, আগের চলার সময়, সর্বনিম্ন হিপ ও আটকে থাকা ধাপ সংরক্ষিত হয়;
     (২) AP-তে ফোন যুক্ত থাকলে সব-চ্যানেল স্ক্যান বন্ধ ও রাউটার-খোঁজার বিরতি ধীরে ধীরে বাড়ে (AP কেটে যাওয়া কমাতে);
     (৩) AP পাহারাদার সর্বোচ্চ ১৫ সেকেন্ডে একবার AP পুনরায় চালায়; (৪) Wi-Fi TX পাওয়ার কমানো (দুর্বল USB পাওয়ারে ব্রাউনআউট কমাতে);
     (৫) IR পিনের লাইভ অবস্থা ও "সংকেত এসেছে কিন্তু ডিকোড হয়নি" গণনা (IR পাতায়)
   v4.0.0: হোমে শুধু লাইট (সেটিংসে যেতে PIN); লাইট সংখ্যা ১–৬; রিলে হাই/লো; বাটন পুশ/সুইচ;
     A0 রেজিস্টর ল্যাডার (মান ওয়েব থেকে লেখা); IR ট্রান্সমিটার + টিভি রিমোট; ওয়েব থেকে ফার্মওয়্যার আপডেট (OTA);
     পালস/অটো-অফ, রিলে বিরতি, দৈনিক রিস্টার্ট, ফিচার অন/অফ।
   v3.0.0:    v3.0.0: রাউটার প্রতি ৫ সেকেন্ডে খোঁজা; রিমোট স্ক্যান→Hex→সেভ; PCF8574 দিয়ে ৬টি বাটন (+১ মাস্টার, ঐচ্ছিক);
     HTTP Shortcuts-এর জন্য /cmd লিংক; নতুন LED সংকেত ইঞ্জিন।
   মডিউল ছাড়া ৪ বাটন: D3, RX, TX → GND; A0 → 3V3 (সেটিংসে বাটন বেছে নিন)
   PCF8574: VCC→3V3, GND→GND, SDA→D3, SCL→RX, A0/A1/A2→GND; বাটন P0..P5 ↔ GND (P6 = মাস্টার)
   v2.1.0: Blynk ৬টি লাইটই (ডিফল্ট V0–V5, মাস্টার V7, ওয়েব থেকে বদলানো যায়); Sinric SSL ছাড়া (কম RAM);
     রিস্টার্টের ইতিহাস ও নিরাপদ মোড; সব রিলে একসঙ্গে না চালিয়ে একটু পরপর।
   v2.0.0 পরিবর্তন: AP (নিজস্ব Wi-Fi) কখনো বন্ধ হয় না + পাহারাদার; A0 পড়ার হার কমানো (Wi-Fi বিচ্ছিন্নতার কারণ);
     AP পাসওয়ার্ড 11111111; স্ট্যাটাস LED; ওয়েব থেকে IR Hex কোড লেখা/শেখা/মোছা; লাইটের নাম, অটো-অফ, AP নাম/চ্যানেল।
     সতর্কতা: সেটিং-এর গঠন বদলেছে, তাই আপলোডের পর Wi-Fi, IR, শিডিউল নতুন করে সেট করতে হবে।
   স্ট্যাটাস LED: D0 → 330Ω → LED(+) , LED(−) → GND
   v1.2.0 পরিবর্তন: ক্যাপটিভ-পোর্টাল (অটো-পপআপ) বন্ধ; ড্যাশবোর্ড ও লাইট নিয়ন্ত্রণে পাসওয়ার্ড নেই, শুধু সেটিং বদলাতে লাগে;
     AP-তে ফোন যুক্ত থাকলে রাউটারে বারবার চেষ্টা বন্ধ (সংযোগ কেটে যাওয়া ঠেকাতে); রিস্টার্টের কারণ দেখানো হয়
   v1.1.0 পরিবর্তন: (১) সেটিং/পাসওয়ার্ড/Wi-Fi পাওয়ার কাটার পর মুছে যাওয়ার ত্রুটি ঠিক (CRC হিসাব),
     (২) অ্যাডমিন পাসওয়ার্ড ডিফল্ট 1234, জোর করে বদলানো বন্ধ, (৩) Wi-Fi সংযোগের তাৎক্ষণিক ফলাফল ও ব্যর্থতার কারণ,
     (৪) Sinric/Blynk অবস্থার কারণ-সহ বার্তা ও নন-ব্লকিং ইন্টারনেট পরীক্ষা, (৫) ২৫০ms লাইভ আপডেট, (৬) নতুন ডিজাইন
   বোর্ড   : NodeMCU 1.0 (ESP-12E/F)  |  ESP8266 Arduino Core 3.1.2
   লাইব্রেরি (Library Manager থেকে ইনস্টল):
     - SinricPro        5.1.1   (Boris Jaeger / SinricPro)
     - ArduinoJson      7.4.3   (Benoit Blanchon)   [SinricPro-র জন্য, ভার্সন ৭.x বাধ্যতামূলক]
     - WebSockets       2.7.2   (Markus Sattler)    [SinricPro-র জন্য]
     - Blynk            1.4.0   (Volodymyr Shymanskyy)
     - IRremoteESP8266  2.9.0   (crankyoldgit)
   বাকি সব (ESP8266WiFi, ESP8266WebServer, LittleFS, mDNS) কোরের সঙ্গেই আসে।
   Arduino IDE → Tools: Board = NodeMCU 1.0 (ESP-12E Module) | CPU Frequency = 160 MHz |
                        Flash Size = 4MB (FS:2MB OTA:~1019KB) | Upload Speed = 115200 |
                        Erase Flash = All Flash Contents (প্রথমবার), পরে Only Sketch
   স্কেচ ফোল্ডারের নাম অবশ্যই HASAN_SMART_HOME হতে হবে (Arduino IDE নিজেই ফোল্ডার বানিয়ে দেয়)।
   Serial Monitor (115200): কমান্ড  learn 1-9 | ir | status
   ===================================================================== */

/* =====================================================================
   ★ ব্যবহারকারীর কনফিগারেশন — শুধু এই অংশে আপনার তথ্য বসান ★
   "YOUR_" দিয়ে শুরু মান থাকলে ওই ক্লাউড সেবা নিজে থেকেই বন্ধ থাকবে (লোকাল কন্ট্রোল চলবে)।
   ===================================================================== */

// ---------- SINRIC PRO CONFIGURATION ----------
// Sinric Pro পোর্টালে Credentials পেজ থেকে APP_KEY ও APP_SECRET নিন।
#define APP_KEY      "23b4c1d9-0f8e-4132-a51b-23920a9aff53"
#define APP_SECRET   "d1c386dc-741f-4d8c-869b-17a7f66fb18a-33e2de4b-e6c1-430c-943c-9598cae719a2"
// Light 1, 2, 3-এর জন্য তিনটি Switch ডিভাইসের Device ID (পোর্টালের Devices পেজ থেকে)
#define DEVICE_ID_1  "6b211e2c6d3b5ef5cdfaa2a5"
#define DEVICE_ID_2  "6b211e649ea140585cecc7f2"
#define DEVICE_ID_3  "6b211e826d3b5ef5cdfaa38f"

// ---------- BLYNK CONFIGURATION ----------
// এই তিনটি লাইন অবশ্যই ফাইলের একদম ওপরের দিকে, Blynk-র #include-এর আগে থাকতে হবে।
#define BLYNK_TEMPLATE_ID    "TMPL6xBr6DTQY"
#define BLYNK_TEMPLATE_NAME  "HASAN SMART HOME"
#define BLYNK_AUTH_TOKEN     "eUmWTtpogcb71aNhOxNQd_MfUwRtesVy"
// Blynk সংযোগ এনক্রিপ্টেড (SSL) হবে কি না। 0 = SSL ছাড়া (কম RAM), 1 = SSL (বেশি নিরাপদ, বেশি RAM)
#define BLYNK_USE_SSL 0

// ---------- ডিফল্ট পাসওয়ার্ড ----------
#define DEFAULT_ADMIN_PASSWORD "1234"            // অ্যাডমিন লগইন (সেটিংস → পাসওয়ার্ড থেকে পরে বদলানো যায়)
#define DEFAULT_AP_PASSWORD    "11111111"        // আটটি ১ (WPA2-তে কমপক্ষে ৮ অক্ষর লাগে)

// ---------- Sinric Pro ডিবাগ ----------
// 1 = Serial Monitor-এ Sinric/WebSocket সংযোগের বিস্তারিত লগ (সমস্যা খুঁজতে)। এতে প্রায় ২KB RAM বেশি লাগে,
// তাই সব ঠিক থাকলে 0 রাখুন।
#define SINRIC_DEBUG 0
// 1 = Sinric সংযোগ SSL ছাড়া (অনেক কম RAM, রিস্টার্টের ঝুঁকি কম; তবে সংযোগ এনক্রিপ্টেড নয়), 0 = SSL সহ
#define SINRIC_NO_SSL 1

// ---------- রিলে মডিউলের লজিক ----------
// 1 = ACTIVE HIGH (ON হলে HIGH)।  আপনার মডিউল উল্টো (Active LOW) হলে 0 করুন।
#define RELAY_ACTIVE_HIGH 1

/* ===================== ১. লাইব্রেরি (Libraries) ===================== */
// SinricPro-র লোকাল UDP/mDNS বন্ধ: নিজস্ব Local Web Server আছে, তাই RAM বাঁচানো হলো।
#define SINRICPRO_NO_LOCAL_CONTROL
// IR: শুধু সাধারণ রিমোটের প্রোটোকল চালু (ফ্ল্যাশ ও কম্পাইল সময় কমে)। অজানা রিমোটের জন্য HASH চালু।
// v4.2.0: IR-এর #define এখানে দেওয়া যাবে না (লাইব্রেরিতে পৌঁছায় না, ডেটার গঠন মেলে না)

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <LittleFS.h>
#include <time.h>
#include <stddef.h>
#include <lwip/dns.h>
#include <bearssl/bearssl_hash.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRsend.h>
#include <Updater.h>
#include <IRutils.h>
#if SINRIC_DEBUG
  #define DEBUG_ESP_PORT Serial       // SinricPro ও WebSockets লাইব্রেরির ডিবাগ লগ Serial-এ আসবে
#endif
#if SINRIC_NO_SSL
  #define SINRICPRO_NOSSL
#endif
#include <Wire.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>
#if BLYNK_USE_SSL
  #include <BlynkSimpleEsp8266_SSL.h>
#else
  #include <BlynkSimpleEsp8266.h>
#endif

/* ===================== ২. প্রজেক্ট কনফিগারেশন ===================== */
#define PROJECT_NAME     "HASAN SMART HOME"
#define FW_VERSION       "4.2.0"
#define SERIAL_BAUD      115200
#define AP_SSID          "HASAN SMART HOME"     // Access Point-এর নাম
#define MDNS_HOSTNAME    "hasan-smart-home"     // http://hasan-smart-home.local
#define DEFAULT_TZ_MIN   360                    // সময়ক্ষেত্র UTC+6 (মিনিটে); সেটিংস থেকে বদলানো যায়
#define NTP_SERVER_1     "pool.ntp.org"
#define NTP_SERVER_2     "time.google.com"
#define NET_CHECK_HOST   "time.cloudflare.com"  // ইন্টারনেট আছে কি না দেখতে DNS টেস্ট
#define LIGHT_COUNT      6
#define SESSION_TIMEOUT_MS  ((uint32_t)ex.sessMin * 60000UL)   // নিষ্ক্রিয় থাকলে সেটিং অনুযায়ী লগআউট
#define FACTORY_HOLD_MS     10000UL             // FLASH বাটন ১০ সেকেন্ড চেপে ধরলে ফ্যাক্টরি রিসেট

/* ===================== ৩. GPIO ম্যাপিং ===================== */
// Relay 1..6 = D1, D2, D5, D6, D7, D8  (D0/GPIO16 Boot-এ HIGH থাকে বলে বাদ)
const uint8_t RELAY_PINS[LIGHT_COUNT] = {5, 4, 14, 12, 13, 15};
#define IR_PIN           2     // D4/GPIO2  — IR রিসিভার (3V3 থেকে চালিত)
#define FACTORY_BTN_PIN  0     // D3/GPIO0  — NodeMCU-র অনবোর্ড FLASH বাটন
// পুশ বাটন ল্যাডার = A0 (শুধু 3V3 থেকে, কখনো 5V নয়)

/* ===================== ৪. রিলে কনফিগারেশন ===================== */
#define RELAY_ON_LEVEL  (ex.relayHigh ? HIGH : LOW)
#define RELAY_OFF_LEVEL (ex.relayHigh ? LOW : HIGH)


/* ===================== ৫. পুশ বাটন কনফিগারেশন ===================== */
#define BTN_SAMPLE_MS       20      // প্রতি ২০ms-এ একবার A0 পড়া (ঘন ঘন পড়লে Wi-Fi কেটে যায়)
#define BTN_DEBOUNCE_CNT    3       // টানা ৩টি একই নমুনা (≈৬০ms) হলে স্থির ধরা হবে
#define BTN_DEFAULT_IDLE    45      // এর নিচে = কোনো বাটন চাপা নেই
#define BTN_DEFAULT_HALF    45      // ডিফল্ট জানালার অর্ধেক-প্রস্থ (ADC কাউন্ট)
// Step 2-এর ল্যাডারের (1k, 3.3k, 6.8k, 12k, 22k, 47k) গণনা করা প্রায় মান; আসলটা ওয়েব থেকে ক্যালিব্রেট করুন
const uint16_t BTN_DEFAULT_CENTER[LIGHT_COUNT] = {957, 788, 621, 472, 323, 181};

/* ===================== ৬. IR রিমোট কনফিগারেশন ===================== */
#define IR_SLOTS            9       // ১–৬ = লাইট, ৭ = মাস্টার, ৮ = সব বন্ধ, ৯ = সব চালু
#define IR_ANY              (-2)    // হাতে লেখা কোড: যেকোনো প্রোটোকল, শুধু Hex মিললেই হবে
#define IR_BUF_SIZE         200
#define IR_TIMEOUT_MS       15
#define IR_HOLD_MS          350     // একই কোড এর মধ্যে আবার এলে (চেপে ধরা) উপেক্ষা
#define IR_LEARN_MS         15000UL

/* ===================== ৭. Wi-Fi কনফিগারেশন ===================== */
#define WIFI_TRY_MS              12000UL   // রাউটারে একবার চেষ্টার সর্বোচ্চ সময়
#define WIFI_RETRY_MIN_MS        10000UL   // চেষ্টার বিরতি (দ্বিগুণ হতে হতে সর্বোচ্চ ৬০ সেকেন্ড)
#define WIFI_RETRY_MAX_MS        60000UL
#define WIFI_RETRY_BUSY_MS       180000UL  // AP-তে ফোন যুক্ত থাকলে ৩ মিনিট পরপর শুধু স্ক্যান
#define NET_CHECK_MS             20000UL
void rtcWhy(uint8_t n);   // ইচ্ছাকৃত রিস্টার্টের কারণ-চিহ্ন (নিচে সংজ্ঞায়িত)
#define WIFI_TX_DBM              18.0f     // Wi-Fi সর্বোচ্চ TX শক্তি (dBm; 0–20.5)। কমালে পাওয়ার-সার্জ কমে; রেঞ্জ কম মনে হলে 20.5 করুন

/* ===================== আপডেটযোগ্য সেটিং-এর কাঠামো (LittleFS-এ সংরক্ষিত) ===================== */
#define CFG_MAGIC    0x48534831UL
#define CFG_VERSION  2
#define MAX_RULES    8
#define F_ADMIN_DEFAULT 0x01
#define F_AP_DEFAULT    0x02
enum { SM_OFF = 0, SM_LAST = 1, SM_ON = 2 };

struct IrSlot { uint64_t value; int16_t proto; uint16_t bits; uint8_t valid; uint8_t pad[3]; };
struct Rule   { uint8_t en, mask, hour, minute, days, action; };
struct Config {
  uint32_t magic; uint16_t version; uint16_t size;
  char     wifiSsid[33]; char wifiPass[65]; char apPass[33];
  uint8_t  salt[8];  uint8_t adminHash[32];
  uint8_t  flags, startupMode, powerMode, autoReconnect, lastState;
  char     apSsid[33]; uint8_t apChannel;
  uint8_t  ledPin, ledActiveHigh, ledSolid, btnEnabled, irEnabled;
  uint16_t autoOffMin[LIGHT_COUNT];
  char     name[LIGHT_COUNT][34];
  int16_t  tzMin;
  uint16_t btnLo[LIGHT_COUNT]; uint16_t btnHi[LIGHT_COUNT]; uint16_t btnIdleMax;
  IrSlot   ir[IR_SLOTS];
  Rule     rules[MAX_RULES];
  uint32_t crc;
};
Config cfg;

/* ===================== ক্রিয়াকলাপের উৎস ===================== */
enum Src : uint8_t { SRC_WEB = 0, SRC_BUTTON, SRC_IR, SRC_SINRIC, SRC_BLYNK, SRC_TIMER, SRC_SCHEDULE, SRC_BOOT, SRC_SYSTEM };
const char* const SRC_NAME[] = {"Web", "Button", "IR", "Google Assistant/Sinric", "Blynk", "Timer", "Schedule", "PowerOn", "System"};
// সিস্টেম ইভেন্ট কোড (লগে kind=2)
enum { EV_BOOT = 0, EV_WIFI_UP, EV_WIFI_DOWN, EV_AP_ON, EV_SINRIC_UP, EV_SINRIC_DOWN, EV_BLYNK_UP, EV_BLYNK_DOWN };

/* ===================== গ্লোবাল অবস্থা ===================== */
ESP8266WebServer server(80);
IRrecv           irrecv(IR_PIN, IR_BUF_SIZE, IR_TIMEOUT_MS, false);
decode_results   irRes;

bool     lightOn[LIGHT_COUNT];
uint8_t  lightN = LIGHT_COUNT;                      // সক্রিয় লাইটের সংখ্যা (সেটিং থেকে ১–৬)
uint16_t homeVer = 1;                               // নাম/সংখ্যা বদলালে বাড়ে; ওয়েব পেজ নতুন করে আঁকে
bool     fsOK = false, cfgSaveFailed = false;      // ফাইল সিস্টেম/সংরক্ষণ অবস্থা (ড্যাশবোর্ডে সতর্কতা)
uint8_t  sinricSt = 0, blynkSt = 0, blynkFails = 0; // ক্লাউড অবস্থা-কোড
uint32_t sinricBeganAt = 0;
bool     cfgDirty = false;   uint32_t cfgDirtyAt = 0;
bool     restartPending = false; uint32_t restartAt = 0;

// ক্লাউডে সর্বশেষ পাঠানো মান (-1 = অজানা) — একই মান বারবার পাঠানো এড়াতে
int8_t   sinricSent[3] = {-1, -1, -1};
int8_t   blynkSent[7]  = {-1, -1, -1, -1, -1, -1, -1};   // [0..5] = লাইট ১..৬, [6] = মাস্টার

// অতিরিক্ত সেটিং ও রিস্টার্টের ইতিহাস (আলাদা ফাইল, তাই আগের Wi-Fi/রিমোট সেটিং মোছে না)
#define EXT_MAGIC 0x45585431UL
struct Ext { uint32_t magic; uint8_t blynkBase, blynkMaster, sinricOn, crashStreak; uint32_t boots; uint8_t hist[6]; uint8_t ver, btnMode, lastCh, ledEvents; uint8_t dbMap[4];
  uint8_t lightN, relayHigh, btnType, cmdOn, blynkOn, homeMaster, sessMin, stagger10, rebootHour, irTxPin, rcProfile, rsv;
  uint16_t pulseSec[LIGHT_COUNT]; uint32_t ladRpd; uint32_t ladRk[7]; };
void extSave();
void extDefaults();
Ext ex;
bool safeMode = false;
bool     sinricUp = false, blynkUp = false;
bool     sinricRunning = false, blynkStarted = false;
SinricProSwitch* sinricDev[3] = {nullptr, nullptr, nullptr};

// নেটওয়ার্ক
bool     apActive = false, internetOK = false, wasStaUp = false;
uint32_t nextNetCheck = 0;

// অটোমেশন
bool     tmrActive[LIGHT_COUNT]; uint32_t tmrEnd[LIGHT_COUNT]; bool tmrAct[LIGHT_COUNT];
bool     allOffActive = false;   uint32_t allOffEnd = 0;
int32_t  lastMinuteKey = -1;

// বাটন / IR অবস্থা
uint16_t adcNow = 0;
int8_t   calSlot = -1; uint8_t calRes = 0; uint32_t calStart = 0;
int8_t   irLearnSlot = -1; uint32_t irLearnUntil = 0; uint8_t irLearnRes = 0;
String   irLastProto = ""; String irLastVal = ""; uint16_t irLastBits = 0;

/* ===================== ফরোয়ার্ড ডিক্লেয়ারেশন ===================== */
void cfgSaveSoon();  void cfgSaveNow();
void logAdd(uint8_t kind, uint8_t idx, uint8_t st, uint8_t src);
bool setLight(uint8_t i, bool on, uint8_t src);
void setAll(bool on, uint8_t src);
bool allLightsOn();
void apBegin();  void wifiBeginNow();  void staConnectNow();
void ledEvent(uint8_t count, uint16_t onMs, uint16_t offMs);
uint32_t upSecs();

/* ===================== ২২. অ্যাক্টিভিটি লগ (Activity Log) ===================== */
#define LOG_SIZE 40
struct LogEntry { uint32_t epoch; uint32_t up; uint8_t kind, idx, state, src; };
LogEntry logBuf[LOG_SIZE]; uint8_t logHead = 0, logCount = 0;

// সময় সিঙ্ক হয়েছে কি না (NTP) — না হলে লগে আপটাইম দেখানো হয়
bool timeValid() { return time(nullptr) > 1700000000L; }

// মিলিসেকেন্ড ওভারফ্লো (৪৯ দিন) সামলে আপটাইম সেকেন্ড; লুপে নিয়মিত ডাকা হয়
uint32_t upSecs() {
  static uint32_t lastMs = 0, hi = 0;
  uint32_t m = millis();
  if (m < lastMs) hi++;
  lastMs = m;
  return (uint32_t)((((uint64_t)hi << 32) | m) / 1000ULL);
}

void logAdd(uint8_t kind, uint8_t idx, uint8_t st, uint8_t src) {
  LogEntry &e = logBuf[logHead];
  e.epoch = timeValid() ? (uint32_t)time(nullptr) : 0;
  e.up = upSecs(); e.kind = kind; e.idx = idx; e.state = st; e.src = src;
  logHead = (logHead + 1) % LOG_SIZE;
  if (logCount < LOG_SIZE) logCount++;
  if (kind == 0)      Serial.printf("[LOG] Light %u %s - %s\n", idx + 1, st ? "ON" : "OFF", SRC_NAME[src]);
  else if (kind == 1) Serial.printf("[LOG] Master %s - %s\n", st ? "ON" : "OFF", SRC_NAME[src]);
  else                Serial.printf("[LOG] System event %u\n", idx);
}

/* ===================== সেটিং সংরক্ষণ (LittleFS) ও পাসওয়ার্ড ===================== */
uint32_t crc32(const uint8_t *d, size_t n) {
  uint32_t c = 0xFFFFFFFFUL;
  while (n--) { c ^= *d++; for (uint8_t k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320UL & (0 - (c & 1))); }
  return ~c;
}
uint32_t hwRandom() { return RANDOM_REG32; }          // ESP8266 হার্ডওয়্যার র‍্যান্ডম

// পাসওয়ার্ড → সল্ট সহ SHA-256 (৫০০ রাউন্ড); পাসওয়ার্ড সরাসরি সংরক্ষণ হয় না
void hashPw(const char *pw, const uint8_t *salt, uint8_t *out) {
  br_sha256_context c;
  br_sha256_init(&c); br_sha256_update(&c, salt, 8); br_sha256_update(&c, pw, strlen(pw)); br_sha256_out(&c, out);
  for (uint16_t r = 0; r < 500; r++) {
    br_sha256_init(&c); br_sha256_update(&c, out, 32); br_sha256_update(&c, salt, 8); br_sha256_out(&c, out);
  }
}
bool ctEq(const uint8_t *a, const uint8_t *b, size_t n) { uint8_t d = 0; while (n--) d |= *a++ ^ *b++; return d == 0; }
void setAdminPassword(const char *pw) {
  for (uint8_t i = 0; i < 8; i++) cfg.salt[i] = hwRandom() & 0xFF;
  hashPw(pw, cfg.salt, cfg.adminHash);
}
bool checkAdminPassword(const char *pw) {
  uint8_t h[32]; hashPw(pw, cfg.salt, h); return ctEq(h, cfg.adminHash, 32);
}

void btnDefaults() {
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) { cfg.btnLo[i] = BTN_DEFAULT_CENTER[i] - BTN_DEFAULT_HALF; cfg.btnHi[i] = BTN_DEFAULT_CENTER[i] + BTN_DEFAULT_HALF; }
  cfg.btnIdleMax = BTN_DEFAULT_IDLE;
}
void cfgDefaults() {
  memset(&cfg, 0, sizeof(cfg));
  strlcpy(cfg.apPass, DEFAULT_AP_PASSWORD, sizeof(cfg.apPass));
  setAdminPassword(DEFAULT_ADMIN_PASSWORD);
  cfg.flags = F_ADMIN_DEFAULT | F_AP_DEFAULT;
  cfg.startupMode = SM_LAST;      // সফট রিস্টার্ট/রিসেটে শেষ অবস্থায় ফিরবে
  cfg.powerMode = SM_OFF;         // বিদ্যুৎ ফিরলে নিরাপদ ডিফল্ট: সব বন্ধ
  strlcpy(cfg.apSsid, AP_SSID, sizeof(cfg.apSsid)); cfg.apChannel = 1;
  cfg.ledPin = 16; cfg.ledActiveHigh = 1; cfg.ledSolid = 0; cfg.btnEnabled = 1; cfg.irEnabled = 1;
  cfg.autoReconnect = 1; cfg.tzMin = DEFAULT_TZ_MIN;
  btnDefaults();
}
// ফাইল পড়ে যাচাই করে; out দিলে ভেতরের মান কপি করে। CRC হিসাব হয় crc ফিল্ডের আগ পর্যন্ত (offsetof) —
// স্ট্রাকটের শেষে প্যাডিং থাকায় sizeof()-4 ব্যবহার করলে crc নিজেই হিসাবে ঢুকে যেত (v1.0.0-এর ত্রুটি)।
static bool cfgParse(const char *path, Config *out) {
  File f = LittleFS.open(path, "r");
  if (!f) return false;
  if (f.size() != sizeof(Config)) { f.close(); return false; }
  Config t; int n = f.read((uint8_t *)&t, sizeof(t)); f.close();
  if (n != (int)sizeof(t)) return false;
  if (t.magic != CFG_MAGIC || t.version != CFG_VERSION || t.size != sizeof(Config)) return false;
  if (crc32((uint8_t *)&t, offsetof(Config, crc)) != t.crc) return false;
  if (out) *out = t;
  return true;
}
bool cfgLoad() {
  if (cfgParse("/cfg.bin", &cfg)) { Serial.println("[CFG] settings loaded"); return true; }
  if (cfgParse("/cfg.tmp", &cfg)) { Serial.println("[CFG] settings recovered from temp file"); return true; }
  return false;
}
void cfgSaveNow() {
  cfgDirty = false;
  cfg.magic = CFG_MAGIC; cfg.version = CFG_VERSION; cfg.size = sizeof(Config);
  cfg.crc = crc32((uint8_t *)&cfg, offsetof(Config, crc));
  if (!fsOK) { cfgSaveFailed = true; return; }
  File f = LittleFS.open("/cfg.tmp", "w");           // আগে অস্থায়ী ফাইলে লিখে যাচাই, তারপর নাম বদল (পাওয়ার কাটলেও নিরাপদ)
  if (!f) { cfgSaveFailed = true; Serial.println("[CFG] SAVE FAILED: cannot open file"); return; }
  size_t w = f.write((uint8_t *)&cfg, sizeof(Config)); f.close();
  if (w != sizeof(Config) || !cfgParse("/cfg.tmp", nullptr)) { cfgSaveFailed = true; Serial.println("[CFG] SAVE FAILED: verify error"); return; }
  LittleFS.remove("/cfg.bin");
  if (!LittleFS.rename("/cfg.tmp", "/cfg.bin")) Serial.println("[CFG] rename failed (temp file kept, still loadable)");
  cfgSaveFailed = false;
  Serial.println("[CFG] saved OK");
}
void cfgSaveSoon() { cfgDirty = true; cfgDirtyAt = millis(); }   // ২ সেকেন্ডে একসঙ্গে লেখা (ফ্ল্যাশ বাঁচাতে)

/* ===================== ১০. কেন্দ্রীয় স্টেট ম্যানেজমেন্ট ===================== */
// সব মাধ্যম (Web, Button, IR, Sinric, Blynk, Timer...) একই setLight()/setAll() ব্যবহার করে।
bool allLightsOn() { for (uint8_t i = 0; i < lightN; i++) if (!lightOn[i]) return false; return true; }
uint8_t stateMask() { uint8_t m = 0; for (uint8_t i = 0; i < lightN; i++) if (lightOn[i]) m |= (1 << i); return m; }

/* ===================== ১১. রিলে ফাংশন ===================== */
void relayWrite(uint8_t i, bool on) { digitalWrite(RELAY_PINS[i], on ? RELAY_ON_LEVEL : RELAY_OFF_LEVEL); }

// Boot-এর একদম শুরুতে ডাকা হয়: আগে OFF লেভেল লিখে তারপর পিন OUTPUT — রিলে যেন হঠাৎ ON না হয়
void relayInitSafe() {
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) { digitalWrite(RELAY_PINS[i], RELAY_OFF_LEVEL); pinMode(RELAY_PINS[i], OUTPUT); lightOn[i] = false; }
}
// অবস্থা বদলালে true; একই অবস্থা হলে রিলে/ক্লাউডে কিছুই পাঠানো হয় না (ডুপ্লিকেট কমান্ড উপেক্ষা)
uint32_t autoOffAt[LIGHT_COUNT];                   // 0 = অটো-অফ চালু নেই
static bool applyLight(uint8_t i, bool on) {
  if (lightOn[i] == on) return false;
  lightOn[i] = on; relayWrite(i, on);
  autoOffAt[i] = 0;
  if (on) {
    if (ex.pulseSec[i]) autoOffAt[i] = (millis() + (uint32_t)ex.pulseSec[i] * 1000UL) | 1UL;          // পালস/টাইমড রিলে
    else if (cfg.autoOffMin[i]) autoOffAt[i] = (millis() + (uint32_t)cfg.autoOffMin[i] * 60000UL) | 1UL;
  }
  cfg.lastState = stateMask(); cfgSaveSoon();
  return true;
}
bool setLight(uint8_t i, bool on, uint8_t src) {
  if (i >= lightN) return false;
  bool ch = applyLight(i, on);
  if (ch) logAdd(0, i, on, src);
  return ch;
}
void setAll(bool on, uint8_t src) {
  bool any = false;
  for (uint8_t i = 0; i < lightN; i++) if (applyLight(i, on)) { any = true; delay((uint32_t)ex.stagger10 * 10); }   // একসঙ্গে সব রিলে চালালে ভোল্টেজ পড়ে যেতে পারে
  if (any) logAdd(1, 0, on, src);
}
void applyLightCount(uint8_t n) {
  if (n < 1) n = 1; if (n > LIGHT_COUNT) n = LIGHT_COUNT;
  lightN = n;
  for (uint8_t i = n; i < LIGHT_COUNT; i++) { if (lightOn[i]) { lightOn[i] = false; relayWrite(i, false); } autoOffAt[i] = 0; tmrActive[i] = false; }
  cfg.lastState = stateMask(); cfgSaveSoon(); homeVer++;
}
void relayRefresh() { for (uint8_t i = 0; i < LIGHT_COUNT; i++) relayWrite(i, lightOn[i]); }
void masterToggle(uint8_t src) { setAll(!allLightsOn(), src); }   // সব ON থাকলে সব OFF, নইলে সব ON

/* ===================== ২৩. অটোমেশন (Automation) ===================== */
void automationLoop() {
  uint32_t now = millis();
  for (uint8_t i = 0; i < lightN; i++)
    if (tmrActive[i] && (int32_t)(now - tmrEnd[i]) >= 0) { tmrActive[i] = false; setLight(i, tmrAct[i], SRC_TIMER); }
  for (uint8_t i = 0; i < lightN; i++)
    if (autoOffAt[i] && (int32_t)(now - autoOffAt[i]) >= 0) { autoOffAt[i] = 0; setLight(i, false, SRC_TIMER); }
  if (allOffActive && (int32_t)(now - allOffEnd) >= 0) { allOffActive = false; setAll(false, SRC_TIMER); }

  // ঘড়ি-ভিত্তিক শিডিউল — শুধু NTP সময় সিঙ্ক হলে চলে
  static uint32_t lastChk = 0;
  if (now - lastChk < 1000 || !timeValid()) return;
  lastChk = now;
  time_t local = time(nullptr) + (time_t)cfg.tzMin * 60;
  int32_t key = (int32_t)(local / 60);
  if (lastMinuteKey < 0) { lastMinuteKey = key; return; }   // সিঙ্কের মিনিটে পুরোনো ঘটনা পুনরায় চালানো হবে না
  if (key == lastMinuteKey) return;
  lastMinuteKey = key;
  struct tm *t = gmtime(&local);
  if (ex.rebootHour != 255 && t->tm_hour == ex.rebootHour && t->tm_min == 0 && millis() > 3600000UL) { cfgSaveNow(); delay(200); rtcWhy(4); ESP.restart(); }   // দৈনিক রিস্টার্ট (ঐচ্ছিক)
  for (uint8_t r = 0; r < MAX_RULES; r++) {
    Rule &ru = cfg.rules[r];
    if (!ru.en || ru.hour != t->tm_hour || ru.minute != t->tm_min || !(ru.days & (1 << t->tm_wday))) continue;
    for (uint8_t i = 0; i < lightN; i++) if (ru.mask & (1 << i)) setLight(i, ru.action, SRC_SCHEDULE);
  }
}

/* ===================== ১২. বাটন ফাংশন (A0 রেজিস্টর ল্যাডার) ===================== */
// ADC মান → বাটন নম্বর (0..5), -1 = কিছু চাপা নেই, -2 = অচেনা মান (একাধিক বাটন/নয়েজ)
static uint16_t ladExp[7]; static bool ladOn[7]; static uint16_t ladIdle = 0;
void ladderCompute() {                               // রেজিস্টর মান থেকে প্রতিটি বাটনের প্রত্যাশিত ADC হিসাব (NodeMCU-র ভেতরের ডিভাইডার ধরে)
  float rpd = (float)(ex.ladRpd < 100 ? 100 : ex.ladRpd);
  float rp = 1.0f / (1.0f / rpd + 1.0f / 320000.0f), mn = 1023.0f;
  for (uint8_t i = 0; i < 7; i++) {
    ladOn[i] = ex.ladRk[i] > 0 && ex.ladRk[i] <= 5000000UL; ladExp[i] = 0;
    if (!ladOn[i]) continue;
    float e = 1023.0f * rp / ((float)ex.ladRk[i] + rp); if (e > 1023.0f) e = 1023.0f;
    ladExp[i] = (uint16_t)(e + 0.5f); if (e < mn) mn = e;
  }
  ladIdle = (uint16_t)(mn / 2.0f);
}
int8_t ladderClass(uint16_t v) {                     // -1 কিছু চাপা নেই, -2 অস্পষ্ট, 0..6 বাটন
  if (v <= ladIdle) return -1;
  int8_t best = -1; int bd = 9999, second = (int)v;  // idle (০) থেকে দূরত্বও "পরের কাছের" ধরা হয়
  for (uint8_t i = 0; i < 7; i++) {
    if (!ladOn[i]) continue;
    int d = abs((int)v - (int)ladExp[i]);
    if (d < bd) { second = min(second, bd); bd = d; best = i; } else if (d < second) second = d;
  }
  if (best < 0) return -1;
  return (bd * 2 <= second) ? best : -2;
}
int8_t classifyAdc(uint16_t v) {
  if (ex.btnMode == 4) return ladderClass(v);
  if (v <= cfg.btnIdleMax) return -1;
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) if (v >= cfg.btnLo[i] && v <= cfg.btnHi[i]) return i;
  return -2;
}
static uint32_t calSum = 0; static uint16_t calMin = 1023, calMax = 0; static uint8_t calN = 0;
static void calReset() { calSum = 0; calMin = 1023; calMax = 0; calN = 0; }
void calBegin(int8_t slot) { calSlot = slot; calRes = 0; calStart = millis(); calReset(); }   // slot 0..5 = বাটন, 6 = আইডল

// ক্যালিব্রেশন: ৪০টি স্থির নমুনা নিয়ে গড় ± সহনশীলতা জানালা বানায়; অন্য জানালার সঙ্গে মিললে বাতিল
static void calSample(uint16_t v) {
  if (millis() - calStart > 12000UL) { calSlot = -1; calRes = 2; return; }          // সময় শেষ
  bool want = (calSlot == 6) ? true : (v > cfg.btnIdleMax);                         // বাটন স্লটে শুধু চাপা অবস্থার নমুনা
  if (!want) { calReset(); return; }
  calSum += v; if (v < calMin) calMin = v; if (v > calMax) calMax = v; calN++;
  if (calN < 40) return;
  if (calMax - calMin > 90) { calReset(); return; }                                 // অস্থির হলে আবার
  uint16_t mean = calSum / calN;
  if (calSlot == 6) {
    uint16_t lim = calMax + 25;
    for (uint8_t i = 0; i < LIGHT_COUNT; i++) if (lim >= cfg.btnLo[i]) { calRes = 3; calSlot = -1; return; }
    cfg.btnIdleMax = lim;
  } else {
    uint16_t tol = (calMax - calMin) + 25; if (tol < 30) tol = 30;
    uint16_t lo = mean > tol ? mean - tol : 0, hi = mean + tol; if (hi > 1023) hi = 1023;
    if (lo <= cfg.btnIdleMax) { calRes = 3; calSlot = -1; return; }
    for (uint8_t j = 0; j < LIGHT_COUNT; j++)
      if (j != calSlot && !(hi < cfg.btnLo[j] || lo > cfg.btnHi[j])) { calRes = 3; calSlot = -1; return; }
    cfg.btnLo[calSlot] = lo; cfg.btnHi[calSlot] = hi;
  }
  calRes = 1; calSlot = -1; cfgSaveNow();
}

// ডিবাউন্স + "আইডল থেকে চাপলে তবেই কার্যকর" নিয়ম: একাধিক বাটন একসঙ্গে/ক্রমান্বয়ে চাপলে ভুল স্টেট বদলায় না
/* ---------- বাটন: পুশ / সুইচ এবং সব সংযোগ-মোড ---------- */
// idx 0..5 = লাইট, 6 = মাস্টার.  ধরন 0 = পুশ (চাপলে টগল), 1 = সুইচ (প্রতিবার ফ্লিপে টগল), 2 = সুইচ (ক্লোজ = চালু, ওপেন = বন্ধ)
static void btnAct(uint8_t idx, bool down) {
  uint8_t ty = ex.btnType;
  bool toggle = (ty == 0) ? down : (ty == 1);
  if (idx == 6) { if (ty == 2) setAll(down, SRC_BUTTON); else if (toggle) masterToggle(SRC_BUTTON); return; }
  if (idx >= lightN) return;
  if (ty == 2) setLight(idx, down, SRC_BUTTON); else if (toggle) setLight(idx, !lightOn[idx], SRC_BUTTON);
}
static void maskEvents(uint8_t cur, uint8_t prev, const uint8_t *map, uint8_t nbits) {
  for (uint8_t b = 0; b < nbits; b++) { bool a = (cur >> b) & 1, o = (prev >> b) & 1; if (a != o) btnAct(map[b], a); }
}
/* PCF8574: রেজিস্টর ছাড়া সরাসরি বাটন */
#define PCF_SDA 0    // D3
#define PCF_SCL 3    // RX
uint8_t pcfAddr = 0;
void pcfApply() {
  pcfAddr = 0;
  if (ex.btnMode == 2) { Serial.begin(SERIAL_BAUD, SERIAL_8N1, SERIAL_TX_ONLY); Wire.begin(PCF_SDA, PCF_SCL); }
  else if (ex.btnMode == 3) { Serial.end(); pinMode(1, INPUT_PULLUP); pinMode(3, INPUT_PULLUP); pinMode(0, INPUT_PULLUP); }   // TX, RX, D3 = বাটন
  else Serial.begin(SERIAL_BAUD);
}
static void pcfLoop() {
  static uint32_t probeAt = 0; static uint8_t cand = 0, cnt = 0, stable = 0xFF;   // 0xFF = প্রথম পাঠ বাকি
  static const uint8_t ident[7] = {0, 1, 2, 3, 4, 5, 6};
  uint32_t now = millis();
  if (!pcfAddr) {
    if (now - probeAt < 3000) return;
    probeAt = now; stable = 0xFF; cnt = 0;
    for (uint8_t a = 0x20; a <= 0x3F && !pcfAddr; a++) {
      if (a == 0x28) a = 0x38;
      Wire.beginTransmission(a); Wire.write(0xFF);
      if (Wire.endTransmission() == 0) pcfAddr = a;
    }
    return;
  }
  if (Wire.requestFrom(pcfAddr, (uint8_t)1) != 1) { pcfAddr = 0; return; }
  uint8_t v = (uint8_t)(~Wire.read()) & 0x7F;            // চাপলে GND → বিট ১
  if (v == cand) { if (cnt < 255) cnt++; } else { cand = v; cnt = 1; }
  if (cnt < BTN_DEBOUNCE_CNT) return;
  if (stable == 0xFF) { stable = cand; return; }
  uint8_t prev = stable; stable = cand;
  maskEvents(cand, prev, ident, 7);
}
// মডিউল ছাড়া সরাসরি ৪টি বাটন: D3, RX, TX → GND  এবং A0 → 3V3 (NodeMCU বোর্ডের ভেতরের ডিভাইডার পুল-ডাউনের কাজ করে)
static void directLoop() {
  static uint8_t cand = 0, cnt = 0, stable = 0xFF;
  uint8_t usable = 0x0F;                                 // IR ট্রান্সমিটার যে পিন নিয়েছে সেই বাটন বন্ধ
  if (ex.irTxPin == 0) usable &= ~1; if (ex.irTxPin == 3) usable &= ~2; if (ex.irTxPin == 1) usable &= ~4;
  uint8_t v = 0;
  if (digitalRead(0) == LOW) v |= 1;
  if (digitalRead(3) == LOW) v |= 2;
  if (digitalRead(1) == LOW) v |= 4;
  if (analogRead(A0) > 600) v |= 8;
  v &= usable;
  if (v == cand) { if (cnt < 255) cnt++; } else { cand = v; cnt = 1; }
  if (cnt < BTN_DEBOUNCE_CNT) return;
  if (stable == 0xFF) { stable = cand; return; }
  uint8_t prev = stable; stable = cand;
  maskEvents(cand, prev, ex.dbMap, 4);
}
void buttonLoop() {
  static uint32_t last = 0;
  uint32_t now = millis();
  if (now - last < BTN_SAMPLE_MS) return;
  last = now;
  if (calSlot < 0) {
    if (ex.btnMode == 2) { pcfLoop(); return; }
    if (ex.btnMode == 3) { directLoop(); return; }
    if (ex.btnMode != 1 && ex.btnMode != 4) return;
  }
  adcNow = analogRead(A0);
  if (calSlot >= 0) { calSample(adcNow); return; }
  static int8_t cand = -1, stable = -1; static uint8_t cnt = 0;
  int8_t c = classifyAdc(adcNow);
  if (c == -2) return;                                   // অস্পষ্ট মান (একাধিক বাটন/নয়েজ) উপেক্ষা
  if (c == cand) { if (cnt < 255) cnt++; } else { cand = c; cnt = 1; }
  if (cnt < BTN_DEBOUNCE_CNT || cand == stable) return;
  int8_t prev = stable; stable = cand;
  if (now < 3000) return;                                // বুটের সময় আগে থেকে চাপা থাকলে কিছু করবে না
  if (ex.btnType == 0) { if (prev == -1 && stable >= 0) btnAct(stable, true); }
  else {
    if (prev >= 0) btnAct(prev, false);
    if (stable >= 0) btnAct(stable, true);
  }
}

/* ===================== ১৩. IR লার্নিং ===================== */
// RC5/RC6 রিমোট প্রতিবার চাপলে একটি "টগল বিট" উল্টে দেয়; কোড মেলানোর আগে সেটি বাদ দেওয়া হয়
uint64_t irNorm(int16_t proto, uint64_t v, uint16_t bits) {
  if (proto == RC5 || proto == RC5X) return v & ~0x800ULL;
  if (proto == RC6) return v & ~(bits == 36 ? 0x8000ULL : 0x10000ULL);
  return v;
}
IrSlot irX[3][IR_SLOTS];                      // রিমোট ২, রিমোট ৩, মাস্টার রিমোট
#define IR_ALL (IR_SLOTS * 4)
#define IR_AT(i) (*((i) < IR_SLOTS ? &cfg.ir[i] : &irX[(i) / IR_SLOTS - 1][(i) % IR_SLOTS]))
void irXSave() { File f = LittleFS.open("/ir2.bin", "w"); if (f) { f.write((uint8_t *)irX, sizeof(irX)); f.close(); } }
void irXLoad() { File f = LittleFS.open("/ir2.bin", "r"); if (f) { if (f.size() == sizeof(irX)) f.read((uint8_t *)irX, sizeof(irX)); f.close(); } }
int8_t irFind(int16_t proto, uint64_t val, uint16_t bits) {
  val = irNorm(proto, val, bits);
  for (uint8_t i = 0; i < IR_ALL; i++) {
    IrSlot &q = IR_AT(i);
    if (q.valid && q.value == val && (q.proto == IR_ANY || (q.proto == proto && q.bits == bits))) return i;
  }
  return -1;
}
uint32_t irScanUntil = 0; uint16_t scCount = 0, scBits = 0; String scProto, scVal;   // রিমোট স্ক্যানের ফল
uint32_t irLearnArm = 0;      // শেখা শুরুর পর অল্পক্ষণ উপেক্ষা (আগের বাটনের রেশ যেন সেভ না হয়)
String irProtoName(int16_t p) { return p == IR_ANY ? String("ANY") : typeToString((decode_type_t)p); }
void irLearnStart(uint8_t slot) { irLearnArm = millis() + 700; irLearnSlot = slot; irLearnUntil = millis() + IR_LEARN_MS; irLearnRes = 0; }

/* ===================== ১৪. IR রিমোট কন্ট্রোল ===================== */
// প্রতিটি ডিকোড করা সিগনাল Serial Monitor-এ (Protocol, Address, Command, Hex Data, Bits) দেখায়
uint32_t irEdgeCnt = 0, irLastEdgeAt = 0, irLowSince = 0, irDecodedAt = 0; uint16_t irNoDecode = 0; bool irActPending = false;   // IR পিন পর্যবেক্ষণের চলক
void irHandle() {
  irDecodedAt = millis();
  bool rep = irRes.repeat || irRes.value == kRepeat;
  decode_type_t pt = irRes.decode_type;
  uint32_t now = millis();
  static uint32_t holdAt = 0; static int16_t lastP = -99; static uint64_t lastV = 0;
  if (hasACState(pt)) { Serial.println("[IR] A/C state protocol ignored"); if (irLearnSlot >= 0) { irLearnSlot = -1; irLearnRes = 4; } return; }
  String ps = typeToString(pt), vs = uint64ToString(irRes.value, 16);
  Serial.printf("[IR] Protocol=%s Address=0x%lX Command=0x%lX Data=0x%s Bits=%u%s\n", ps.c_str(),
                (unsigned long)irRes.address, (unsigned long)irRes.command, vs.c_str(), irRes.bits, rep ? " (repeat)" : "");
  if (rep) { holdAt = now; return; }                       // NEC ইত্যাদির রিপিট ফ্রেম উপেক্ষা
  irLastProto = ps; irLastVal = uint64ToString(irNorm((int16_t)pt, irRes.value, irRes.bits), 16); irLastBits = irRes.bits;
  if (irScanUntil && (int32_t)(irScanUntil - now) > 0) {   // স্ক্যান মোড: Hex দেখানো, লাইট বদলাবে না
    if (irRes.bits < 8) return;
    scProto = pt == UNKNOWN ? String("ANY") : ps; scVal = irLastVal; scBits = irRes.bits; scCount++; irScanUntil = 0;
    lastP = (int16_t)pt; lastV = irNorm((int16_t)pt, irRes.value, irRes.bits); holdAt = now; ledEvent(2, 60, 80);
    return;
  }
  if (irLearnSlot >= 0) {                                  // শেখার মোড
    if ((int32_t)(millis() - irLearnArm) < 0) return;
    uint64_t nv = irNorm((int16_t)pt, irRes.value, irRes.bits);
    int8_t ex = irFind((int16_t)pt, irRes.value, irRes.bits);
    if (ex >= 0 && ex != irLearnSlot) { irLearnRes = 3; irLearnSlot = -1; return; }   // অন্য স্লটে আগেই আছে
    IrSlot &s = IR_AT(irLearnSlot);
    s.valid = 1; s.proto = (int16_t)pt; s.value = nv; s.bits = irRes.bits;
    if (irLearnSlot >= IR_SLOTS) irXSave(); else cfgSaveNow();
    irLearnRes = 1; irLearnSlot = -1; ledEvent(6, 60, 60);
    Serial.println("[IR] Code saved");
    return;
  }
  uint64_t cv = irNorm((int16_t)pt, irRes.value, irRes.bits);
  if ((int16_t)pt == lastP && cv == lastV && now - holdAt < IR_HOLD_MS) { holdAt = now; return; }   // বাটন চেপে ধরা
  lastP = (int16_t)pt; lastV = cv; holdAt = now;
  if (!cfg.irEnabled) return;
  int8_t idx = irFind((int16_t)pt, irRes.value, irRes.bits);
  if (idx < 0) { ledEvent(1, 600, 200); return; }        // অচেনা রিমোট বাটন
  ledEvent(2, 70, 100);                                  // রিমোট কমান্ড সফল
  idx %= IR_SLOTS;
  if (idx < LIGHT_COUNT) setLight(idx, !lightOn[idx], SRC_IR);
  else if (idx == 6) masterToggle(SRC_IR);
  else setAll(idx == 8, SRC_IR);
}
// IR পিন পর্যবেক্ষণ: সেন্সর আদৌ সংকেত দিচ্ছে কি না (তার/পাওয়ার ঠিক কি না) বোঝার জন্য। ডিকোডারের সঙ্গে সংঘাত করে না — শুধু পিন পড়ে।
static void irPinWatch(uint32_t now) {
  static uint8_t prev = 1;
  uint8_t v = digitalRead(IR_PIN);
  if (v != prev) { prev = v; irEdgeCnt++; irLastEdgeAt = now | 1UL; irActPending = true; }
  if (v == LOW) { if (!irLowSince) irLowSince = now | 1UL; } else irLowSince = 0;
  if (irActPending && now - irLastEdgeAt > 400) {        // সংকেত শেষ; তার মধ্যে ডিকোড না হলে "ডিকোড হয়নি" গণনা
    irActPending = false;
    if ((int32_t)(irDecodedAt - irLastEdgeAt) < 0) { irNoDecode++; Serial.println("[IR] pin activity seen but NOT decoded (distance/protocol/noise?)"); }
  }
}
void irLoop() {
  irPinWatch(millis());
  if (irrecv.decode(&irRes)) { irHandle(); irrecv.resume(); }
  if (irLearnSlot >= 0 && (int32_t)(millis() - irLearnUntil) >= 0) { irLearnSlot = -1; irLearnRes = 2; }
}

/* ===================== সিরিয়াল কমান্ড (IR শেখা/ডিবাগ) ===================== */
void serialCmd(String s) {
  s.toLowerCase();
  if (s.startsWith("learn ")) {
    int n = s.substring(6).toInt();
    if (n >= 1 && n <= IR_SLOTS) { irLearnStart(n - 1); Serial.printf("[IR] Learning slot %d: press the remote button within 15 s\n", n); }
  } else if (s == "ir") {
    for (uint8_t i = 0; i < IR_SLOTS; i++) {
      if (cfg.ir[i].valid) Serial.printf("[IR] slot %u: %s 0x%s (%u bits)\n", i + 1, irProtoName(cfg.ir[i].proto).c_str(), uint64ToString(cfg.ir[i].value, 16).c_str(), cfg.ir[i].bits);
      else Serial.printf("[IR] slot %u: empty\n", i + 1);
    }
  } else if (s == "status") {
    Serial.printf("[SYS] lights=0x%02X heap=%u maxblk=%u wifi=%d apclients=%d net=%d sinric=%d blynk=%d up=%us\n", stateMask(), ESP.getFreeHeap(),
                  ESP.getMaxFreeBlockSize(), wasStaUp, WiFi.softAPgetStationNum(), internetOK, sinricUp, blynkUp, upSecs());
  } else Serial.println("commands: learn 1-9 | ir | status");
}
void serialLoop() {
  static String buf;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') { buf.trim(); if (buf.length()) serialCmd(buf); buf = ""; }
    else if (buf.length() < 40) buf += c;
  }
}

/* ===================== ১৫/১৬. Wi-Fi ম্যানেজার ও Access Point ===================== */
// ইন্টারনেট পরীক্ষার হোস্ট: যেকোনো একটির DNS সফল হলেই "ইন্টারনেট আছে" ধরা হয়
const char *const NET_HOSTS[] = {"time.google.com", "pool.ntp.org", "ws.sinric.pro", "blynk.cloud"};
#define NET_HOST_COUNT 4
bool    mdnsOn = false;
uint8_t lastDiscReason = 0;    // সর্বশেষ বিচ্ছিন্ন হওয়ার কারণ-কোড (ড্যাশবোর্ডে বাংলা ব্যাখ্যা সহ দেখানো হয়)
uint8_t wifiPhase = 0;         // 0 = রাউটার সেট নেই, 1 = সংযোগ হচ্ছে, 2 = সংযুক্ত, 3 = ব্যর্থ
static WiFiEventHandler discHandler;
volatile uint32_t ignoreDiscUntil = 0;   // আমরা নিজে বিচ্ছিন্ন করলে ওই মুহূর্তের কারণ-কোড উপেক্ষা

bool     staTrying = false, retryScan = false;
uint32_t tryStart = 0, nextTry = 0, retryGap = WIFI_RETRY_MIN_MS, webScanUntil = 0, apRestartAt = 0;
uint16_t failStreak = 0, apFix = 0;   // টানা ব্যর্থ চেষ্টার সংখ্যা; পাহারাদার কতবার AP ঠিক করেছে

void wifiSetup() {
  discHandler = WiFi.onStationModeDisconnected([](const WiFiEventStationModeDisconnected &e) {
    if ((int32_t)(millis() - ignoreDiscUntil) < 0) return;
    lastDiscReason = (uint8_t)e.reason;
  });
}
// রাউটারে একবার চেষ্টা। SDK-র নিজস্ব অটো-রিকানেক্ট বন্ধ রাখা হয়, কারণ সেটি অবিরাম চ্যানেল স্ক্যান করে AP অদৃশ্য করে দেয়
int32_t foundCh = 0; uint8_t foundBssid[6];
void wifiBeginNow() {
  if (!cfg.wifiSsid[0]) return;
  lastDiscReason = 0; staTrying = true; tryStart = millis();
  if (foundCh) WiFi.begin(cfg.wifiSsid, cfg.wifiPass, foundCh, foundBssid);
  else WiFi.begin(cfg.wifiSsid, cfg.wifiPass);
  foundCh = 0;
  Serial.printf("[WiFi] connecting to \"%s\"\n", cfg.wifiSsid);
}
static void staStop() {
  ignoreDiscUntil = millis() + 1000; WiFi.disconnect(false); staTrying = false;
}
void staConnectNow() {                              // ব্যবহারকারীর অনুরোধে তাৎক্ষণিক চেষ্টা
  if (retryScan) { retryScan = false; WiFi.scanDelete(); }
  staStop(); retryGap = WIFI_RETRY_MIN_MS; webScanUntil = 0; failStreak = 0; wifiBeginNow();
}
// AP চালু/পুনরায় চালু। কোডের কোথাও AP বন্ধ করা হয় না।
void apBegin() {
  WiFi.mode(WIFI_AP_STA);
  IPAddress ip(192, 168, 4, 1), gw(192, 168, 4, 1), sn(255, 255, 255, 0);
  WiFi.softAPConfig(ip, gw, sn);
  const char *pw = strlen(cfg.apPass) >= 8 ? cfg.apPass : DEFAULT_AP_PASSWORD;
  apActive = WiFi.softAP(cfg.apSsid[0] ? cfg.apSsid : AP_SSID, pw, (cfg.wifiSsid[0] && ex.lastCh) ? ex.lastCh : cfg.apChannel, 0, 8);
  if (apActive) logAdd(2, EV_AP_ON, 0, SRC_SYSTEM);
  Serial.printf("[AP] %s: %s  http://192.168.4.1\n", apActive ? "started" : "FAILED", cfg.apSsid);
}
// পাহারাদার: প্রতি ৩ সেকেন্ডে দেখে AP ঠিক আছে কি না
static void apGuard(uint32_t now) {
  static uint32_t last = 0, lastFix = 0;
  if (apRestartAt && (int32_t)(now - apRestartAt) >= 0) { apRestartAt = 0; apBegin(); lastFix = now | 1UL; return; }
  if (now - last < 3000) return;
  last = now;
  if (!apActive || !(WiFi.getMode() & WIFI_AP) || !(WiFi.softAPIP() == IPAddress(192, 168, 4, 1))) {
    if (lastFix && now - lastFix < 15000UL) return;    // বারবার AP পুনরায় চালিয়ে ফোনের সংযোগ ভাঙা নয়
    lastFix = now | 1UL; if (apFix < 65535) apFix++;
    apBegin();
  }
}
static void onStaUp() {
  logAdd(2, EV_WIFI_UP, 0, SRC_SYSTEM);
  lastDiscReason = 0; ledEvent(1, 1500, 300);
  Serial.printf("[WiFi] CONNECTED: %s  IP=%s  RSSI=%d dBm\n", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str(), WiFi.RSSI());
  configTime(0, 0, NTP_SERVER_1, NTP_SERVER_2);     // সময় UTC-তে; স্থানীয় সময় নিজেরা হিসাব করা হয়
  if (!mdnsOn && MDNS.begin(MDNS_HOSTNAME)) { MDNS.addService("http", "tcp", 80); mdnsOn = true; }
}
static void onStaDown() { logAdd(2, EV_WIFI_DOWN, 0, SRC_SYSTEM); Serial.println("[WiFi] lost"); }

// ---- ইন্টারনেট পরীক্ষা: অ্যাসিঙ্ক DNS (লুপ একটুও আটকায় না) ----
static volatile uint8_t dnsSt = 0;                  // 0 = অলস, 1 = অপেক্ষা, 2 = সফল, 3 = ব্যর্থ
static ip_addr_t dnsIp;
static void dnsFoundCb(const char *, const ip_addr_t *ip, void *) { dnsSt = ip ? 2 : 3; }
static void netCheckStart(const char *host) {
  dnsSt = 1;
  err_t r = dns_gethostbyname(host, &dnsIp, dnsFoundCb, nullptr);
  if (r == ERR_OK) dnsSt = 2; else if (r != ERR_INPROGRESS) dnsSt = 3;
}
static void netLoop(uint32_t now) {
  static bool pending = false; static uint8_t idx = 0; static uint32_t startedAt = 0;
  if (!wasStaUp) { internetOK = false; pending = false; return; }
  if (!pending && (int32_t)(now - nextNetCheck) >= 0) { netCheckStart(NET_HOSTS[idx]); pending = true; startedAt = now; }
  if (!pending) return;
  if (dnsSt == 2) { if (!internetOK) ledEvent(2, 700, 250); internetOK = true; pending = false; dnsSt = 0; idx = 0; nextNetCheck = now + NET_CHECK_MS; }
  else if (dnsSt == 3 || now - startedAt > 10000UL) {   // এই হোস্টে ব্যর্থ → পরের হোস্ট; সবই ব্যর্থ হলে অফলাইন
    pending = false; dnsSt = 0;
    if (++idx >= NET_HOST_COUNT) { internetOK = false; idx = 0; nextNetCheck = now + 5000; } else nextNetCheck = now;
  }
}

// রাউটার-খোঁজার বিরতি: শুরুতে ৫s; টানা ব্যর্থ হলে ধীরে (১৫s → ৩০s); AP-তে ফোন যুক্ত থাকলে আরও ধীরে
static uint32_t retryDelay() {
  uint32_t base = failStreak < 12 ? 5000UL : (failStreak < 40 ? 15000UL : 30000UL);
  if (WiFi.softAPgetStationNum()) base *= 3;
  return base;
}
void wifiLoop() {
  uint32_t now = millis();
  apGuard(now);
  if (webScanUntil && (int32_t)(now - webScanUntil) >= 0) webScanUntil = 0;
  bool up = (WiFi.status() == WL_CONNECTED);
  if (up && !wasStaUp) { wasStaUp = true; staTrying = false; retryGap = WIFI_RETRY_MIN_MS; failStreak = 0; nextNetCheck = now; onStaUp(); }
  else if (!up && wasStaUp) { wasStaUp = false; internetOK = false; onStaDown(); staStop(); nextTry = now + 5000; }

  if (up && WiFi.channel() != ex.lastCh) {            // চ্যানেল বদলালে মনে রাখা — তবে ঘন ঘন ফ্ল্যাশ লেখা নয়
    static uint32_t chSaved = 0;
    ex.lastCh = WiFi.channel();
    if (!chSaved || now - chSaved > 600000UL) { chSaved = now | 1UL; extSave(); }
  }
  if (!up && cfg.wifiSsid[0]) {
    static uint16_t tries = 0;
    uint8_t cl = WiFi.softAPgetStationNum();
    if (staTrying) {
      if (now - tryStart > WIFI_TRY_MS) { staStop(); if (failStreak < 65535) failStreak++; nextTry = now + retryDelay(); }
    } else if (retryScan) {
      int n = WiFi.scanComplete();
      if (n != WIFI_SCAN_RUNNING) {
        int best = -1;
        for (int i = 0; i < n; i++) if (WiFi.SSID(i) == cfg.wifiSsid && (best < 0 || WiFi.RSSI(i) > WiFi.RSSI(best))) best = i;
        if (best >= 0) { foundCh = WiFi.channel(best); memcpy(foundBssid, WiFi.BSSID(best), 6); }
        WiFi.scanDelete(); retryScan = false; nextTry = now + retryDelay();
        if (best >= 0) wifiBeginNow(); else if (failStreak < 65535) failStreak++;
      }
    } else if (cfg.autoReconnect && (int32_t)(now - nextTry) >= 0 && webScanUntil == 0) {
      tries++;
      if (tries % 6 == 0 && cl == 0) wifiBeginNow();   // লুকানো নেটওয়ার্কের জন্য সরাসরি চেষ্টা (AP-তে কেউ না থাকলে)
      else {
        // সব-চ্যানেল স্ক্যান রেডিও ঘুরিয়ে AP কেটে দেয়: AP-তে ফোন থাকলে কখনো নয়; শুধু আগের চ্যানেল (AP-র একই চ্যানেল, তাই অক্ষত)
        uint8_t ch = (cl == 0 && tries % 3 == 0) ? 0 : ex.lastCh;
        if (cl && !ch) nextTry = now + retryDelay();
        else { retryScan = true; WiFi.scanDelete(); WiFi.scanNetworks(true, true, ch, (uint8_t *)cfg.wifiSsid); }
      }
    }
  }
  if (mdnsOn) MDNS.update();
  wifiPhase = up ? 2 : (!cfg.wifiSsid[0] ? 0 : ((staTrying && lastDiscReason == 0) ? 1 : 3));
  netLoop(now);
}

/* ===================== ৮/২০. Sinric Pro (Light 1–3) ও কলব্যাক ===================== */
bool isPlaceholder(const char *s) { return strncmp(s, "YOUR_", 5) == 0; }
bool sinricConfigured() {
  return !isPlaceholder(APP_KEY) && !isPlaceholder(APP_SECRET) && !isPlaceholder(DEVICE_ID_1);   // Device ID 2 ও 3 না দিলেও চলবে
}
static bool isHexStr(const char *s) { for (; *s; s++) if (!isxdigit((unsigned char)*s)) return false; return true; }
// SinricPro লাইব্রেরির নিজস্ব নিয়ম মেনে আগেই যাচাই: ভুল হলে ড্যাশবোর্ডে স্পষ্ট কারণ দেখানো যায়
// 0 = ঠিক, 1 = App Key ভুল (৩৬ অক্ষর, UUID), 2 = App Secret ভুল (৭৩ অক্ষর), 3 = Device ID ভুল (২৪ অক্ষরের হেক্স)
uint8_t sinricCredCheck() {
  String k(APP_KEY), sc(APP_SECRET);
  if (k.length() != 36 || k[8] != '-' || k[13] != '-' || k[18] != '-' || k[23] != '-') return 1;
  if (sc.length() != 73 || sc[8] != '-' || sc[13] != '-' || sc[18] != '-' || sc[23] != '-' || sc[36] != '-' || sc[45] != '-' || sc[50] != '-' || sc[55] != '-' || sc[60] != '-') return 2;
  const char *ids[3] = {DEVICE_ID_1, DEVICE_ID_2, DEVICE_ID_3};
  for (uint8_t i = 0; i < 3; i++) if (!isPlaceholder(ids[i]) && (strlen(ids[i]) != 24 || !isHexStr(ids[i]))) return 3;
  return 0;
}
static void sinricSetUp(bool v) {
  if (v == sinricUp) return;
  sinricUp = v;
  if (v) { for (uint8_t i = 0; i < 3; i++) sinricSent[i] = -1; ledEvent(3, 700, 250); }   //       // সংযোগ ফিরলে প্রকৃত অবস্থা আবার পাঠানো হবে
  logAdd(2, v ? EV_SINRIC_UP : EV_SINRIC_DOWN, 0, SRC_SYSTEM);
}
// Sinric/Google Assistant থেকে কমান্ড এলে কেন্দ্রীয় setLight() ব্যবহার; ক্লাউড আগে থেকেই মান জানে তাই ফেরত ইভেন্ট পাঠানো হয় না
static bool sinricCmd(uint8_t i, bool st) { setLight(i, st, SRC_SINRIC); sinricSent[i] = lightOn[i]; return true; }
bool onSinric1(const String &, bool &s) { return sinricCmd(0, s); }
bool onSinric2(const String &, bool &s) { return sinricCmd(1, s); }
bool onSinric3(const String &, bool &s) { return sinricCmd(2, s); }

static bool sinricInited = false;
static void sinricInit() {
  const char *ids[3] = {DEVICE_ID_1, DEVICE_ID_2, DEVICE_ID_3};
  bool (*cb[3])(const String &, bool &) = {onSinric1, onSinric2, onSinric3};
  for (uint8_t i = 0; i < 3; i++) { if (isPlaceholder(ids[i])) continue; SinricProSwitch &sw = SinricPro[ids[i]]; sw.onPowerState(cb[i]); sinricDev[i] = &sw; }
  SinricPro.onConnected([]() { sinricSetUp(true); });
  SinricPro.onDisconnected([]() { sinricSetUp(false); });
  sinricInited = true;
}
// sinricSt: 0 কনফিগার হয়নি, 1/2/3 তথ্য ভুল, 4 Wi-Fi-র অপেক্ষা, 5 ইন্টারনেটের অপেক্ষা, 7 সংযোগ চেষ্টা, 8 সংযুক্ত, 9 অনেকক্ষণ সংযোগ হয়নি
void sinricLoop() {
  if (!sinricConfigured()) { sinricSt = 0; return; }
  if (!ex.sinricOn || safeMode) {
    sinricSt = 10;
    if (sinricRunning) { SinricPro.stop(); sinricRunning = false; sinricSetUp(false); }
    return;
  }
  uint8_t chk = sinricCredCheck();
  if (chk) { sinricSt = chk; return; }
  if (!wasStaUp || !internetOK) {
    sinricSt = wasStaUp ? 5 : 4;
    if (sinricRunning) { SinricPro.stop(); sinricRunning = false; sinricSetUp(false); }
    return;
  }
  if (!sinricRunning) {
    if (!sinricInited) sinricInit();
    Serial.printf("[Sinric] starting. heap=%u maxblock=%u\n", ESP.getFreeHeap(), ESP.getMaxFreeBlockSize());
    SinricPro.begin(APP_KEY, APP_SECRET); sinricRunning = true; sinricBeganAt = millis();
  }
  SinricPro.handle();                               // ইন্টারনেট থাকলেই শুধু; TLS সংযোগ চেষ্টা কিছুক্ষণ ব্লক করতে পারে
  sinricSetUp(SinricPro.isConnected());
  sinricSt = sinricUp ? 8 : ((millis() - sinricBeganAt > 45000UL) ? 9 : 7);
}

/* ===================== ৯/২১. Blynk (Light 4–6 ও মাস্টার V7) ও কলব্যাক ===================== */
bool blynkConfigured() { return !isPlaceholder(BLYNK_TEMPLATE_ID) && !isPlaceholder(BLYNK_TEMPLATE_NAME) && !isPlaceholder(BLYNK_AUTH_TOKEN); }
// যে Virtual Pin থেকেই কমান্ড আসুক, সেটিং অনুযায়ী লাইট বেছে নেওয়া হয়
BLYNK_WRITE_DEFAULT() {
  int pin = request.pin; bool v = param.asInt() != 0;
  if (pin == ex.blynkMaster) { setAll(v, SRC_BLYNK); blynkSent[6] = v; return; }
  int i = pin - ex.blynkBase;
  if (i >= 0 && i < LIGHT_COUNT) { setLight(i, v, SRC_BLYNK); blynkSent[i] = lightOn[i]; }
}

static uint32_t blynkNextTry = 0, blynkBackoff = 8000;
static void blynkSetUp(bool v) {
  if (v == blynkUp) return;
  blynkUp = v;
  if (v) { for (uint8_t i = 0; i < 7; i++) blynkSent[i] = -1; blynkFails = 0; ledEvent(3, 700, 250); }
  logAdd(2, v ? EV_BLYNK_UP : EV_BLYNK_DOWN, 0, SRC_SYSTEM);
}
// blynkSt: 0 কনফিগার হয়নি, 4 Wi-Fi-র অপেক্ষা, 5 ইন্টারনেটের অপেক্ষা, 7 সংযোগ চেষ্টা, 8 সংযুক্ত, 9 বারবার ব্যর্থ (Token/Template ভুল হতে পারে)
void blynkLoop() {
  if (!blynkConfigured() || !ex.blynkOn) { blynkSt = blynkConfigured() ? 10 : 0; if (blynkStarted && Blynk.connected()) Blynk.disconnect(); blynkSetUp(false); return; }
  if (!wasStaUp) { blynkNextTry = millis(); blynkBackoff = 5000; blynkSt = 4; blynkSetUp(false); return; }
  if (!blynkStarted) { Blynk.config(BLYNK_AUTH_TOKEN); blynkStarted = true; }
  if (Blynk.connected()) { blynkNextTry = millis(); Blynk.run(); blynkSetUp(Blynk.connected()); }
  else {
    blynkSetUp(false);
    if (!internetOK) { blynkSt = 5; return; }
    if ((int32_t)(millis() - blynkNextTry) >= 0) {   // ব্যাকঅফ সহ পুনঃসংযোগ (৮s → ১২০s); প্রতিবার সর্বোচ্চ ২ সেকেন্ড
      if (Blynk.connect(2000)) blynkBackoff = 8000; else { if (blynkFails < 255) blynkFails++; blynkBackoff = 15000; }
      blynkNextTry = millis() + blynkBackoff;
      blynkSetUp(Blynk.connected());
    }
  }
  blynkSt = blynkUp ? 8 : (blynkFails >= 3 ? 9 : 7);
}

// ক্লাউড সিঙ্ক: শুধু পরিবর্তিত মান পাঠানো হয়; সংযোগ ফিরলে সব মান প্রকৃত রিলে অবস্থা অনুযায়ী পাঠানো হয়
void cloudFlush() {
  static uint32_t last = 0;
  if (millis() - last < 250) return;
  last = millis();
  if (sinricUp)
    for (uint8_t i = 0; i < 3; i++) { int8_t w = lightOn[i]; if (sinricSent[i] != w && sinricDev[i] && sinricDev[i]->sendPowerStateEvent(w)) sinricSent[i] = w; }
  if (blynkUp) {
    for (uint8_t i = 0; i < LIGHT_COUNT; i++) { int8_t w = lightOn[i]; if (blynkSent[i] != w) { Blynk.virtualWrite(ex.blynkBase + i, (int)w); blynkSent[i] = w; } }
    int8_t m = allLightsOn(); if (blynkSent[6] != m) { Blynk.virtualWrite(ex.blynkMaster, (int)m); blynkSent[6] = m; }
  }
}

/* ===================== ক্র্যাশ ডায়াগনস্টিক (রিস্টার্টের কারণ খুঁজতে) ===================== */
// প্রতি সেকেন্ডে RTC-মেমরিতে (ফ্ল্যাশ ক্ষয় নেই) চলার সময়, সর্বনিম্ন হিপ ও কোন ধাপ কত ধীর — লিখে রাখা হয়।
// রিস্টার্টের পর ওই তথ্য + ESP-র নিজস্ব ক্র্যাশ-রিপোর্ট (reason/exccause/epc1) /rst.log-এ জমা হয়; ড্যাশবোর্ড → সেটিং → ডায়াগনস্টিকে দেখা যায়।
#define RTC_OFS    66
#define RTC_MAGIC  0x48534844UL
struct RtcBeat { uint32_t magic, up, minHeap, minBlk, slowMs; uint16_t apFix, failS; uint8_t slowStage, wifiPh, apUp, pad; uint32_t crc; };
uint32_t minHeapSeen = 0xFFFFFFFFUL, minBlkSeen = 0xFFFFFFFFUL;
uint16_t stageMax[16];
static inline void stageSet(uint8_t n) { uint32_t w = 0x53540000UL | n; ESP.rtcUserMemoryWrite(RTC_OFS + 10, &w, 4); }
void rtcWhy(uint8_t n) { uint32_t w = 0x57590000UL | n; ESP.rtcUserMemoryWrite(RTC_OFS + 11, &w, 4); }   // ইচ্ছাকৃত রিস্টার্টের কারণ-চিহ্ন (1 কম-হিপ, 2 ফ্যাক্টরি, 3 ওয়েব/সেটিং, 4 দৈনিক)
#define RUN(n, call) do { stageSet(n); uint32_t _t = millis(); call; uint32_t _d = millis() - _t; if (_d > stageMax[n]) stageMax[n] = _d > 60000UL ? 60000 : (uint16_t)_d; } while (0)
static void diagBeat() {
  static uint32_t last = 0;
  uint32_t h = ESP.getFreeHeap(), b = ESP.getMaxFreeBlockSize();
  if (h < minHeapSeen) minHeapSeen = h;
  if (b < minBlkSeen) minBlkSeen = b;
  uint32_t now = millis();
  if (now - last < 1000) return;
  last = now;
  uint8_t ss = 0; uint16_t sm = 0; for (uint8_t i = 1; i < 16; i++) if (stageMax[i] > sm) { sm = stageMax[i]; ss = i; }
  RtcBeat p; memset(&p, 0, sizeof p);
  p.magic = RTC_MAGIC; p.up = upSecs(); p.minHeap = minHeapSeen; p.minBlk = minBlkSeen; p.slowMs = sm; p.slowStage = ss;
  p.apFix = apFix; p.failS = failStreak; p.wifiPh = wifiPhase; p.apUp = apActive ? 1 : 0;
  p.crc = crc32((uint8_t *)&p, offsetof(RtcBeat, crc));
  ESP.rtcUserMemoryWrite(RTC_OFS, (uint32_t *)&p, sizeof p);
}
// বুটে ডাকা হয়: আগের চলার তথ্য + রিস্টার্টের কারণ এক লাইনে /rst.log-এ (শেষ ৬টি)
void diagBoot(uint32_t bootNo) {
  RtcBeat p; uint32_t w = 0;
  bool ok = ESP.rtcUserMemoryRead(RTC_OFS, (uint32_t *)&p, sizeof p) && p.magic == RTC_MAGIC && crc32((uint8_t *)&p, offsetof(RtcBeat, crc)) == p.crc;
  ESP.rtcUserMemoryRead(RTC_OFS + 10, &w, 4);
  int stg = ((w & 0xFFFF0000UL) == 0x53540000UL) ? (int)(w & 0xFF) : -1;
  uint32_t y = 0; ESP.rtcUserMemoryRead(RTC_OFS + 11, &y, 4);
  int why = ((y & 0xFFFF0000UL) == 0x57590000UL) ? (int)(y & 0xFF) : 0;
  uint32_t z0 = 0; ESP.rtcUserMemoryWrite(RTC_OFS + 11, &z0, 4);          // চিহ্ন মুছে ফেলা (পরের রিস্টার্টে পুরোনো কারণ না আসতে)
  const rst_info *ri = ESP.getResetInfoPtr();
  char line[180];
  if (ok) snprintf(line, sizeof line, "#%u r%u w%d x%u pc%08X up%us h%u b%u st%d slow%u/%ums ap%u", (unsigned)bootNo, ri->reason, why, ri->exccause, (unsigned)ri->epc1,
                   (unsigned)p.up, (unsigned)p.minHeap, (unsigned)p.minBlk, stg, p.slowStage, (unsigned)p.slowMs, p.apFix);
  else snprintf(line, sizeof line, "#%u r%u w%d x%u pc%08X (আগের চলার তথ্য নেই: বিদ্যুৎ গিয়েছিল/প্রথম চালু)", (unsigned)bootNo, ri->reason, why, ri->exccause, (unsigned)ri->epc1);
  Serial.printf("[DIAG] %s\n", line);
  if (!fsOK) return;
  String all; File f = LittleFS.open("/rst.log", "r");
  if (f) { all = f.readString(); f.close(); }
  all += line; all += '\n';
  int lines = 0; for (size_t i = 0; i < all.length(); i++) if (all[i] == '\n') lines++;
  while (lines > 6) { int nl = all.indexOf('\n'); if (nl < 0) break; all.remove(0, nl + 1); lines--; }
  f = LittleFS.open("/rst.log", "w"); if (f) { f.print(all); f.close(); }
}

/* ===================== ফ্যাক্টরি রিসেট ও রক্ষণাবেক্ষণ ===================== */
void factoryReset() {
  LittleFS.remove("/ir2.bin");
  Serial.println("[SYS] FACTORY RESET");
  LittleFS.remove("/cfg.bin"); LittleFS.remove("/cfg.tmp");
  WiFi.disconnect(true);
  delay(100);
  rtcWhy(2); ESP.restart();
}
void housekeeping() {
  static uint32_t pressAt = 0, lowSince = 0;
  diagBeat();
  if (ex.btnMode != 3 && digitalRead(FACTORY_BTN_PIN) == LOW) {   // সরাসরি-বাটন মোডে D3 সাধারণ বাটন, তাই এই পথ বন্ধ (ওয়েব থেকে রিসেট চলবে)                         // অনবোর্ড FLASH বাটন ১০s চেপে ধরলে ফ্যাক্টরি রিসেট
    if (!pressAt) pressAt = millis() ? millis() : 1;
    else if (millis() - pressAt > FACTORY_HOLD_MS) factoryReset();
  } else pressAt = 0;
  if (ESP.getFreeHeap() < 4096) {                                    // হিপ সুরক্ষা: ১০ সেকেন্ড টানা কম থাকলে রিস্টার্ট
    if (!lowSince) lowSince = millis() ? millis() : 1;
    else if (millis() - lowSince > 10000) { Serial.println("[SYS] low heap, restarting"); rtcWhy(1); ESP.restart(); }
  } else lowSince = 0;
  if (cfgDirty && millis() - cfgDirtyAt > 2000) cfgSaveNow();
  if (restartPending && (int32_t)(millis() - restartAt) >= 0) { if (cfgDirty) cfgSaveNow(); rtcWhy(3); ESP.restart(); }
}

/* ===================== ১৮. ড্যাশবোর্ড HTML/CSS/JavaScript (সম্পূর্ণ বাংলা, অফলাইনে চলে) ===================== */
// বাইরের কোনো ফন্ট/লাইব্রেরি লাগে না — সব ESP8266-এর ফ্ল্যাশেই আছে; ইন্টারনেট ছাড়া AP মোডেও চলবে।
const char PAGE_HTML[] PROGMEM = R"HSH(<!doctype html><html lang="bn"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#090614">
<title>HASAN SMART HOME</title><style>
:root{--bg:#090614;--v:#8b5cf6;--m:#d946ef;--g:rgba(255,255,255,.06);--ln:rgba(255,255,255,.12);--tx:#f2effd;--mu:#a9a3c9;--on:#fbbf24;--ok:#34d399;--bad:#fb7185;--r:22px}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
html{color-scheme:dark}
body{font:500 15px/1.55 "Noto Sans Bengali","Hind Siliguri","Nirmala UI","Kalpurush",system-ui,sans-serif;color:var(--tx);background:var(--bg);min-height:100vh;overflow-x:hidden}
.orb{position:fixed;width:60vmax;height:60vmax;border-radius:50%;filter:blur(90px);opacity:.45;pointer-events:none;z-index:0;animation:dr 28s ease-in-out infinite alternate}
.o1{background:#5b21b6;top:-26vmax;left:-22vmax}.o2{background:#a21caf;bottom:-32vmax;right:-26vmax;animation-delay:-11s}
@keyframes dr{to{transform:translate(8vmax,6vmax) scale(1.12)}}
header,main,nav{position:relative;z-index:1}
header{position:sticky;top:0;z-index:5;display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;padding:calc(12px + env(safe-area-inset-top)) 16px 12px;background:linear-gradient(#090614f5 60%,#09061400)}
.brand{display:flex;flex-direction:column;line-height:1.25}
.lg{font-size:20px;font-weight:800;letter-spacing:.7px;background:linear-gradient(90deg,#c4b5fd,#f0abfc 60%,#fda4af);-webkit-background-clip:text;background-clip:text;color:transparent}
.sub{font-size:12px;color:var(--mu);font-weight:500}
.chips{display:flex;gap:6px;flex-wrap:wrap}
.chip{display:flex;align-items:center;gap:6px;font-size:12px;padding:4px 10px;border-radius:99px;background:var(--g);border:1px solid var(--ln);color:var(--mu)}
.dot{width:8px;height:8px;border-radius:50%;background:#6b6590}.dot.ok{background:var(--ok);box-shadow:0 0 8px var(--ok)}.dot.wait{background:var(--on);animation:pl 1.1s infinite}.dot.bad{background:var(--bad)}
@keyframes pl{50%{opacity:.25}}
main{padding:0 14px 120px;max-width:780px;margin:0 auto}
.gl{background:var(--g);border:1px solid var(--ln);border-radius:var(--r);box-shadow:inset 0 1px 0 rgba(255,255,255,.07),0 12px 32px rgba(0,0,0,.28);-webkit-backdrop-filter:blur(16px);backdrop-filter:blur(16px)}
.tab{display:none}.tab.a{display:block;animation:fi .25s}
@keyframes fi{from{opacity:0;transform:translateY(6px)}}
h3{font-size:13px;letter-spacing:.4px;color:var(--mu);margin:22px 6px 10px;font-weight:700}
.hero{display:flex;align-items:center;gap:20px;padding:20px;flex-wrap:wrap;margin-top:4px}
.ring{--p:0;width:148px;height:148px;border-radius:50%;background:conic-gradient(from -90deg,var(--v),var(--m) calc(var(--p)*1%),rgba(255,255,255,.09) 0);display:grid;place-items:center;flex:none;transition:.35s;box-shadow:0 0 40px rgba(217,70,239,.18)}
.ring .in{width:120px;height:120px;border-radius:50%;background:#120c26;display:grid;place-items:center;text-align:center;line-height:1.15}
.ring b{font-size:40px;font-weight:800}.ring small{color:var(--mu);font-size:12px}
.hb{display:flex;flex-direction:column;gap:10px;flex:1;min-width:170px}
.row2{display:flex;gap:8px}
.btn{font:inherit;color:var(--tx);background:var(--g);border:1px solid var(--ln);border-radius:16px;padding:10px 16px;min-height:48px;cursor:pointer;transition:.15s}
.btn.p2{background:linear-gradient(135deg,var(--v),var(--m));border-color:transparent;font-weight:700;box-shadow:0 8px 22px rgba(139,92,246,.35)}
.btn:active{transform:scale(.97)}
.btn:focus-visible,input:focus-visible,select:focus-visible{outline:2px solid #c4b5fd;outline-offset:2px}
.grid{display:grid;grid-template-columns:repeat(2,1fr);gap:12px}
@media(min-width:620px){.grid{grid-template-columns:repeat(3,1fr)}}
.lc{padding:16px;cursor:pointer;display:flex;flex-direction:column;gap:12px;min-height:158px;position:relative;user-select:none;transition:.3s}
.bulb{width:62px;height:62px;border-radius:50%;display:grid;place-items:center;background:radial-gradient(circle at 50% 40%,rgba(255,255,255,.1),rgba(255,255,255,.03));border:1px solid var(--ln);transition:.3s}
.bulb svg{width:34px;height:34px}.bulb .gs{fill:#5d5785;transition:.3s}.bulb .fl{fill:none;stroke:#2a2250;stroke-width:1.5;stroke-linecap:round;stroke-linejoin:round}.bulb rect{fill:#4a4470}
.lt b{display:block;font-size:16px}.lt small{color:var(--mu)}
.lc.on{background:linear-gradient(160deg,rgba(139,92,246,.5),rgba(217,70,239,.28));border-color:rgba(251,191,36,.5);box-shadow:inset 0 1px 0 rgba(255,255,255,.12),0 0 30px rgba(251,191,36,.15)}
.lc.on .bulb{background:radial-gradient(circle at 50% 40%,rgba(251,191,36,.45),rgba(251,191,36,.08));border-color:rgba(251,191,36,.6);animation:gw 3.2s ease-in-out infinite}
.lc.on .bulb .gs{fill:var(--on);filter:drop-shadow(0 0 7px rgba(251,191,36,.9))}.lc.on .bulb .fl{stroke:#b45309}
@keyframes gw{50%{box-shadow:0 0 26px rgba(251,191,36,.45)}}
.lc.on .lt small{color:#fde68a}
.sw{position:absolute;top:18px;right:16px;width:46px;height:26px;border-radius:99px;background:rgba(255,255,255,.14);transition:.25s}
.sw:after{content:"";position:absolute;top:3px;left:3px;width:20px;height:20px;border-radius:50%;background:#fff;transition:.25s;box-shadow:0 2px 6px rgba(0,0,0,.4)}
.on .sw{background:var(--ok)}.on .sw:after{left:23px}
.tl{padding:13px 15px}.tl small{display:block;color:var(--mu);font-size:12px}.tl b{font-size:15px}.tl em{display:block;font-style:normal;color:var(--mu);font-size:12px;word-break:break-word}
.ok{color:var(--ok)}.bad{color:var(--bad)}.mu{color:var(--mu)}.wait{color:var(--on)}
.list{padding:6px 16px}.row{display:flex;align-items:center;gap:8px;flex-wrap:wrap;padding:11px 0;border-bottom:1px solid var(--ln)}.row:last-child{border:0}.row .g{flex:1;min-width:130px}
input,select{font:inherit;color:var(--tx);background:rgba(255,255,255,.08);border:1px solid var(--ln);border-radius:14px;padding:9px 13px;min-height:44px;max-width:100%}
input[type=number]{width:100px}input[type=checkbox]{min-height:0;width:19px;height:19px;padding:0;accent-color:var(--m)}select option{background:#1a1334}
.wst{margin:10px 0;padding:12px 14px;border-radius:16px;background:rgba(255,255,255,.05);border:1px solid var(--ln)}.wst.ok{border-color:rgba(52,211,153,.5)}.wst.bad{border-color:rgba(251,113,133,.5)}.wst.wait{border-color:rgba(251,191,36,.5)}
.spin{display:inline-block;width:14px;height:14px;border:2px solid rgba(255,255,255,.25);border-top-color:var(--on);border-radius:50%;animation:sp .8s linear infinite;vertical-align:-2px}@keyframes sp{to{transform:rotate(360deg)}}
.warn{margin-top:12px;padding:12px 14px;border:1px solid rgba(251,113,133,.5);border-radius:16px;background:rgba(251,113,133,.1)}
nav{position:fixed;left:12px;right:12px;bottom:calc(10px + env(safe-area-inset-bottom));display:flex;gap:2px;padding:6px;max-width:756px;margin:0 auto;border-radius:26px;background:rgba(18,12,38,.82);border:1px solid var(--ln);-webkit-backdrop-filter:blur(18px);backdrop-filter:blur(18px);box-shadow:0 14px 40px rgba(0,0,0,.5);z-index:6}
nav button{flex:1;display:flex;flex-direction:column;align-items:center;gap:2px;font:inherit;font-size:11px;color:var(--mu);background:none;border:0;padding:7px 2px;min-height:52px;cursor:pointer;border-radius:20px;transition:.2s}
nav svg{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
nav button.a{color:#fff;background:linear-gradient(135deg,rgba(139,92,246,.6),rgba(217,70,239,.45))}
.ov{position:fixed;inset:0;background:rgba(7,4,18,.92);display:none;place-items:center;padding:20px;z-index:9}.ov.s{display:grid}
.mb{width:100%;max-width:360px;padding:26px 22px;display:flex;flex-direction:column;gap:12px;background:rgba(23,16,52,.9);text-align:center}
.mb .big{width:74px;height:74px;margin:0 auto;border-radius:50%;display:grid;place-items:center;background:radial-gradient(circle,rgba(251,191,36,.4),rgba(251,191,36,.05));border:1px solid rgba(251,191,36,.5);box-shadow:0 0 34px rgba(251,191,36,.25)}.mb .big svg{width:40px;height:40px}.mb .big .gs{fill:var(--on)}.mb .big .fl{fill:none;stroke:#b45309;stroke-width:1.5}.mb .big rect{fill:#8a6a1f}
.bar{height:10px;border-radius:9px;background:rgba(255,255,255,.1);overflow:hidden}.bar i{display:block;height:100%;background:linear-gradient(90deg,var(--v),var(--m));width:0;transition:width .12s}
#toast{position:fixed;left:50%;bottom:96px;transform:translateX(-50%);background:#2a1c55;border:1px solid var(--ln);padding:11px 18px;border-radius:16px;display:none;z-index:10;max-width:90%;text-align:center;box-shadow:0 10px 30px rgba(0,0,0,.5)}
.dy{display:flex;gap:6px 12px;flex-wrap:wrap}.dy label{font-size:13px;color:var(--mu);display:flex;align-items:center;gap:5px}
.bk{margin:16px 6px 0;color:var(--mu);cursor:pointer;font-weight:700;display:inline-block;padding:6px 4px}
.rcg{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:8px}.rb{padding:10px 2px;min-height:50px;font-size:13px;border-radius:14px;line-height:1.2}.rb.e{outline:1px dashed var(--on)}.rb.h{background:rgba(251,191,36,.18)}
.pf{display:flex;gap:6px;flex-wrap:wrap;margin:8px 0}.pf .btn{min-height:40px;padding:6px 12px;font-size:13px}.pf .btn.p2{box-shadow:none}
@media(prefers-reduced-motion:reduce){*{transition:none!important;animation:none!important}}
.bk{display:inline-flex!important;align-items:center;gap:8px;margin:8px 4px 12px;padding:8px 18px 8px 8px;border-radius:30px;background:#2563eb;color:#fff!important;font-weight:700;cursor:pointer}
.bk b{display:grid;place-items:center;width:28px;height:28px;border-radius:50%;background:#fff;color:#2563eb;font-size:18px}
#hub .row{margin:8px 0;padding:14px;border-radius:16px;background:rgba(127,127,127,.16)}
.ig{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin:10px 0}.ig .btn{min-height:56px}
.rb.e,.ik{background:#f5c518!important;color:#111!important}
.rb.e.h,.ik.h{background:#16a34a!important;color:#fff!important}
.ik.w,.rb.e.w{background:#f5c518!important;color:#111!important;outline:3px solid #ef4444;animation:bl .6s infinite alternate}@keyframes bl{to{opacity:.45}}
</style></head><body>
<div class="orb o1"></div><div class="orb o2"></div>
<header><div class="brand"><span class="lg">HASAN SMART HOME</span><span id="clk" class="sub"></span></div><div class="chips" id="chips"></div></header>
<main>
<section class="tab a" id="t0">
<div class="gl hero"><div class="ring" id="ring"><div class="in"><span><b id="rn">০</b><br><small id="rtot">৬টির মধ্যে চালু</small></span></div></div>
<div class="hb" id="hbtn"><button class="btn p2" onclick="mst(2)">মাস্টার চালু / বন্ধ</button>
<div class="row2"><button class="btn" style="flex:1" onclick="mst(1)">সব চালু</button><button class="btn" style="flex:1" onclick="mst(0)">সব বন্ধ</button></div>
<div class="mu">চালু: <b id="cOn">০</b> &nbsp;·&nbsp; বন্ধ: <b id="cOff">০</b></div></div></div>
<h3>লাইট</h3><div class="grid" id="lights"></div>
</section>

<section class="tab" id="t6"><div id="banner"></div><h3>সেটিং</h3><div class="gl list" id="hub"></div><h3>সিস্টেম অবস্থা</h3><div class="grid" id="stat"></div></section>

<section class="tab" id="t1">
<h3>লাইট টাইমার</h3><div class="gl list" id="tms"></div>
<h3>সব লাইট বন্ধের টাইমার</h3><div class="gl list"><div class="row"><input type="number" id="aom" min="1" max="1440" placeholder="মিনিট"><button class="btn" onclick="aoSet()">শুরু</button><button class="btn" onclick="aoCan()">বাতিল</button><span id="aor" class="mu"></span></div></div>
<h3>শিডিউল (নির্দিষ্ট সময়ে চালু/বন্ধ)</h3><p class="mu" id="tmsg" style="margin:0 6px 8px"></p><div class="gl list" id="rls"></div>
<h3>শুরু ও বিদ্যুৎ পুনরুদ্ধার</h3><div class="gl list" id="pwr"></div>
</section>

<section class="tab" id="t2">
<h3>IR রিমোট ম্যাপিং</h3><div id="scp"></div><div class="gl list" id="irs"></div>
<div class="row" style="margin-top:10px"><button class="btn p2" onclick="irDone()">✓ সেভ</button><button class="btn" style="color:var(--bad)" onclick="irDel()">🗑 সব ডিলিট</button></div>
<h3>হাতে Hex কোড লিখুন</h3><div class="gl list"><div class="row"><select id="is"></select><select id="ip"><option value="ANY">যেকোনো প্রোটোকল</option><option>NEC</option><option>SONY</option><option>RC5</option><option>RC6</option><option>SAMSUNG</option><option>LG</option><option>JVC</option></select></div>
<div class="row"><input id="ih" placeholder="Hex, যেমন FFA25D" maxlength="18" autocomplete="off"><input id="ib" type="number" min="1" max="64" placeholder="বিট"><button class="btn p2" onclick="irSet()">সেভ</button></div></div>
<p id="irp" class="mu" style="margin:12px 6px"></p><p id="irm" style="margin:12px 6px;font-weight:700"></p><p id="irl" class="mu" style="margin:0 6px"></p>
<p class="mu" style="margin:8px 6px">হলুদ বাটন চাপুন, তারপর ১৫ সেকেন্ডের মধ্যে রিমোটের বাটন চাপুন। সবুজ হলে সেভ হয়ে গেছে। Serial Monitor-এও (115200) প্রতিটি সংকেতের Protocol, Address, Command, Hex Data ও Bit Length দেখা যায়।</p>
</section>

<section class="tab" id="t3">
<h3>বাটন সেটিং</h3><div class="gl list" id="exB"></div>
<h3>A0 লাইভ মান</h3>
<div class="gl list"><div class="row"><span class="g">ADC মান: <b id="adc">০</b></span></div><div class="bar"><i id="adcb"></i></div><p id="bm" style="margin:12px 0;font-weight:700"></p></div>
<h3>ক্যালিব্রেশন</h3><div class="gl list" id="bts"></div>
<p class="mu" style="margin:8px 6px">"ক্যালিব্রেট" চেপে ১২ সেকেন্ডের মধ্যে ওই বাটনটি চেপে ধরে রাখুন। "আইডল" ক্যালিব্রেশনের সময় কোনো বাটন চাপবেন না।</p>
<div class="row"><button class="btn" onclick="btReset()">ডিফল্টে ফেরান</button></div>
</section>

<section class="tab" id="t4">
<h3>Wi-Fi সংযোগ (রাউটার)</h3><div class="gl list">
<div id="wst" class="wst mu"></div>
<div class="row"><button class="btn" onclick="scan()">নেটওয়ার্ক খুঁজুন</button><button class="btn" onclick="wfForget()">রাউটার ভুলে যান</button><button class="btn" onclick="act('wifi/retry',{},'চেষ্টা শুরু')">এখনই সংযোগ</button><span id="sc" class="mu"></span></div><div id="nets"></div>
<div class="row"><input id="ws" placeholder="Wi-Fi নাম (SSID)" maxlength="32" autocomplete="off"><input id="wp" type="password" placeholder="পাসওয়ার্ড (ওপেন হলে ফাঁকা)" maxlength="63" autocomplete="off"></div>
<div class="row"><label class="dy"><input type="checkbox" onchange="$('#wp').type=this.checked?'text':'password'"> পাসওয়ার্ড দেখান</label><button class="btn p2" onclick="wfSave()">সংযুক্ত করুন</button></div>
<p class="mu" style="padding:4px 0 10px;font-size:13px">শুধু ২.৪GHz ও WPA/WPA2 সমর্থিত। ৫GHz-only বা WPA3-only রাউটারে সংযোগ হবে না। সংযুক্ত হলে ফোনকে রাউটারের Wi-Fi-তে যুক্ত করে উপরের নতুন IP খুলুন। সুবিধার জন্য ব্রাউজার থেকে "হোম স্ক্রিনে যোগ করুন" দিয়ে শর্টকাট রাখতে পারেন।</p></div>
<h3>পাসওয়ার্ড</h3><div class="gl list">
<div class="row"><input id="po" type="password" placeholder="বর্তমান অ্যাডমিন পাসওয়ার্ড"></div>
<div class="row"><input id="pa" type="password" placeholder="নতুন অ্যাডমিন পাসওয়ার্ড (কমপক্ষে ৪)"><button class="btn" onclick="pwSet('admin','pa')">বদলান</button></div>
<div class="row"><input id="pp" type="password" placeholder="নতুন AP (Wi-Fi) পাসওয়ার্ড (৮–৩২)"><button class="btn" onclick="pwSet('ap','pp')">বদলান</button></div></div>
<h3>সফটওয়্যার আপডেট (OTA)</h3><div class="gl list"><div class="row"><input type="file" id="otaf" accept=".bin"><button class="btn p2" onclick="otaGo()">আপডেট</button></div><div class="bar" style="margin:6px 0"><i id="otab"></i></div><p class="mu" id="otam" style="font-size:13px;padding:4px 0 10px">Arduino IDE → Sketch → Export Compiled Binary থেকে পাওয়া .bin ফাইল বাছুন (bootloader নয়)। আপডেটে সেটিং মোছে না।</p></div>
<h3>সিস্টেম</h3><div class="gl list"><div class="row"><span class="g mu" id="sys"></span></div>
<div class="row"><button class="btn" onclick="doReboot()">রিস্টার্ট</button><button class="btn" onclick="lockNow()">সেটিং লক করুন</button></div>
<div class="row"><input id="fp" type="password" placeholder="অ্যাডমিন পাসওয়ার্ড"><button class="btn" style="color:var(--bad)" onclick="doFactory()">ফ্যাক্টরি রিসেট</button></div></div>
</section>

<section class="tab" id="t5"><h3>অ্যাক্টিভিটি লগ</h3><div class="gl list" id="lgt"></div></section>
<section class="tab" id="t7"><h3>IR ট্রান্সমিটার</h3><div class="gl list" id="exI"></div>
<h3>টিভি / ডিভাইস রিমোট</h3><div class="pf" id="rcpf"></div><div id="rcg"></div><div id="rce"></div>
<div class="row2" style="margin-top:10px"><button class="btn" style="flex:1" onclick="rcAll()">সব টিভি পাওয়ার (Samsung+LG+Sony+কাস্টম)</button></div>
<p class="mu" style="margin:10px 6px;font-size:13px">Samsung/LG/Sony-র কোড প্রচলিত তালিকা থেকে; মডেলভেদে কিছু বাটন না-ও চলতে পারে। না চললে "কাস্টম" প্রোফাইল বেছে "🎓 রিমোট শেখান" চালু করুন, বাটনে চাপুন, তারপর অরিজিনাল রিমোটের বাটন চেপে শিখিয়ে নিন। "সার্ভিস" বাটন পুরোনো Samsung-এ Info→Menu→Mute→Power পাঠায়।</p></section>
<section class="tab" id="t8"><h3>লাইট</h3><div class="gl list" id="exL"></div>
<h3>সুবিধা ও ফিচার</h3><div class="gl list" id="exF"></div>
<h3>Blynk, Sinric ও রিস্টার্ট রিপোর্ট</h3><div class="gl list" id="dg"></div>
<h3>নিজস্ব Wi-Fi (AP) ও স্ট্যাটাস LED</h3><div class="gl list" id="exN"></div></section>
</main>
<nav id="nav"></nav>

<div class="ov" id="lg"><div class="gl mb"><div class="big" id="bigb"></div><b style="font-size:19px">সেটিংসে ঢুকতে পাসওয়ার্ড দিন</b><span class="mu">লাইট নিয়ন্ত্রণে পাসওয়ার্ড লাগে না</span>
<input id="lp" type="password" placeholder="অ্যাডমিন পাসওয়ার্ড" autocomplete="current-password" onkeydown="if(event.key=='Enter')doLogin()"><span id="le" class="bad"></span>
<div class="row2"><button class="btn" style="flex:1" onclick="unlockDone(false)">বাতিল</button><button class="btn p2" style="flex:1" onclick="doLogin()">নিশ্চিত</button></div></div></div>
<div id="toast"></div>

<script>
const $=s=>document.querySelector(s),bn=n=>String(n).replace(/\d/g,d=>'০১২৩৪৫৬৭৮৯'[d]),p2=n=>(n<10?'0':'')+n;
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const SRC=['ওয়েব','পুশ বাটন','IR রিমোট','Google Assistant (Sinric)','Blynk','টাইমার','শিডিউল','পাওয়ার-অন','সিস্টেম'];
const EV=['সিস্টেম চালু','Wi-Fi সংযুক্ত','Wi-Fi বিচ্ছিন্ন','AP চালু','Sinric সংযুক্ত','Sinric বিচ্ছিন্ন','Blynk সংযুক্ত','Blynk বিচ্ছিন্ন'];
const DN=['রবি','সোম','মঙ্গল','বুধ','বৃহঃ','শুক্র','শনি'];
const SRM={0:'কনফিগার হয়নি — কোডের ওপরে APP_KEY, APP_SECRET, DEVICE_ID বসান',1:'App Key ভুল — ৩৬ অক্ষরের (xxxxxxxx-xxxx-…) হতে হবে',2:'App Secret ভুল — ৭৩ অক্ষরের হতে হবে',3:'Device ID ভুল — প্রতিটি ২৪ অক্ষরের হেক্স হতে হবে',4:'Wi-Fi-র অপেক্ষা',5:'ইন্টারনেটের অপেক্ষা',7:'সংযোগ চেষ্টা চলছে…',8:'সংযুক্ত',10:'বন্ধ রাখা আছে (সেটিংস বা নিরাপদ মোড)',9:'সংযোগ হচ্ছে না — Key/Secret/Device ID মিলিয়ে দেখুন (SINRIC_DEBUG=1 করে Serial লগ দেখুন)'};
const BLM={0:'কনফিগার হয়নি — কোডের ওপরে BLYNK_* বসান',4:'Wi-Fi-র অপেক্ষা',5:'ইন্টারনেটের অপেক্ষা',7:'সংযোগ চেষ্টা চলছে…',8:'সংযুক্ত',10:'বন্ধ রাখা আছে (সেটিংস)',9:'বারবার ব্যর্থ — Auth Token / Template ID ঠিক আছে কি দেখুন'};
const WR={1:'অজানা কারণ',2:'অথেনটিকেশনের মেয়াদ শেষ',3:'রাউটার সংযোগ ছেড়ে দিয়েছে',8:'রাউটার সংযোগ ছেড়ে দিয়েছে',15:'পাসওয়ার্ড ভুল বা রাউটারের সিকিউরিটি সমর্থিত নয়',200:'সিগন্যাল হারিয়ে গেছে',201:'নেটওয়ার্ক পাওয়া যায়নি (নাম ঠিক? ২.৪GHz?)',202:'অথেনটিকেশন ব্যর্থ — পাসওয়ার্ড ভুল বা WPA3',203:'রাউটার সংযোগ নিচ্ছে না (MAC ফিল্টার/ডিভাইস সীমা)',204:'হ্যান্ডশেক টাইমআউট — পাসওয়ার্ড ভুল বা সিগন্যাল দুর্বল'};
const BULB='<svg viewBox="0 0 24 24"><path class="gs" d="M12 2.6a6.4 6.4 0 0 0-3.6 11.7c.5.4.8.9.8 1.5V17h5.6v-1.2c0-.6.3-1.1.8-1.5A6.4 6.4 0 0 0 12 2.6z"/><path class="fl" d="M10 9.4l2 2.6 2-2.6"/><rect x="9.2" y="18.2" width="5.6" height="1.8" rx=".9"/><rect x="10.2" y="20.8" width="3.6" height="1.5" rx=".75"/></svg>';
const NAV=[['হোম','<path d="M3 11l9-8 9 8v9a1 1 0 0 1-1 1h-5v-6H9v6H4a1 1 0 0 1-1-1z"/>'],['সেটিং','<circle cx="12" cy="12" r="3"/><path d="M12 2v3M12 19v3M2 12h3M19 12h3M5 5l2 2M17 17l2 2M19 5l-2 2M7 17l-2 2"/>']];
const HUB=[[8,'💡','লাইট ও ফিচার','লাইট সংখ্যা, নাম, রিলে হাই/লো, ফিচার অন/অফ'],[1,'⏱','টাইমার ও শিডিউল','নির্দিষ্ট সময়ে চালু/বন্ধ'],[2,'📡','IR রিমোট ম্যাপিং','যেকোনো রিমোটের Hex কোড দিয়ে লাইট চালান'],[3,'🔘','বাটন সেটআপ','পুশ/সুইচ, রেজিস্টর ল্যাডার'],[7,'📺','টিভি / ডিভাইস রিমোট','IR ট্রান্সমিটার দিয়ে টিভিসহ যেকোনো কিছু'],[4,'📶','Wi-Fi, পাসওয়ার্ড ও আপডেট','রাউটার, PIN, ফার্মওয়্যার আপডেট'],[5,'📜','অ্যাক্টিভিটি লগ','কে কখন কী চালিয়েছে']];
const LI=()=>[...Array(LN).keys()];
const FAST=600;
let S=null,L=null,CF=null,AU=null,IR=null,BT=null,LOG=[],NETS=[],tab=0,running=false,slowN=0,irKey='',btKey='',wfWait=false,lock=[0,0,0,0,0,0],LN=6,homeV=-1,HM=1,HN=[],hLoading=0,otaBusy=0,RCP=0,rcEdit=0,RCC=null;
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
const setHtml=(e,h)=>{if(e&&e._h!==h){e._h=h;e.innerHTML=h}};
const vib=()=>{try{navigator.vibrate&&navigator.vibrate(12)}catch(e){}};
function toast(m){const t=$('#toast');t.textContent=m;t.style.display='block';clearTimeout(t._h);t._h=setTimeout(()=>t.style.display='none',3000)}
let unlockP=null,unlockRes=null,fails=0;
function askUnlock(){if(unlockP)return unlockP;$('#lg').classList.add('s');$('#lp').value='';$('#le').textContent='';setTimeout(()=>$('#lp').focus(),60);unlockP=new Promise(r=>{unlockRes=r});return unlockP}
function unlockDone(ok){$('#lg').classList.remove('s');const r=unlockRes;unlockP=null;unlockRes=null;if(r)r(ok)}
async function api(p,d){
 for(let k=0;k<2;k++){
  try{const r=await fetch('/api/'+p,d?{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(d)}:{});
   const j=await r.json().catch(()=>({}));
   if(r.status==401&&j.err=='auth'){if(await askUnlock())continue;return {ok:0,err:'cancel'}}
   return j}catch(e){return null}}
 return null}
const ERR={txpin:'এই পিন আগে থেকেই ব্যবহৃত — অন্য পিন বাছুন',nocode:'এই বাটনের কোড নেই — কাস্টম প্রোফাইলে শিখিয়ে নিন',notx:'আগে IR ট্রান্সমিটারের পিন বাছুন',upd:'আপডেট ব্যর্থ',pin:'মাস্টার পিন লাইটের পিনগুলোর বাইরে হতে হবে',dup:'এই কোড আরেকটি বাটনে আছে',long:'নাম বেশি লম্বা (বাংলায় প্রায় ১১ অক্ষর) বা মিনিট ভুল',bad_old:'বর্তমান পাসওয়ার্ড ভুল',bad_pw:'পাসওয়ার্ড ভুল',short:'নতুন পাসওয়ার্ড কমপক্ষে ৪ অক্ষরের হতে হবে',short_ap:'AP পাসওয়ার্ড ৮–৩২ অক্ষরের হতে হবে (WPA2 নিয়ম)',locked:'অনেকবার ভুল হয়েছে — ১ মিনিট পর চেষ্টা করুন'};
async function act(p,d,m){const j=await api(p,d);if(j&&j.ok){toast(m||'সংরক্ষিত হয়েছে');return j}if(j&&j.err=='cancel')return null;if(j)toast('ব্যর্থ: '+(ERR[j.err]||'ইনপুট ঠিক নয়'));else toast('ডিভাইসের সাথে সংযোগ নেই');return null}
const up=s=>{const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return bn((d?d+' দিন ':'')+p2(h)+':'+p2(m)+':'+p2(s%60))};
const tmf=(e,u)=>{if(!e)return 'আপটাইম '+up(u);const d=new Date((e+(S?S.tz:360)*60)*1000);return bn(p2(d.getUTCDate())+'/'+p2(d.getUTCMonth()+1)+' '+p2(d.getUTCHours())+':'+p2(d.getUTCMinutes())+':'+p2(d.getUTCSeconds()))};
const rem=s=>bn(Math.floor(s/60))+' মি '+bn(s%60)+' সে';
const cc=st=>st==8?'ok':st==0?'':(st>=4&&st<=7)?'wait':'bad';
const chip=(n,c)=>`<span class="chip"><i class="dot ${c}"></i>${n}</span>`;
const T=(t,v,c,e)=>`<div class="gl tl"><small>${t}</small><b class="${c||''}">${v}</b>${e?`<em>${esc(e)}</em>`:''}</div>`;
const opt=(a,v)=>a.map((x,i)=>`<option value="${i}" ${i==v?'selected':''}>${x}</option>`).join('');

/* ---------- নির্মাণ (একবার) ---------- */
function build(){
 $('#bigb').innerHTML=BULB;
 $('#nav').innerHTML=NAV.map((n,i)=>`<button class="${i?'':'a'}" onclick="go(${i?6:0})"><svg viewBox="0 0 24 24">${n[1]}</svg><span>${n[0]}</span></button>`).join('');
 ['t1','t2','t3','t4','t5','t7','t8'].forEach(id=>document.getElementById(id).insertAdjacentHTML('afterbegin','<div class="bk" onclick="go(6)"><b>←</b> সেটিং</div>'));
 $('#hub').innerHTML=HUB.map(h=>`<div class="row" style="cursor:pointer" onclick="go(${h[0]})"><span style="font-size:22px">${h[1]}</span><span class="g"><b>${h[2]}</b><br><span class="mu" style="font-size:12px">${h[3]}</span></span><span class="mu">›</span></div>`).join('')}
async function loadHome(){const j=await api('home');if(!j||!j.ok)return;LN=j.n;HM=j.hm;HN=j.nm;homeV=j.v;
 $('#lights').innerHTML=HN.map((n,i)=>`<div class="gl lc" id="lc${i}" onclick="tg(${i+1})"><div class="bulb">${BULB}</div><div class="lt"><b>${n?esc(n):'লাইট '+bn(i+1)}</b><small>বন্ধ</small></div><i class="sw"></i></div>`).join('');
 $('#rtot').textContent=bn(LN)+'টির মধ্যে চালু';$('#hbtn').style.display=HM?'':'none';lock=[0,0,0,0,0,0];if(L)applyLights(L.l)}

/* ---------- লাইভ (প্রতি ২৫০ms) ---------- */
function applyLights(l){const on=l.filter(x=>x).length;const t=Date.now();
 l.forEach((v,i)=>{if(t<lock[i])return;const c=$('#lc'+i);if(!c)return;if(c.classList.contains('on')!=!!v){c.classList.toggle('on',!!v);c.querySelector('small').textContent=v?'চালু':'বন্ধ'}});
 $('#rn').textContent=bn(on);$('#ring').style.setProperty('--p',on*100/Math.max(1,l.length));$('#cOn').textContent=bn(on);$('#cOff').textContent=bn(l.length-on)}
function applyLive(j){L=j;if((j.v!==homeV||j.n!==LN)&&!hLoading){hLoading=1;loadHome().finally(()=>hLoading=0)}applyLights(j.l);
 const wc=j.w==2?'ok':j.w==1?'wait':j.w==3?'bad':'';
 setHtml($('#chips'),chip('Wi-Fi',wc)+chip('ইন্টারনেট',j.net?'ok':(j.w==2?'bad':''))+chip('Sinric',cc(j.sr))+chip('Blynk',cc(j.bl)));
 $('#clk').textContent=j.t?tmf(j.t,0)+' · আপটাইম '+up(j.up):'সময় সিঙ্ক হয়নি · আপটাইম '+up(j.up);
 wifiPanel();if(S&&tab==6)rTiles()}
function wifiPanel(){const e=$('#wst');if(!e||!L)return;let h,c='mu';
 if(L.w==2){h=`✓ সংযুক্ত: <b>${esc(S?S.sta.ssid:'')}</b><br>IP: ${esc(L.ip)} · সিগন্যাল ${bn(L.rssi)} dBm<br><span class="mu">রাউটারের Wi-Fi-তে যুক্ত থেকে খুলুন: http://${esc(L.ip)}</span>`;c='ok'}
 else if(L.w==1){h='<span class="spin"></span> সংযোগ হচ্ছে… (১০–২০ সেকেন্ড লাগতে পারে)';c='wait'}
 else if(L.w==3){h=`✗ সংযোগ হয়নি — ${WR[L.wr]||'কারণ-কোড '+bn(L.wr)}<br><span class="mu">স্বয়ংক্রিয় পুনঃচেষ্টা চলছে।</span>`;c='bad'}
 else h='কোনো রাউটার সেট করা নেই — শুধু AP মোডে চলছে';
 setHtml(e,h);e.className='wst '+c;
 if(wfWait){if(L.w==2){toast('✓ Wi-Fi সংযুক্ত হয়েছে');wfWait=false}else if(L.w==3&&L.wr){toast('✗ সংযোগ ব্যর্থ — '+(WR[L.wr]||'কোড '+bn(L.wr)));wfWait=false}}}

/* ---------- ধীর অবস্থা (২ সেকেন্ডে) ---------- */
function rTiles(){const j=S,l=L||{};const sr=l.sr!==undefined?l.sr:j.sr.st,bl=l.bl!==undefined?l.bl:j.bl.st,net=l.net!==undefined?l.net:j.net,w=l.w!==undefined?l.w:(j.sta.up?2:0);
 setHtml($('#stat'),T('Wi-Fi',w==2?'সংযুক্ত':w==1?'সংযোগ হচ্ছে…':'সংযুক্ত নয়',w==2?'ok':w==1?'wait':'bad',w==2?j.sta.ssid+' · '+bn(j.sta.rssi)+' dBm · '+j.sta.ip:(j.ap.on?'AP: '+j.ap.ssid+' · 192.168.4.1':''))
  +T('ইন্টারনেট',net?'আছে':'নেই',net?'ok':'bad')
  +T('Sinric Pro (লাইট ১–৩)',SRM[sr]||'—',cc(sr)||'mu')
  +T('Blynk (লাইট ১–৬)',BLM[bl]||'—',cc(bl)||'mu')
  +T('ESP8266','চালু','ok','হিপ '+bn(Math.round(j.esp.heap/1024))+' KB (বৃহত্তম ব্লক '+bn(Math.round(j.esp.blk/1024))+' KB) · '+bn(j.esp.mhz)+' MHz · v'+j.fw)
  +T('সিস্টেম আপটাইম',up(j.up))
  +T('Access Point',j.ap.on?'চালু':'বন্ধ',j.ap.on?'ok':'mu',j.ap.on?j.ap.ssid+' · 192.168.4.1 · ক্লায়েন্ট '+bn(j.ap.cl):''))}
function rState(){const j=S;
 $('#banner').innerHTML=(!j.fs?'<div class="warn">⚠ ফাইল সিস্টেম (LittleFS) চালু হয়নি — Arduino IDE → Tools → Flash Size-এ "4MB (FS:2MB OTA:~1019KB)" বেছে আবার Upload করুন, নইলে সেটিং সংরক্ষণ হবে না।</div>':'')+(j.sf?'<div class="warn">⚠ সেটিং সংরক্ষণ ব্যর্থ হয়েছে — Flash Size (FS) সেটিং ও Serial লগ দেখুন।</div>':'');
 rTiles();
 for(let i=0;i<LN;i++){const e=$('#tr'+i);if(e)e.textContent=j.tm[i]?rem(j.tm[i])+' ('+(j.ta[i]?'চালু':'বন্ধ')+' হবে)':''}
 const a=$('#aor');if(a)a.textContent=j.ao?rem(j.ao)+' পরে সব বন্ধ':'';wifiPanel()}
async function refresh(){const j=await api('state');if(j&&j.ok){S=j;rState();applyLights(j.l)}}
const ltxt=e=>e.k==0?`লাইট ${bn(e.i+1)} ${e.s?'চালু':'বন্ধ'} — ${SRC[e.c]}`:e.k==1?`মাস্টার ${e.s?'চালু':'বন্ধ'} — ${SRC[e.c]}`:(EV[e.i]||'ইভেন্ট');
const lrow=e=>`<div class="row"><span class="g">${ltxt(e)}</span><span class="mu">${tmf(e.t,e.u)}</span></div>`;
async function loadLog(){const j=await api('log');if(!j||!j.e)return;LOG=j.e;setHtml($('#rec'),LOG.slice(0,6).map(lrow).join('')||'<div class="row mu">এখনো কোনো কার্যকলাপ নেই</div>');if(tab==5)setHtml($('#lgt'),LOG.map(lrow).join(''))}
async function tg(i){const c=$('#lc'+(i-1));if(!c)return;const on=!c.classList.contains('on');c.classList.toggle('on',on);c.querySelector('small').textContent=on?'চালু':'বন্ধ';lock[i-1]=Date.now()+900;vib();
 const j=await api('light',{i,s:on?1:0});lock[i-1]=0;if(j&&j.l)applyLights(j.l)}
async function mst(s){vib();const j=await api('master',{s});lock=[0,0,0,0,0,0];if(j&&j.l)applyLights(j.l)}

async function go(n){
 if(n>0){const j=await api('ping');if(!j||!j.ok)return;if(n!=6&&n!=5)await loadExtra()}
 tab=n;document.querySelectorAll('.tab').forEach(e=>e.classList.toggle('a',e.id=='t'+n));document.querySelectorAll('#nav button').forEach((e,i)=>e.classList.toggle('a',(n==0)==(i==0)));
 if(n==6){await refresh();rTiles()}if(n==1){await refresh();loadAuto()}if(n==2){irKey='';loadIr()}if(n==3){btKey='';drawExtra();loadBtn()}
 if(n==4){await refresh();loadSet()}if(n==5)loadLog();if(n==7){drawExtra();rcDraw()}if(n==8){drawExtra();loadDiag()}
 window.scrollTo(0,0)}

/* ---------- অটোমেশন ---------- */
async function loadAuto(){const a=await api('auto'),c=await api('config');if(!a||!c)return;AU=a;CF=c;
 $('#tms').innerHTML=LI().map(i=>`<div class="row"><b style="min-width:64px">লাইট ${bn(i+1)}</b><input type="number" id="tmm${i}" min="1" max="1440" placeholder="মিনিট"><select id="tma${i}"><option value="0">বন্ধ হবে</option><option value="1">চালু হবে</option></select><button class="btn" onclick="tmSet(${i})">শুরু</button><button class="btn" onclick="tmCan(${i})">বাতিল</button><span class="mu" id="tr${i}"></span></div>`).join('');
 $('#tmsg').textContent=S&&S.t?'সময় সিঙ্ক আছে — শিডিউল সক্রিয়।':'সময় সিঙ্ক হয়নি (ইন্টারনেট লাগবে) — শিডিউল সময় সিঙ্ক না হওয়া পর্যন্ত চলবে না। টাইমার অফলাইনেও চলে।';
 $('#rls').innerHTML=AU.r.map(ruleRow).join('');
 $('#pwr').innerHTML=`<div class="row"><span class="g">রিস্টার্ট/রিসেটের পর অবস্থা</span><select id="csm">${opt(['সব বন্ধ','শেষ অবস্থা','সব চালু'],CF.sm)}</select></div>
<div class="row"><span class="g">বিদ্যুৎ ফিরলে (পাওয়ার-অন)</span><select id="cpm">${opt(['সব বন্ধ (নিরাপদ)','শেষ অবস্থা','সব চালু'],CF.pm)}</select></div>
<div class="row"><label class="dy"><input type="checkbox" id="car" ${CF.ar?'checked':''}> Wi-Fi অটো রিকানেক্ট</label></div>
<div class="row"><span class="g">সময়ক্ষেত্র (UTC থেকে ঘণ্টা)</span><input type="number" id="ctz" step="0.5" min="-12" max="14" value="${CF.tz/60}"></div>
<div class="row"><button class="btn p2" onclick="cfgSave()">সংরক্ষণ</button></div>`;if(S)rState()}
function tmSet(i){act('auto/timer',{i:i+1,m:$('#tmm'+i).value||0,a:$('#tma'+i).value},'টাইমার শুরু হয়েছে').then(j=>{if(j&&j.sta){S=j;rState()}})}
function tmCan(i){act('auto/timer',{i:i+1,m:0,a:0},'টাইমার বাতিল').then(j=>{if(j&&j.sta){S=j;rState()}})}
function aoSet(){act('auto/alloff',{m:$('#aom').value||0},'টাইমার শুরু হয়েছে').then(j=>{if(j&&j.sta){S=j;rState()}})}
function aoCan(){act('auto/alloff',{m:0},'টাইমার বাতিল').then(j=>{if(j&&j.sta){S=j;rState()}})}
function ruleRow(r,i){return `<div class="row" style="align-items:flex-start"><div class="g"><label class="dy"><b>শিডিউল ${bn(i+1)}</b><input type="checkbox" id="re${i}" ${r.e?'checked':''}> সক্রিয়</label>
<div class="dy" style="margin:8px 0">${LI().map(k=>`<label><input type="checkbox" id="rm${i}_${k}" ${r.m>>k&1?'checked':''}>লাইট ${bn(k+1)}</label>`).join('')}</div>
<div class="dy" style="margin-bottom:8px">${DN.map((d,k)=>`<label><input type="checkbox" id="rd${i}_${k}" ${r.d>>k&1?'checked':''}>${d}</label>`).join('')}</div>
<div class="dy"><input type="time" id="rt${i}" value="${p2(r.h)}:${p2(r.n)}"><select id="ra${i}"><option value="1" ${r.a?'selected':''}>চালু করুন</option><option value="0" ${r.a?'':'selected'}>বন্ধ করুন</option></select><button class="btn" onclick="ruSave(${i})">সংরক্ষণ</button></div></div></div>`}
function ruSave(i){const t=($('#rt'+i).value||'').split(':');if(t.length<2){toast('সময় দিন');return}
 let m=0,d=0;for(let k=0;k<LN;k++)if($('#rm'+i+'_'+k).checked)m|=1<<k;for(let k=0;k<7;k++)if($('#rd'+i+'_'+k).checked)d|=1<<k;
 act('auto/rule',{r:i+1,e:$('#re'+i).checked?1:0,m,h:+t[0],n:+t[1],d,a:$('#ra'+i).value},'শিডিউল সংরক্ষিত')}
function cfgSave(){act('config',{sm:$('#csm').value,pm:$('#cpm').value,ar:$('#car').checked?1:0,tz:Math.round($('#ctz').value*60)})}

/* ---------- IR রিমোট ---------- */
const IRN=i=>i<6?`বাটন ${bn(i+1)} → ${nm(i)} চালু/বন্ধ`:['বাটন ৭ → মাস্টার চালু/বন্ধ','বাটন ৮ → সব বন্ধ','বাটন ৯ → সব চালু'][i-6];
async function loadIr(){const j=await api('ir');if(!j||!j.ok)return;IR=j;const k=JSON.stringify([j.s,LN,irR,j.lr]);
 if(k!=irKey){irKey=k;$('#irs').innerHTML='<div class="pf">'+['রিমোট ১','রিমোট ২','রিমোট ৩','মাস্টার রিমোট'].map((t,r)=>`<button class="btn ${r==irR?'p2':''}" onclick="irPick(${r})">${t}</button>`).join('')+'</div><div class="ig">'+[0,1,2,3,4,5,6,7,8].filter(i=>i>=6||i<LN).map(i=>{const n=irR*9+i;return `<button class="btn ik ${j.s[n]?'h':''} ${j.lr==n?'w':''}" onclick="irL(${n+1})">${i<6?nm(i):['মাস্টার','সব বন্ধ','সব চালু'][i-6]}</button>`}).join('')+'</div>'}
 const m=['','কোড সংরক্ষিত হয়েছে','সময় শেষ — আবার চেষ্টা করুন','এই কোড আরেকটি বাটনে আছে','এসি-ধরনের প্রোটোকল সমর্থিত নয়'];
 $('#irm').textContent=j.lr>=0?`বাটন ${bn(j.lr%9+1)}: রিমোটের বাটন চাপুন… (${bn(j.lt)} সেকেন্ড)`:(m[j.rs]||'');
 $('#irl').textContent=j.lp?`সর্বশেষ সংকেত: ${j.lp} · 0x${j.lv} · ${bn(j.lb)} বিট`:'';
 const pst=j.sl?'<span class="bad">পিন LOW আটকে আছে — OUT তার ভুল জায়গায়/শর্ট, বা সেন্সরের পিন উল্টো (VCC↔GND)</span>':(j.ec==0?'<span class="wait">এখনো কোনো সংকেত পাওয়া যায়নি — রিমোটের বাটন চাপুন</span>':`<span class="ok">✓ সেন্সর সংকেত পাচ্ছে</span> · সর্বশেষ ${bn(j.ea)} সেকেন্ড আগে`);
 $('#irp').innerHTML='IR সেন্সর (D4): '+(j.pl?'আইডল HIGH ✓':'এখন LOW')+' · '+pst+' · পরিবর্তন '+bn(j.ec)+(j.nd?` · <span class="wait">ডিকোড হয়নি ${bn(j.nd)} বার (রিমোট কাছে ধরুন/ব্যাটারি/অন্য প্রোটোকল?)</span>`:'')}
let irR=0,rcW=-1,rcT=0;
function irPick(r){irR=r;api('ir/cancel',{}).then(loadIr)}
function irDone(){api('ir/cancel',{}).then(loadIr);toast('সেভ হয়েছে')}
function irDel(){if(confirm('এই রিমোটের সব বাটন মুছবেন?'))act('ir/clear',{set:irR},'সব মুছে গেছে').then(()=>{irKey='';loadIr()})}
async function rcLearn(b){const me=++rcT,a=await api('ir');if(!a||!a.ok)return;if(!await act('ir/scan',{},'রিমোটের বাটন চাপুন'))return;rcW=b;await rcDraw();
 for(let k=0;k<50&&me==rcT&&rcEdit;k++){await sleep(400);const j=await api('ir');if(me!=rcT)return;
  if(j&&j.n!=a.n){if(j.sp=='ANY')toast('অচেনা প্রোটোকল — এই রিমোটের কোড পাঠানো যাবে না');else await act('rc/set',{p:RCP,b,pr:j.sp,d:j.sv,bits:j.sb},'সেভ হয়েছে');break}}
 if(me==rcT){rcW=-1;rcDraw()}}
function rcEnd(){rcEdit=0;rcT++;rcW=-1;api('ir/cancel',{});rcDraw();toast('সেভ হয়েছে')}
async function rcDel(){if(confirm('এই রিমোটের সব কোড মুছবেন?')){rcT++;rcW=-1;await act('rc/set',{p:RCP,all:1},'সব মুছে গেছে');rcDraw()}}
function irL(n){irRun=0;act('ir/learn',{slot:n},'শেখা শুরু').then(loadIr)}
let irRun=0;
function irStop(){irRun=0;act('ir/cancel',{},'থামানো হয়েছে').then(loadIr)}
async function irAll(){const me=++irRun;
 for(let n=1;n<=9&&me==irRun;){
  if(!await act('ir/learn',{slot:n},IRN(n-1)+' — রিমোটের বাটন চাপুন'))return;
  let j;do{await sleep(500);j=await api('ir')}while(me==irRun&&(!j||j.lr>=0));
  if(me!=irRun)return;irKey='';await loadIr();
  if(j.rs==1)n++;else if(j.rs==3){toast('এই কোড আগেই আছে — অন্য বাটন চাপুন');await sleep(1500)}else return;
  await sleep(900)}
 if(me==irRun)toast('সব বাটন সেভ হয়েছে')}
let scT=0,scD=null;
const scBox=h=>{$('#scp').innerHTML=h?`<div class="gl list" style="margin-bottom:10px"><div style="padding:12px 0">${h}</div></div>`:''};
async function irScan(n){const me=++scT,a=await api('ir');if(!a||!a.ok){toast('ডিভাইসের সাথে সংযোগ নেই');return}
 if(!await act('ir/scan',{},'রিমোটের বাটন চাপুন'))return;
 const stop=`<button class="btn" onclick="scStop()">বাতিল</button>`;
 scBox(`<b>${IRN(n-1)}</b><br>⏳ রিমোটের বাটন চাপুন…<br>${stop}`);$('#scp').scrollIntoView();
 for(let k=0;k<50&&me==scT;k++){await sleep(500);const j=await api('ir');if(me!=scT)return;
  if(j&&j.n!=a.n){scD={slot:n,p:j.sp,d:j.sv,b:j.sb};
   scBox(`<b>${IRN(n-1)}</b><br><span style="font-size:24px;font-weight:700">0x${esc(j.sv.toUpperCase())}</span><br><span class="mu">${esc(j.sp)} · ${bn(j.sb)} বিট</span><br><button class="btn p2" onclick="scSave()">সেভ করুন</button> <button class="btn" onclick="irScan(${n})">আবার স্ক্যান</button> ${stop}`);return}}
 if(me==scT)scBox('কোনো সংকেত আসেনি। সেন্সরের OUT → D4, VCC → 3V3, GND → GND মিলিয়ে দেখুন।')}
function scStop(){scT++;scBox('');act('ir/cancel',{},'বাতিল')}
async function scSave(){if(await act('ir/set',scD,'সেভ হয়েছে')){scBox('');irKey='';loadIr()}}
function irSet(){act('ir/set',{slot:$('#is').value,p:$('#ip').value,d:$('#ih').value,b:$('#ib').value||0},'কোড সেভ হয়েছে').then(j=>{if(j){irKey='';loadIr()}})}
function irC(n){act('ir/clear',{slot:n},'মুছে ফেলা হয়েছে').then(()=>{irKey='';loadIr()})}

/* ---------- বাটন ক্যালিব্রেশন ---------- */
async function loadBtn(){const j=await api('btn');if(!j||!j.ok)return;BT=j;$('#adc').textContent=bn(j.adc);$('#adcb').style.width=Math.min(100,j.adc/10.23)+'%';
 const ladder=EX&&EX.be==4,k=JSON.stringify([j.lo,j.hi,j.idle,ladder,EX&&EX.le]);
 if(k!=btKey){btKey=k;if(ladder){$('#bts').innerHTML=ladderRows()}else $('#bts').innerHTML=j.lo.map((l,i)=>`<div class="row"><span class="g"><b>বাটন ${bn(i+1)}</b> <span class="mu">${bn(l)} – ${bn(j.hi[i])}</span></span><button class="btn" onclick="btCal(${i+1})">ক্যালিব্রেট</button></div>`).join('')
  +`<div class="row"><span class="g"><b>আইডল (কিছু চাপা নেই)</b> <span class="mu">০ – ${bn(j.idle)}</span></span><button class="btn" onclick="btCal(7)">ক্যালিব্রেট</button></div>`}
 const m=['','ক্যালিব্রেশন সফল','সময় শেষ — আবার চেষ্টা করুন','মান অন্য জানালার সাথে মিলে গেছে — বাটন ঠিকভাবে চেপে ধরে আবার চেষ্টা করুন'];
 $('#bm').textContent=j.cs>=0?(j.cs==6?'কোনো বাটন চাপবেন না…':`বাটন ${bn(j.cs+1)} চেপে ধরে রাখুন…`):(m[j.cr]||'')}
const ladderRows=()=>EX.le.map((e,i)=>`<div class="row"><span class="g"><b>${i<6?nm(i):'মাস্টার'}</b> <span class="mu">${e?'প্রত্যাশিত ADC ≈ '+bn(e):'ব্যবহার নেই'}</span></span></div>`).join('')+`<div class="row"><span class="g">আইডল সীমা: ${bn(EX.li)}</span></div>`;
function btCal(n){act('btn/cal',{slot:n},'ক্যালিব্রেশন শুরু')}
function btReset(){act('btn/reset',{},'ডিফল্ট মান ফেরানো হয়েছে').then(()=>{btKey='';loadBtn()})}

/* ---------- সেটিংস ---------- */
async function loadSet(){const c=await api('config');if(!c||!S)return;CF=c;
 $('#sys').innerHTML=`ফার্মওয়্যার v${esc(S.fw)} · চিপ ${esc(S.esp.chip)}<br>হিপ ${bn(S.esp.heap)} বাইট (বৃহত্তম ব্লক ${bn(S.esp.blk)}, ফ্র্যাগমেন্টেশন ${bn(S.esp.frag)}%)<br>স্থানীয় ঠিকানা: http://${esc(c.host)}.local · AP: ${esc(c.apss)} (192.168.4.1)<br>সর্বশেষ রিস্টার্টের কারণ: ${esc(S.rr||'—')}<br>লাইট নিয়ন্ত্রণে পাসওয়ার্ড লাগে না; সেটিংসে ঢুকতে লাগে (ডিফল্ট ১২৩৪)।`;wifiPanel()}
async function scan(){$('#sc').textContent='খোঁজা হচ্ছে…';$('#nets').innerHTML='';const r0=await api('wifi/scan?new=1');if(!r0||!r0.ok){$('#sc').textContent='';return}
 for(let k=0;k<12;k++){await sleep(1500);const j=await api('wifi/scan');if(j&&j.scan){NETS=j.n;$('#sc').textContent=bn(NETS.length)+'টি নেটওয়ার্ক পাওয়া গেছে';
  $('#nets').innerHTML=NETS.map((n,i)=>`<div class="row" style="cursor:pointer" onclick="pick(${i})"><span class="g">${esc(n.s)}</span><span class="mu">${n.e?'🔒 ':''}${bn(n.r)} dBm</span></div>`).join('');return}}
 $('#sc').textContent='কিছু পাওয়া যায়নি — আবার চেষ্টা করুন'}
function pick(i){$('#ws').value=NETS[i].s;$('#wp').focus()}
async function wfSave(){const j=await act('wifi',{ssid:$('#ws').value,pass:$('#wp').value},'সংযোগের চেষ্টা শুরু হয়েছে…');if(j){wfWait=true;if(L){L.w=1;L.wr=0;wifiPanel()}}}
async function wfForget(){if(!confirm('সংরক্ষিত রাউটারের তথ্য মুছে ফেলবেন?'))return;act('wifi/forget',{},'রাউটারের তথ্য মুছেছে')}
async function pwSet(k,id){const j=await act('password',{k,o:$('#po').value,n:$('#'+id).value},'পাসওয়ার্ড বদলানো হয়েছে');if(j){$('#'+id).value='';if(k=='ap')toast('নতুন AP পাসওয়ার্ড দিয়ে আবার Wi-Fi-তে যুক্ত হতে হতে পারে')}}
async function doReboot(){if(confirm('ডিভাইস রিস্টার্ট হবে। লাইটগুলো কয়েক সেকেন্ড বন্ধ থাকতে পারে। চালিয়ে যাবেন?'))act('reboot',{},'রিস্টার্ট হচ্ছে…')}
async function doFactory(){if(!confirm('সব সেটিং (Wi-Fi, পাসওয়ার্ড, IR কোড, শিডিউল) মুছে যাবে। নিশ্চিত?'))return;act('factory',{p:$('#fp').value},'ফ্যাক্টরি রিসেট হচ্ছে…')}
let EX=null;
const nm=i=>EX&&EX.nm[i]?esc(EX.nm[i]):'লাইট '+bn(i+1);
async function loadExtra(){const j=await api('extra');if(!j||!j.ok)return;EX=j;
 $('#is').innerHTML=[0,1,2,3,4,5,6,7,8].filter(i=>i>=6||i<LN).map(i=>`<option value="${i+1}">${IRN(i)}</option>`).join('');irKey=''}
const sel=(id,label,list,v)=>`<div class="row"><span class="g">${label}</span><select id="${id}">${list.map(x=>`<option value="${x[0]}" ${x[0]==v?'selected':''}>${x[1]}</option>`).join('')}</select></div>`;
const YN=[[1,'চালু'],[0,'বন্ধ']];
const num=(id,label,v,mn,mx,suf)=>`<div class="row"><span class="g">${label}</span><input type="number" id="${id}" min="${mn}" max="${mx}" value="${v}">${suf?`<span class="mu">${suf}</span>`:''}</div>`;
const fmtR=v=>!v?'':v>=1000000?(v/1000000)+'M':v>=1000?(v/1000)+'K':String(v);
const parseR=t=>{t=String(t).trim().toUpperCase().replace(/OHMS?|Ω|\s/g,'');if(!t)return 0;let m=1;if(t.endsWith('K')){m=1000;t=t.slice(0,-1)}else if(t.endsWith('M')){m=1000000;t=t.slice(0,-1)}const x=parseFloat(t);return isFinite(x)&&x>=0?Math.round(x*m):0};
function drawExtra(){if(!EX)return;const e=EX;
 $('#exL').innerHTML=sel('xn','সক্রিয় লাইটের সংখ্যা',[1,2,3,4,5,6].map(k=>[k,bn(k)+'টি']),e.n)
 +sel('xrh','রিলে মডিউলের সিগন্যাল',[[1,'হাই (HIGH) দিলে রিলে চালু'],[0,'লো (LOW) দিলে রিলে চালু']],e.rh)
 +[0,1,2,3,4,5].map(i=>`<div class="row" style="opacity:${i<e.n?1:.45}"><b>${bn(i+1)}</b><input id="xn${i}" placeholder="লাইটের নাম" value="${esc(e.nm[i])}" maxlength="33"><input type="number" id="xa${i}" min="0" max="1440" value="${e.ao[i]}"><span class="mu">মিনিট পর অটো-বন্ধ</span><input type="number" id="xp${i}" min="0" max="3600" value="${e.ps[i]}"><span class="mu">সেকেন্ড পালস (গেট/বেল)</span></div>`).join('')
 +`<div class="row"><button class="btn p2" onclick="exSave()">সংরক্ষণ</button></div><p class="mu" style="padding:6px 0;font-size:13px">০ = বন্ধ। পালস দিলে রিলে নির্দিষ্ট সেকেন্ড চালু থেকে নিজে বন্ধ হয়। সংখ্যা কমালে বাকি লাইট বন্ধ থাকে ও হোমে দেখা যায় না।</p>`;
 $('#exF').innerHTML=sel('xcm','HTTP লিংক (/cmd — HTTP Shortcuts অ্যাপের জন্য)',YN,e.cm)+sel('xie','IR রিসিভার (রিমোটে লাইট কন্ট্রোল)',YN,e.ie)+sel('xbo','Blynk',YN,e.bo)
 +sel('xhm','হোমে মাস্টার / সব চালু-বন্ধ বোতাম',YN,e.hm)+sel('xev','প্রতি কাজে LED সংকেত',YN,e.ev)
 +num('xsm','সেটিংসের সেশন মেয়াদ',e.sm,5,240,'মিনিট')+num('xsg','রিলে চালুর বিরতি',e.sg*10,0,500,'ms (একসঙ্গে সব চালালে)')
 +sel('xrb','দৈনিক স্বয়ংক্রিয় রিস্টার্ট',[[255,'বন্ধ']].concat([...Array(24).keys()].map(h=>[h,bn(p2(h))+':০০'])),e.rb)
 +`<div class="row"><button class="btn p2" onclick="exSave()">সংরক্ষণ</button></div>`;
 const pcfTxt=e.be==2?`<div class="row"><span class="mu">বাটন মডিউল: ${e.pcf?'✅ পাওয়া গেছে':'❌ পাওয়া যায়নি'}</span></div>`:'';
 const dm=e.be==3||1?[0,1,2,3].map(i=>sel('xd'+i,['D3 (FLASH বাটনও)','RX','TX','A0 (→ 3V3)'][i]+' বাটন → কাজ',LI().map(k=>[k,nm(k)]).concat([[6,'মাস্টার']]),e.dm[i])).join(''):'';
 $('#exB').innerHTML=sel('xb','বাটনের সংযোগ ধরন',[[4,'A0 রেজিস্টর ল্যাডার (রেজিস্টরের মান লিখে)'],[1,'A0 ল্যাডার (ক্যালিব্রেট করে)'],[3,'মডিউল ছাড়া ৪টি (D3, RX, TX, A0)'],[2,'PCF8574 মডিউল (৬টি + মাস্টার)'],[0,'বন্ধ']],e.be)+pcfTxt
 +sel('xbt','বাটনের ধরন',[[0,'পুশ বাটন (চাপলে টগল)'],[1,'সুইচ (প্রতিবার ফ্লিপে টগল)'],[2,'সুইচ (অন = চালু, অফ = বন্ধ)']],e.bt)
 +`<p class="mu" style="padding:8px 0;font-size:13px"><b>A0 রেজিস্টর ল্যাডার:</b> প্রতিটি বাটনের এক পা 3V3-তে, অন্য পা একটি রেজিস্টর (Rk) হয়ে A0-তে। A0 থেকে GND-তে একটি পুল-ডাউন রেজিস্টর (Rpd)। রেজিস্টরের গায়ের মান নিচে লিখুন (যেমন 1K, 4.7K, 10K); ফাঁকা = সেই বাটন নেই। একসঙ্গে একটি বাটনই চাপুন। বাটন ৭ = মাস্টার।</p>`
 +`<div class="row"><span class="g">Rpd (A0 → GND)</span><input id="xlr0" value="${fmtR(e.lr[0])}" placeholder="10K"></div>`
 +[0,1,2,3,4,5,6].map(i=>`<div class="row"><span class="g">${i<6?nm(i):'মাস্টার'} — Rk</span><input id="xlk${i}" value="${fmtR(e.lr[i+1])}" placeholder="ফাঁকা"><span class="mu">${e.le[i]?'ADC ≈ '+bn(e.le[i]):''}</span></div>`).join('')
 +`<p class="mu" style="padding:4px 0 8px;font-size:13px">সুপারিশ (সহজলভ্য): Rpd = 10K; বাটন ১–৬ = 1K, 2.2K, 4.7K, 10K, 22K, 47K; মাস্টার = 100K।</p>`
 +`<div class="row"><b>মডিউল ছাড়া ৪টি বাটন কোনটি কী চালাবে</b></div>`+dm
 +`<div class="row"><button class="btn p2" onclick="exSave()">সংরক্ষণ</button></div>`;
 $('#exI').innerHTML=sel('xtx','IR ট্রান্সমিটার LED-এর পিন',[[255,'নেই'],[16,'D0'],[5,'D1'],[4,'D2'],[0,'D3 (ট্রানজিস্টর লাগবে)'],[14,'D5'],[12,'D6'],[13,'D7'],[1,'TX (ট্রানজিস্টর লাগবে)'],[3,'RX']],e.tx)
 +`<p class="mu" style="padding:6px 0;font-size:13px">যে পিনে IR LED লাগিয়েছেন সেটি বাছুন (ব্যবহৃত পিন বাছা যায় না — লাইট সংখ্যা কমালে রিলের পিন ফাঁকা হয়)। বেশি দূরত্বের জন্য ট্রানজিস্টর (যেমন 2N2222) দিয়ে চালান।</p><div class="row"><button class="btn p2" onclick="exSave()">সংরক্ষণ</button></div>`;
 $('#exN').innerHTML=`<div class="row"><span class="g">নিজস্ব Wi-Fi-র নাম</span><input id="xs" maxlength="32" value="${esc(e.apss)}"></div>`
 +sel('xc','Wi-Fi চ্যানেল',[1,2,3,4,5,6,7,8,9,10,11,12,13].map(c=>[c,bn(c)]),e.ch)
 +sel('xl','স্ট্যাটাস LED পিন',[[16,'D0 (GPIO16)'],[255,'LED নেই']],e.led)
 +sel('xh','LED সংযোগ',[[1,'পিন → রেজিস্টর → LED → GND'],[0,'3V3 → রেজিস্টর → LED → পিন']],e.lh)
 +sel('xo','সব ঠিক থাকলে LED',[[0,'৩ সেকেন্ডে এক ঝলক'],[1,'সবসময় জ্বলবে']],e.ls)
 +`<div class="row"><button class="btn p2" onclick="exSave()">সংরক্ষণ</button></div>`}
async function exSave(){if(!EX)return;const e=EX,v=(id,d)=>{const x=$('#'+id);return x?x.value:d};
 const d={apss:v('xs',e.apss),ch:v('xc',e.ch),led:v('xl',e.led),lh:v('xh',e.lh),ls:v('xo',e.ls),be:v('xb',e.be),bt:v('xbt',e.bt),ev:v('xev',e.ev),ie:v('xie',e.ie),
  n:v('xn',e.n),rh:v('xrh',e.rh),cm:v('xcm',e.cm),bo:v('xbo',e.bo),hm:v('xhm',e.hm),sm:v('xsm',e.sm),sg:Math.round((+v('xsg',e.sg*10)||0)/10),rb:v('xrb',e.rb),tx:v('xtx',e.tx),
  lr0:parseR(v('xlr0',fmtR(e.lr[0]))||'10K')||10000};
 for(let i=0;i<4;i++)d['d'+i]=v('xd'+i,e.dm[i]);
 for(let i=0;i<7;i++)d['lk'+i]=parseR(v('xlk'+i,fmtR(e.lr[i+1])));
 for(let i=0;i<6;i++){d['n'+i]=v('xn'+i,e.nm[i]).trim();d['a'+i]=v('xa'+i,e.ao[i])||0;d['ps'+i]=v('xp'+i,e.ps[i])||0}
 if(await act('extra',d)){await loadExtra();drawExtra();loadHome()}}
const RS={0:'পাওয়ার অন / বিদ্যুৎ চলে যাওয়া',1:'হার্ডওয়্যার ওয়াচডগ (কোড আটকে ছিল)',2:'ক্র্যাশ (Exception)',3:'সফটওয়্যার ওয়াচডগ (কোড আটকে ছিল)',4:'কোড নিজে রিস্টার্ট করেছে',5:'ঘুম থেকে জাগা',6:'RST পিন / রিসেট বাটন'};
async function loadDiag(){const j=await api('diag');if(!j||!j.ok)return;
 $('#dg').innerHTML=`<div class="row"><span class="g">Blynk: লাইট ১-এর Virtual Pin</span><input type="number" id="bb" min="0" max="26" value="${j.bb}"></div>
<div class="row"><span class="g">Blynk: মাস্টার পিন</span><input type="number" id="bm" min="0" max="31" value="${j.bm}"></div>`
 +sel('so','Sinric Pro',YN,j.so)+`<div class="row"><button class="btn p2" onclick="dgSave()">সংরক্ষণ</button></div>`
 +(j.safe?'<div class="warn">⚠ পরপর ক্র্যাশ হওয়ায় Sinric সাময়িক বন্ধ আছে</div>':'')
 +`<p style="padding:10px 0">মোট চালু হয়েছে: ${bn(j.boots)} বার<br>শেষ কারণগুলো (নতুন আগে):<br>${j.h.filter(x=>x!=255).map((x,i)=>bn(i+1)+'. '+(RS[x]||x)).join('<br>')}</p><p class="mu" style="font-size:12px;word-break:break-all">${esc(j.info)}</p><p style="padding-top:8px"><b>রিস্টার্ট লগ</b> <span class="mu">r=কারণ w=ইচ্ছাকৃত(১ কম-হিপ ২ ফ্যাক্টরি ৩ ওয়েব ৪ দৈনিক) x=exception pc=ঠিকানা up=আগের চলার সেকেন্ড h=সর্বনিম্ন ফ্রি হিপ b=সর্বনিম্ন বড় ব্লক st=শেষ ধাপ slow=ধীরতম ধাপ/ms ap=AP পুনঃচালু</span></p>${(j.log||[]).slice().reverse().map(l=>'<p class="mu" style="font-size:12px;word-break:break-all">'+esc(l)+'</p>').join('')||'<p class="mu">এখনো কোনো রেকর্ড নেই</p>'}<p class="mu" style="font-size:12px">AP পাহারাদার পুনঃচালু করেছে: ${bn(j.apfix)} বার</p>`}
async function dgSave(){if(await act('diag',{bb:$('#bb').value,bm:$('#bm').value,so:$('#so').value}))loadDiag()}
/* ---------- টিভি / ডিভাইস রিমোট ---------- */
const RCN=['⏻ পাওয়ার','🔇 মিউট','ভল +','ভল −','CH +','CH −','সোর্স','মেনু','হোম','ব্যাক','এক্সিট','▲','▼','◀','▶','OK','ইনফো','গাইড','টুলস','০','১','২','৩','৪','৫','৬','৭','৮','৯','▶ প্লে','⏸ পজ','⏹ স্টপ','⏪','⏩','লাল','সবুজ','হলুদ','নীল','YouTube','Netflix','স্লিপ','সাব','আগের CH','রেশিও','সার্ভিস'];
const RCL=[[0,1,6,18],[2,4,7,8],[3,5,16,17],[-1,11,-1,9],[13,15,14,10],[-1,12,-1,42],[20,21,22,41],[23,24,25,43],[26,27,28,40],[-1,19,-1,44],[32,29,33,31],[30,34,35,36],[37,38,39,-1]];
const RCP_N=['Samsung','LG','Sony','China জেনারেল','রিমোট ২','রিমোট ৩'];
const RCPROTO=['NEC','SAMSUNG','SONY','LG','RC5','RC6','JVC','PANASONIC','SHARP','SANYO','NIKAI','SYMPHONY','DISH','WHYNTER'];
async function rcDraw(){
 $('#rcpf').innerHTML=RCP_N.map((n,i)=>`<button class="btn ${i==RCP?'p2':''}" onclick="rcPick(${i})">${n}</button>`).join('')+(RCP>=3?`<button class="btn ${rcEdit?'p2':''}" onclick="rcEdit=!rcEdit;rcDraw()">🎓 রিমোট শেখান</button>`:'');
 if(RCP>=3){const j=await api('rc?p='+RCP);RCC=j&&j.ok?j.c:null}else RCC=null;
 $('#rcg').innerHTML=RCL.map(r=>`<div class="rcg">${r.map(b=>b<0?'<div></div>':`<button class="btn rb ${rcEdit&&RCP>=3?'e':''} ${RCC&&RCC[b]?'h':''} ${rcW==b?'w':''}" onclick="rcTap(${b})">${RCN[b]}</button>`).join('')}</div>`).join('');
 $('#rce').innerHTML=rcEdit&&RCP>=3?'<div class="row"><button class="btn p2" onclick="rcEnd()">✓ সেভ</button><button class="btn" style="color:var(--bad)" onclick="rcDel()">🗑 সব ডিলিট</button></div>':''}
function rcPick(i){RCP=i;rcEdit=0;rcT++;rcW=-1;rcDraw()}
async function rcTap(b){
 if(rcEdit&&RCP>=3){rcLearn(b);return}
 vib();await act('rc/send',{p:RCP,b},RCN[b]+' পাঠানো হয়েছে')}
function rcAll(){act('rc/powerall',{},'সব টিভিতে পাওয়ার পাঠানো হয়েছে')}
function rcEditor(b){const c=RCC&&RCC[b];
 $('#rce').innerHTML=`<div class="gl list" style="margin-top:10px"><div class="row"><b>${RCN[b]}</b><span class="mu">${c?esc(c.p)+' · 0x'+esc(c.d)+' · '+bn(c.b)+' বিট':'কোড নেই'}</span></div>
<div class="row"><button class="btn p2" onclick="rcScan(${b})">অরিজিনাল রিমোট থেকে শিখুন</button><button class="btn" style="color:var(--bad)" onclick="rcClr(${b})">মুছুন</button></div>
<div class="row"><select id="rcpr">${RCPROTO.map(x=>`<option ${c&&c.p==x?'selected':''}>${x}</option>`).join('')}</select><input id="rcd" placeholder="Hex" maxlength="18" value="${c?esc(c.d):''}"><input id="rcb" type="number" min="1" max="64" placeholder="বিট" value="${c?c.b:''}"></div>
<div class="row"><button class="btn p2" onclick="rcSave(${b})">সেভ</button><span id="rcm" class="mu"></span></div></div>`;$('#rce').scrollIntoView()}
async function rcScan(b){const a=await api('ir');if(!a||!a.ok)return;if(!await act('ir/scan',{},'অরিজিনাল রিমোটের বাটন চাপুন'))return;
 $('#rcm').textContent='⏳ রিমোটের বাটন চাপুন…';
 for(let k=0;k<50&&rcEdit;k++){await sleep(500);const j=await api('ir');
  if(j&&j.n!=a.n){if(![...$('#rcpr').options].some(o=>o.text==j.sp)&&j.sp!='ANY')$('#rcpr').add(new Option(j.sp));
   if(j.sp!='ANY')$('#rcpr').value=j.sp;$('#rcd').value=j.sv.toUpperCase();$('#rcb').value=j.sb;
   $('#rcm').textContent=j.sp=='ANY'?'অচেনা প্রোটোকল — পাঠাতে প্রোটোকল নিজে বাছুন':'কোড পাওয়া গেছে — সেভ চাপুন';return}}
 $('#rcm').textContent='কোনো সংকেত আসেনি'}
async function rcSave(b){if(await act('rc/set',{p:RCP,b,pr:$('#rcpr').value,d:$('#rcd').value,bits:$('#rcb').value||0},'সেভ হয়েছে')){await rcDraw();rcEditor(b)}}
async function rcClr(b){if(await act('rc/set',{p:RCP,b,clr:1},'মুছে ফেলা হয়েছে')){await rcDraw();rcEditor(b)}}
/* ---------- ফার্মওয়্যার আপডেট ---------- */
function otaGo(){const f=$('#otaf').files[0];if(!f){toast('.bin ফাইল বাছুন');return}
 if(!confirm('ফার্মওয়্যার আপডেট হবে। এই সময় বিদ্যুৎ বন্ধ করবেন না। চালিয়ে যাবেন?'))return;
 otaBusy=1;const x=new XMLHttpRequest(),fd=new FormData();fd.append('firmware',f,f.name);x.open('POST','/api/update');
 x.upload.onprogress=e=>{if(e.lengthComputable){const p=Math.round(e.loaded*100/e.total);$('#otab').style.width=p+'%';$('#otam').textContent='আপলোড হচ্ছে '+bn(p)+'%'}};
 x.onload=()=>{otaBusy=0;let ok=false;try{ok=JSON.parse(x.responseText).ok}catch(e){}
  $('#otam').textContent=ok?'✓ আপডেট সফল — ডিভাইস রিস্টার্ট হচ্ছে, ২০ সেকেন্ড পরে পেজ রিলোড হবে':'✗ আপডেট ব্যর্থ (লগইন শেষ হয়েছে? ফাইল ঠিক আছে?) — পুরোনো ফার্মওয়্যারই চলছে';
  if(ok)setTimeout(()=>location.reload(),20000)};
 x.onerror=()=>{otaBusy=0;$('#otam').textContent='সংযোগ কেটে গেছে — কিছুক্ষণ পর ডিভাইস চালু আছে কি দেখুন'};x.send(fd)}
async function lockNow(){try{await fetch('/api/logout',{method:'POST'})}catch(e){}toast('সেটিং আবার লক হয়েছে');go(0)}

/* ---------- লগইন ও লুপ ---------- */
async function doLogin(){try{const r=await fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({p:$('#lp').value})});const j=await r.json().catch(()=>({}));
 if(j.ok){unlockDone(true)}else $('#le').textContent=j.err=='locked'?'অনেকবার ভুল হয়েছে — ১ মিনিট পর চেষ্টা করুন':'পাসওয়ার্ড ভুল'}catch(e){$('#le').textContent='ডিভাইসের সাথে সংযোগ নেই'}}
// ড্যাশবোর্ড পেজ রিফ্রেশ ছাড়াই ২৫০ms-এ হালনাগাদ হয় (পেজ লুকানো থাকলে থামে)
let lt=0;
async function loop(t){
 if(!running||t!==lt)return;
 if(!document.hidden&&!otaBusy){try{
  const j=await api('live');if(j&&j.ok){fails=0;applyLive(j)}else if(++fails>=3)$('#clk').textContent='⚠ ডিভাইসের সাথে সংযোগ নেই — আবার চেষ্টা হচ্ছে…';
  if(tab==2&&slowN%2==0)await loadIr();
  if(tab==3)await loadBtn();
  if(tab>0&&slowN%8==0)await refresh();
  if(tab==5&&slowN%16==5)await loadLog();
  slowN++}catch(e){}}
 setTimeout(()=>loop(t),FAST)}
function start(){running=true;slowN=0;lt++;loop(lt)}
build();loadHome().then(start);
</script></body></html>)HSH";

/* ===================== IR ট্রান্সমিটার ও টিভি/ডিভাইস রিমোট ===================== */
IRsend *irTx = nullptr;
void irTxApply() {
  if (irTx) { delete irTx; irTx = nullptr; }
  if (ex.irTxPin == 255) return;
  if (ex.irTxPin == 1 || ex.irTxPin == 3) Serial.end();      // TX/RX পিন UART থেকে ছেড়ে দেওয়া
  irTx = new IRsend(ex.irTxPin); irTx->begin();
}
#define RC_NB      45        // বাটনের সংখ্যা (ওয়েব পেজের তালিকার সাথে একই ক্রম)
#define RC_CUSTOM  3         // নিজের শেখানো ৩টি প্রোফাইল (প্রোফাইল ৩,৪,৫)
static uint8_t rcProto[RC_CUSTOM][RC_NB], rcBits[RC_CUSTOM][RC_NB]; static uint64_t rcVal[RC_CUSTOM][RC_NB];
void rcLoad() {
  memset(rcProto, 255, sizeof(rcProto)); memset(rcBits, 0, sizeof(rcBits)); memset(rcVal, 0, sizeof(rcVal));
  File f = LittleFS.open("/rc.bin", "r");
  if (!f) return;
  if (f.size() == (int)(sizeof(rcProto) + sizeof(rcBits) + sizeof(rcVal))) {
    f.read((uint8_t *)rcProto, sizeof(rcProto)); f.read((uint8_t *)rcBits, sizeof(rcBits)); f.read((uint8_t *)rcVal, sizeof(rcVal));
  }
  f.close();
}
static void rcSave() {
  File f = LittleFS.open("/rc.bin", "w");
  if (!f) return;
  f.write((uint8_t *)rcProto, sizeof(rcProto)); f.write((uint8_t *)rcBits, sizeof(rcBits)); f.write((uint8_t *)rcVal, sizeof(rcVal)); f.close();
}
// বাটন ক্রম: 0 পাওয়ার 1 মিউট 2 ভল+ 3 ভল− 4 চ্যানেল+ 5 চ্যানেল− 6 সোর্স 7 মেনু 8 হোম 9 ব্যাক 10 এক্সিট 11 ↑ 12 ↓ 13 ← 14 → 15 OK 16 ইনফো 17 গাইড 18 টুলস
//  19..28 = ০..৯ | 29 প্লে 30 পজ 31 স্টপ 32 রিওয়াইন্ড 33 ফরওয়ার্ড 34 লাল 35 সবুজ 36 হলুদ 37 নীল 38 YouTube 39 Netflix 40 স্লিপ 41 সাবটাইটেল 42 আগের চ্যানেল 43 রেশিও 44 সার্ভিস(ম্যাক্রো)
// ব্র্যান্ডের কোড সাধারণ প্রচলিত তালিকা থেকে; মডেলভেদে কিছু বাটন না-ও চলতে পারে — তখন "কাস্টম" প্রোফাইলে অরিজিনাল রিমোট থেকে শিখিয়ে নিন
static const uint32_t RC_SAMSUNG[RC_NB] PROGMEM = {
  0xE0E040BF,0xE0E0F00F,0xE0E0E01F,0xE0E0D02F,0xE0E048B7,0xE0E008F7,0xE0E0807F,0xE0E058A7,0xE0E09E61,0xE0E01AE5,0xE0E0B44B,0xE0E006F9,0xE0E08679,0xE0E0A659,0xE0E046B9,0xE0E016E9,0xE0E0F807,0xE0E0F20D,0xE0E0D22D,
  0xE0E08877,0xE0E020DF,0xE0E0A05F,0xE0E0609F,0xE0E010EF,0xE0E0906F,0xE0E050AF,0xE0E030CF,0xE0E0B04F,0xE0E0708F,
  0xE0E0E21D,0xE0E052AD,0xE0E0629D,0xE0E0A25D,0xE0E012ED,0xE0E036C9,0xE0E028D7,0xE0E0A857,0xE0E06897,0,0,0xE0E0C03F,0xE0E0A45B,0xE0E0C837,0xE0E07C83,0 };
static const uint32_t RC_LG[RC_NB] PROGMEM = {
  0x20DF10EF,0x20DF906F,0x20DF40BF,0x20DFC03F,0x20DF00FF,0x20DF807F,0x20DFD02F,0x20DFC23D,0x20DF3EC1,0x20DF14EB,0x20DFDA25,0x20DF02FD,0x20DF827D,0x20DFE01F,0x20DF609F,0x20DF22DD,0x20DF55AA,0x20DF9B64,0x20DFA25D,
  0x20DF08F7,0x20DF8877,0x20DF48B7,0x20DFC837,0x20DF28D7,0x20DFA857,0x20DF6897,0x20DFE817,0x20DF18E7,0x20DF9867,
  0x20DF0DF2,0x20DF5DA2,0x20DF8D72,0x20DFF10E,0x20DF718E,0x20DF4EB1,0x20DF8E71,0x20DFC639,0x20DF8679,0,0,0,0x20DF9C63,0,0,0 };
static const uint32_t RC_SONY[RC_NB] PROGMEM = {
  0xA90,0x290,0x490,0xC90,0x090,0x890,0xA50,0x070,0x070,0xC70,0xC70,0x2F0,0xAF0,0x2D0,0xCD0,0xA70,0x5D0,0,0,
  0x910,0x010,0x810,0x410,0xC10,0x210,0xA10,0x610,0xE10,0x110,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
// প্রোফাইল 0 Samsung, 1 LG, 2 Sony, 3-5 কাস্টম
static bool rcLookup(uint8_t prof, uint8_t b, decode_type_t &t, uint64_t &v, uint16_t &bits, uint16_t &rep) {
  if (b >= RC_NB) return false;
  rep = 0;
  if (prof < 3) {
    const uint32_t *tb = prof == 0 ? RC_SAMSUNG : (prof == 1 ? RC_LG : RC_SONY);
    v = pgm_read_dword(&tb[b]);
    t = prof == 0 ? SAMSUNG : (prof == 1 ? NEC : SONY); bits = prof == 2 ? 12 : 32; if (prof == 2) rep = 2;
    return v != 0;
  }
  if (prof >= 3 + RC_CUSTOM) return false;
  uint8_t k = prof - 3;
  if (rcProto[k][b] == 255 || !rcVal[k][b]) return false;
  t = (decode_type_t)rcProto[k][b]; v = rcVal[k][b]; bits = rcBits[k][b]; if (t == SONY) rep = 2;
  return true;
}
bool rcSend(uint8_t prof, uint8_t b) {
  decode_type_t t; uint64_t v; uint16_t bits, rep;
  if (!irTx || !rcLookup(prof, b, t, v, bits, rep)) return false;
  irrecv.disableIRIn(); ESP.wdtFeed();
  pinMode(ex.irTxPin, OUTPUT);
  bool ok = irTx->send(t, v, bits, rep);
  if (ex.irTxPin == 16) pinMode(16, INPUT);
  irrecv.enableIRIn(); ledEvent(1, 50, 50);
  return ok;
}
bool rcService(uint8_t prof) {                      // সার্ভিস মোড ম্যাক্রো (পুরোনো Samsung: Info → Menu → Mute → Power)
  static const uint8_t seq[4] = {16, 7, 1, 0};
  bool ok = true;
  for (uint8_t i = 0; i < 4; i++) { ok = rcSend(prof, seq[i]) && ok; delay(650); }
  return ok;
}

/* ===================== LED "মস্তিষ্ক" (একটি LED-তে সব খবর) ===================== */
// ঘটনা (সারিতে জমা হয়, একটির পর একটি দেখায়):
//   লাইট N চালু = N বার লম্বা | লাইট N বন্ধ = N বার ছোট | সব চালু = ১ বার খুব লম্বা | সব বন্ধ = ২ বার লম্বা
//   রিমোট সফল = ২ বার খুব দ্রুত | অচেনা রিমোট = ১ বার মাঝারি | রিমোট সেভ = ৬ বার দ্রুত
//   ফোন AP-তে যুক্ত = ৪ বার খুব ছোট | রাউটার হারালো = ৫ বার দ্রুত | ভুল PIN = ৮ বার ঝিকমিক | find = ৩০ বার
// অবস্থা (ঘটনা না থাকলে): ১ সে জ্বলে ১ সে নেভে = রাউটার সেট নেই | ২ = রাউটার নেই | ৩ = ইন্টারনেট নেই
//   ৪ = Blynk নেই | ৫ = Sinric নেই | অবিরাম দ্রুত = AP সমস্যা/স্ক্যান | এক ঝলক = সব ঠিক
#define LQ 8
static uint8_t qN[LQ], qHead = 0, qLen = 0; static uint16_t qOn[LQ], qOff[LQ];
static uint8_t ledLeft = 0; static uint16_t ledOnMs = 0, ledOffMs = 0, ledGapMs = 0;
static bool ledLit = false, ledEv = false; static uint32_t ledNext = 0;
static uint8_t seenMask = 0, seenClients = 0; static bool seenUp = false;
static void ledSet(bool on) {
  ledLit = on;
  if (ex.irTxPin == 16) { if (on) { pinMode(16, OUTPUT); digitalWrite(16, LOW); } else pinMode(16, INPUT); return; }
  if (cfg.ledPin != 255) digitalWrite(cfg.ledPin, (on == (bool)cfg.ledActiveHigh) ? HIGH : LOW);
}
void ledRelease() { if (cfg.ledPin == 16) pinMode(16, INPUT); }
void ledInit() {
  seenMask = stateMask();
  if (cfg.ledPin == 255) return;
  pinMode(cfg.ledPin, OUTPUT); ledSet(false);
}
void ledEvent(uint8_t count, uint16_t onMs, uint16_t offMs) {
  if (!ex.ledEvents) return;
  if (qLen == LQ) { qHead = (qHead + 1) % LQ; qLen--; }   // সারি ভরা হলে সবচেয়ে পুরোনোটি বাদ
  uint8_t t = (qHead + qLen) % LQ; qN[t] = count; qOn[t] = onMs; qOff[t] = offMs; qLen++;
}
static void ledWatch() {                                  // যেখান থেকেই বদল হোক, LED টের পায়
  uint8_t m = stateMask(), d = m ^ seenMask;
  if (d) {
    seenMask = m;
    if ((d & (d - 1)) == 0) {
      uint8_t i = 0; while (!(d & (1 << i))) i++;
      if (m & d) ledEvent(i + 1, 300, 200); else ledEvent(i + 1, 60, 200);
    } else if (allLightsOn()) ledEvent(1, 1800, 300);
    else ledEvent(2, 600, 250);
  }
  uint8_t c = WiFi.softAPgetStationNum();
  if (c > seenClients) ledEvent(4, 30, 90);
  seenClients = c;
  if (seenUp && !wasStaUp) ledEvent(5, 80, 80);
  seenUp = wasStaUp;
}
void ledLoop() {
  uint32_t now = millis();
  static uint32_t watchAt = 0;
  if (now - watchAt >= 100) { watchAt = now; ledWatch(); }
  if (!ledEv && qLen) {                                   // ঘটনা অবস্থা-সংকেতকে থামিয়ে আগে দেখায়
    ledLeft = qN[qHead]; ledOnMs = qOn[qHead]; ledOffMs = qOff[qHead]; ledGapMs = 100;
    qHead = (qHead + 1) % LQ; qLen--; ledEv = true; ledSet(false); ledNext = now + 450;
    return;
  }
  if ((int32_t)(now - ledNext) < 0) return;
  if (ledLit) {
    ledSet(false); if (ledLeft) ledLeft--;
    ledNext = now + (ledLeft ? ledOffMs : ledGapMs);
    if (!ledLeft) ledEv = false;
    return;
  }
  if (!ledLeft) {
    uint8_t n = 1; uint16_t on = 250, off = 250, gap = 1500;
    if (!apActive || irLearnSlot >= 0 || irScanUntil) { if ((int32_t)(irScanUntil - now) <= 0) irScanUntil = 0; on = off = gap = 80; }
    else if (!cfg.wifiSsid[0]) { on = off = gap = 1000; }
    else if (!wasStaUp) n = 2;
    else if (!internetOK) n = 3;
    else if (blynkConfigured() && ex.blynkOn && !blynkUp) n = 4;
    else if (sinricConfigured() && ex.sinricOn && !safeMode && !sinricUp) n = 5;
    else if (cfg.ledSolid) { ledSet(true); ledLit = false; ledNext = now + 200; return; }
    else { on = 40; gap = 3000; }
    ledLeft = n; ledOnMs = on; ledOffMs = off; ledGapMs = gap;
  }
  ledSet(true); ledNext = now + ledOnMs;
}

/* ===================== ১৭. ওয়েব সার্ভার: লগইন, সেশন ও সহায়ক ফাংশন ===================== */
struct WebSession { char tok[17]; uint32_t last; bool used; };   // (নাম 'Session' BearSSL-এর সঙ্গে সংঘাত করে)
WebSession sess[3];
uint8_t loginFails = 0; uint32_t loginLockUntil = 0;

String jsonEsc(const char *s) {                          // JSON স্ট্রিং-এর জন্য নিরাপদ করা
  String o; o.reserve(strlen(s) + 4);
  for (; *s; s++) { char c = *s; if (c == '"' || c == '\\') { o += '\\'; o += c; } else if ((uint8_t)c < 0x20) o += ' '; else o += c; }
  return o;
}
void sendJson(const String &s) { server.sendHeader("Cache-Control", "no-store"); server.send(200, "application/json", s); }
void sendOk() { sendJson(F("{\"ok\":1}")); }
#define G(h) ([]() { if (guard()) h(); })     // লগইন-সুরক্ষিত রুট
bool guard();
void sendErr(int code, const char *e) {
  String s = F("{\"ok\":0,\"err\":\""); s += e; s += F("\"}");
  server.sendHeader("Cache-Control", "no-store"); server.send(code, "application/json", s);
}
bool authCheck(bool touch) {                                          // কুকির টোকেন যাচাই + নিষ্ক্রিয়তার সময়সীমা
  if (!server.hasHeader("Cookie")) return false;
  String c = server.header("Cookie"); int p = c.indexOf("HSH="); if (p < 0) return false;
  String tok = c.substring(p + 4, p + 20); if (tok.length() != 16) return false;
  uint32_t now = millis();
  for (auto &s : sess) if (s.used && now - s.last < SESSION_TIMEOUT_MS && tok.equals(s.tok)) { if (touch) s.last = now; return true; }
  return false;
}
bool authOk() { return authCheck(true); }
bool authPeek() { return authCheck(false); }
// লগইন (কুকি-সেশন) থাকতে হবে
bool guard() {
  if (!authOk()) { sendErr(401, "auth"); return false; }
  return true;
}
long argL(const char *n, long def = -1) { return server.hasArg(n) ? server.arg(n).toInt() : def; }

// অ্যাডমিন পাসওয়ার্ড যাচাই + ভুল চেষ্টা সীমা (৫ বার ভুলে ৬০ সেকেন্ড লক): 0 = ঠিক, 1 = ভুল, 2 = লক
uint8_t pwVerify(const char *pw) {
  uint32_t now = millis();
  if (loginLockUntil) { if ((int32_t)(loginLockUntil - now) > 0) return 2; loginLockUntil = 0; }
  if (checkAdminPassword(pw)) { loginFails = 0; return 0; }
  ledEvent(8, 40, 40);
  if (++loginFails >= 5) { loginFails = 0; loginLockUntil = (now + 60000UL) | 1UL; }
  return 1;
}
void hLogin() {
  uint32_t now = millis();
  uint8_t v = server.hasArg("p") ? pwVerify(server.arg("p").c_str()) : 1;
  if (v) { sendErr(v == 2 ? 429 : 401, v == 2 ? "locked" : "bad_pw"); return; }
  WebSession *s = &sess[0];
  for (auto &x : sess) { if (!x.used) { s = &x; break; } if (x.last < s->last) s = &x; }
  static const char hx[] = "0123456789abcdef";
  for (uint8_t i = 0; i < 16; i++) s->tok[i] = hx[hwRandom() & 15];
  s->tok[16] = 0; s->used = true; s->last = now;
  String ck = F("HSH="); ck += s->tok; ck += F("; Path=/; HttpOnly; SameSite=Strict");
  server.sendHeader("Set-Cookie", ck);
  sendOk();
}
void hLogout() {
  if (server.hasHeader("Cookie")) {
    String c = server.header("Cookie"); int p = c.indexOf("HSH=");
    if (p >= 0) { String tok = c.substring(p + 4, p + 20); for (auto &s : sess) if (s.used && tok.equals(s.tok)) s.used = false; }
  }
  server.sendHeader("Set-Cookie", "HSH=; Path=/; Max-Age=0");
  sendOk();
}

/* ===================== ১৯. API: অবস্থা, লাইট, মাস্টার, লগ ===================== */
void hState() {
  uint32_t now = millis(); uint8_t on = 0;
  String s; s.reserve(1200);
  s = F("{\"ok\":1,\"fw\":\""); s += FW_VERSION; s += F("\",\"l\":[");
  for (uint8_t i = 0; i < lightN; i++) { if (i) s += ','; s += lightOn[i] ? '1' : '0'; if (lightOn[i]) on++; }
  s += F("],\"on\":"); s += on; s += F(",\"off\":"); s += (lightN - on);
  s += F(",\"sta\":{\"up\":"); s += wasStaUp ? 1 : 0;
  s += F(",\"ssid\":\""); s += jsonEsc(wasStaUp ? WiFi.SSID().c_str() : cfg.wifiSsid);
  s += F("\",\"rssi\":"); s += wasStaUp ? WiFi.RSSI() : 0;
  s += F(",\"ip\":\""); s += wasStaUp ? WiFi.localIP().toString() : String("");
  s += F("\"},\"ap\":{\"on\":"); s += apActive ? 1 : 0; s += F(",\"cl\":"); s += WiFi.softAPgetStationNum(); s += F(",\"ssid\":\""); s += jsonEsc(cfg.apSsid);
  s += F("\"},\"net\":"); s += internetOK ? 1 : 0;
  s += F(",\"sr\":{\"c\":"); s += sinricConfigured() ? 1 : 0; s += F(",\"u\":"); s += sinricUp ? 1 : 0; s += F(",\"st\":"); s += sinricSt;
  s += F("},\"bl\":{\"c\":"); s += blynkConfigured() ? 1 : 0; s += F(",\"u\":"); s += blynkUp ? 1 : 0; s += F(",\"st\":"); s += blynkSt; s += F(",\"f\":"); s += blynkFails;
  s += F("},\"esp\":{\"heap\":"); s += ESP.getFreeHeap(); s += F(",\"blk\":"); s += ESP.getMaxFreeBlockSize();
  s += F(",\"frag\":"); s += ESP.getHeapFragmentation(); s += F(",\"mhz\":"); s += ESP.getCpuFreqMHz();
  s += F(",\"chip\":\""); s += String(ESP.getChipId(), HEX);
  s += F("\"},\"up\":"); s += upSecs();
  s += F(",\"t\":"); s += timeValid() ? (uint32_t)time(nullptr) : 0;
  s += F(",\"tz\":"); s += cfg.tzMin;
  s += F(",\"fs\":"); s += fsOK ? 1 : 0; s += F(",\"sf\":"); s += cfgSaveFailed ? 1 : 0;
  s += F(",\"dap\":"); s += (cfg.flags & F_AP_DEFAULT) ? 1 : 0;
  s += F(",\"rr\":\""); s += jsonEsc(ESP.getResetReason().c_str()); s += F("\"");
  s += F(",\"tm\":[");
  for (uint8_t i = 0; i < lightN; i++) { if (i) s += ','; int32_t d = (int32_t)(tmrEnd[i] - now); s += (tmrActive[i] && d > 0) ? (uint32_t)((d + 999) / 1000) : 0; }
  s += F("],\"ta\":[");
  for (uint8_t i = 0; i < lightN; i++) { if (i) s += ','; s += tmrAct[i] ? 1 : 0; }
  { int32_t d = (int32_t)(allOffEnd - now); s += F("],\"ao\":"); s += (allOffActive && d > 0) ? (uint32_t)((d + 999) / 1000) : 0; }
  s += '}';
  sendJson(s);
}

// অতি-হালকা লাইভ আপডেট (ড্যাশবোর্ড প্রতি ২৫০ms-এ চায়): লাইটের অবস্থা + সংযোগ অবস্থা-কোড
void hLive() {
  bool au = authPeek();                                  // সেশনের সময় বাড়ায় না
  String s; s.reserve(320);
  s = F("{\"ok\":1,\"n\":"); s += lightN; s += F(",\"v\":"); s += homeVer; s += F(",\"l\":[");
  for (uint8_t i = 0; i < lightN; i++) { if (i) s += ','; s += lightOn[i] ? '1' : '0'; }
  s += F("],\"w\":"); s += wifiPhase;
  if (au) { s += F(",\"wr\":"); s += lastDiscReason; s += F(",\"rssi\":"); s += wasStaUp ? WiFi.RSSI() : 0;
            s += F(",\"ip\":\""); s += wasStaUp ? WiFi.localIP().toString() : String(""); s += '"'; }
  s += F(",\"net\":"); s += internetOK ? 1 : 0; s += F(",\"sr\":"); s += sinricSt; s += F(",\"bl\":"); s += blynkSt;
  s += F(",\"ap\":"); s += apActive ? 1 : 0; s += F(",\"up\":"); s += upSecs();
  s += F(",\"t\":"); s += timeValid() ? (uint32_t)time(nullptr) : 0; s += '}';
  sendJson(s);
}
void hLightResp() {                                      // লাইট/মাস্টার চাপার পর ছোট উত্তর (সেটিং-তথ্য নেই)
  String s = F("{\"ok\":1,\"sta\":1,\"l\":[");
  for (uint8_t i = 0; i < lightN; i++) { if (i) s += ','; s += lightOn[i] ? '1' : '0'; }
  s += F("]}");
  sendJson(s);
}
void hLight() {
  long i = argL("i"), v = argL("s");
  if (i < 1 || i > lightN || v < 0 || v > 2) { sendErr(400, "bad"); return; }
  setLight(i - 1, v == 2 ? !lightOn[i - 1] : v == 1, SRC_WEB);
  hLightResp();
}
void hMaster() {
  long v = argL("s");
  if (v < 0 || v > 2) { sendErr(400, "bad"); return; }
  if (v == 2) masterToggle(SRC_WEB); else setAll(v == 1, SRC_WEB);
  hLightResp();
}
void hLog() {                                            // নতুন আগে; ছোট ছোট খণ্ডে পাঠানো (RAM বাঁচাতে)
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", "");
  server.sendContent(F("{\"ok\":1,\"e\":["));
  for (uint8_t n = 0; n < logCount; n++) {
    LogEntry &e = logBuf[(logHead + LOG_SIZE - 1 - n) % LOG_SIZE];
    String s; s.reserve(70);
    if (n) s += ',';
    s += F("{\"t\":"); s += e.epoch; s += F(",\"u\":"); s += e.up; s += F(",\"k\":"); s += e.kind;
    s += F(",\"i\":"); s += e.idx; s += F(",\"s\":"); s += e.state; s += F(",\"c\":"); s += e.src; s += '}';
    server.sendContent(s);
  }
  server.sendContent(F("]}")); server.sendContent("");
}

/* ===================== ১৯. API: সেটিংস, Wi-Fi, পাসওয়ার্ড ===================== */
void hCfgGet() {
  String s = F("{\"ok\":1,\"sm\":"); s += cfg.startupMode; s += F(",\"pm\":"); s += cfg.powerMode;
  s += F(",\"ar\":"); s += cfg.autoReconnect; s += F(",\"tz\":"); s += cfg.tzMin;
  s += F(",\"apss\":\""); s += jsonEsc(cfg.apSsid); s += F("\",\"host\":\""); s += MDNS_HOSTNAME; s += F("\"}");
  sendJson(s);
}
void hCfgSet() {
  if (!guard()) return;
  long sm = argL("sm", cfg.startupMode), pm = argL("pm", cfg.powerMode), ar = argL("ar", cfg.autoReconnect), tz = argL("tz", cfg.tzMin);
  if (sm < 0 || sm > 2 || pm < 0 || pm > 2 || ar < 0 || ar > 1 || tz < -720 || tz > 840) { sendErr(400, "bad"); return; }
  cfg.startupMode = sm; cfg.powerMode = pm; cfg.autoReconnect = ar; nextTry = millis(); cfg.tzMin = tz;
  lastMinuteKey = -1; cfgSaveNow(); sendOk();
}
void hScan() {
  if (!guard()) return;
  if (server.hasArg("new")) { retryScan = false; if (staTrying) staStop(); webScanUntil = (millis() + 20000) | 1UL; WiFi.scanDelete(); WiFi.scanNetworks(true); sendJson(F("{\"ok\":1,\"scan\":0}")); return; }
  int n = WiFi.scanComplete();
  if (n < 0) { if (n == WIFI_SCAN_FAILED) WiFi.scanNetworks(true); sendJson(F("{\"ok\":1,\"scan\":0}")); return; }
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", "");
  server.sendContent(F("{\"ok\":1,\"scan\":1,\"n\":["));
  for (int i = 0; i < n && i < 20; i++) {
    String s; if (i) s += ',';
    s += F("{\"s\":\""); s += jsonEsc(WiFi.SSID(i).c_str()); s += F("\",\"r\":"); s += WiFi.RSSI(i); s += F(",\"e\":"); s += (WiFi.encryptionType(i) != ENC_TYPE_NONE) ? 1 : 0; s += '}';
    server.sendContent(s);
  }
  server.sendContent(F("]}")); server.sendContent("");
  WiFi.scanDelete();
}
void hWifiSave() {
  if (!guard()) return;
  String ssid = server.arg("ssid"), pass = server.arg("pass");
  if (ssid.length() < 1 || ssid.length() > 32 || (pass.length() && (pass.length() < 8 || pass.length() > 63))) { sendErr(400, "bad"); return; }
  strlcpy(cfg.wifiSsid, ssid.c_str(), sizeof(cfg.wifiSsid)); strlcpy(cfg.wifiPass, pass.c_str(), sizeof(cfg.wifiPass));
  cfgSaveNow(); sendOk();                               // আগে সাড়া, তারপর সংযোগের চেষ্টা (চ্যানেল বদলে সংযোগ কাটলেও সাড়া হারায় না)
  wifiPhase = 1; staConnectNow();
}
void hWifiForget() {
  if (!guard()) return;
  cfg.wifiSsid[0] = 0; cfg.wifiPass[0] = 0; cfgSaveNow();
  retryScan = false; staStop(); wifiPhase = 0; sendOk();   // AP আগের মতোই চালু থাকে
}
void hPassword() {
  String kind = server.arg("k"), old = server.arg("o"), nw = server.arg("n");
  uint8_t v = pwVerify(old.c_str());
  if (v) { sendErr(v == 2 ? 429 : 403, v == 2 ? "locked" : "bad_old"); return; }
  if (nw.length() > 32) { sendErr(400, "short"); return; }
  if (kind == "admin") {                                // অ্যাডমিন: কমপক্ষে ৪ অক্ষর (শুধু সংখ্যাও চলবে)
    if (nw.length() < 4) { sendErr(400, "short"); return; }
    setAdminPassword(nw.c_str()); cfg.flags &= ~F_ADMIN_DEFAULT;
  } else if (kind == "ap") {                            // AP: WPA2 নিয়মে কমপক্ষে ৮ অক্ষর
    if (nw.length() < 8) { sendErr(400, "short_ap"); return; }
    strlcpy(cfg.apPass, nw.c_str(), sizeof(cfg.apPass)); cfg.flags &= ~F_AP_DEFAULT;
    apRestartAt = (millis() + 800) | 1UL;            // আগে সাড়া পাঠিয়ে তারপর AP নতুন করে চালু
  } else { sendErr(400, "bad"); return; }
  cfgSaveNow(); sendOk();
}
void hReboot() { if (!guard()) return; restartPending = true; restartAt = millis() + 600; sendOk(); }
void hFactory() {
  uint8_t v = pwVerify(server.arg("p").c_str());
  if (v) { sendErr(v == 2 ? 429 : 403, v == 2 ? "locked" : "bad_pw"); return; }
  sendOk(); delay(200); factoryReset();
}

/* ===================== ১৯. API: IR রিমোট, বাটন ক্যালিব্রেশন, অটোমেশন ===================== */
void hIrGet() {
  String s; s.reserve(1900);
  s = F("{\"ok\":1,\"lr\":"); s += irLearnSlot; s += F(",\"lt\":"); s += (irLearnSlot >= 0) ? (uint32_t)((irLearnUntil - millis()) / 1000) : 0;
  s += F(",\"rs\":"); s += irLearnRes; s += F(",\"lp\":\""); s += irLastProto; s += F("\",\"lv\":\""); s += irLastVal; s += F("\",\"lb\":"); s += irLastBits;
  s += F(",\"pl\":"); s += digitalRead(IR_PIN); s += F(",\"ec\":"); s += irEdgeCnt; s += F(",\"nd\":"); s += irNoDecode;
  s += F(",\"ea\":"); if (irLastEdgeAt) s += (uint32_t)((millis() - irLastEdgeAt) / 1000); else s += F("-1");
  s += F(",\"sl\":"); s += (irLowSince && millis() - irLowSince > 3000) ? 1 : 0;
  s += F(",\"n\":"); s += scCount; s += F(",\"sp\":\""); s += scProto; s += F("\",\"sv\":\""); s += scVal; s += F("\",\"sb\":"); s += scBits;
  s += F(",\"s\":[");
  for (uint8_t i = 0; i < IR_ALL; i++) {
    if (i) s += ',';
    IrSlot &q = IR_AT(i);
    if (q.valid) { s += F("{\"p\":\""); s += irProtoName(q.proto); s += F("\",\"d\":\""); s += uint64ToString(q.value, 16); s += F("\",\"b\":"); s += q.bits; s += '}'; }
    else s += F("null");
  }
  s += F("]}");
  sendJson(s);
}
void hIrLearn() { if (!guard()) return; long n = argL("slot"); if (n < 1 || n > IR_ALL) { sendErr(400, "bad"); return; } irLearnStart(n - 1); sendOk(); }
void hIrScan() { if (!guard()) return; irLearnSlot = -1; irScanUntil = (millis() + 30000UL) | 1UL; sendOk(); }
void hIrCancel() { if (!guard()) return; irScanUntil = 0; irLearnSlot = -1; irLearnRes = 0; sendOk(); }
void hIrClear() { if (!guard()) return;
  if (server.hasArg("set")) {                 // একটি রিমোটের সব বাটন
    long k = argL("set"); if (k < 0 || k > 3) { sendErr(400, "bad"); return; }
    irLearnSlot = -1;
    if (k == 0) { memset(cfg.ir, 0, sizeof(cfg.ir)); cfgSaveNow(); } else { memset(irX[k - 1], 0, sizeof(irX[0])); irXSave(); }
    sendOk(); return;
  }
  long n = argL("slot"); if (n < 0 || n > IR_SLOTS) { sendErr(400, "bad"); return; }
  if (n == 0) { memset(cfg.ir, 0, sizeof(cfg.ir)); memset(irX, 0, sizeof(irX)); irXSave(); } else memset(&cfg.ir[n - 1], 0, sizeof(IrSlot));   // 0 = সব মুছুন
  cfgSaveNow(); sendOk(); }

// হাতে Hex কোড লেখা: slot, p = ANY/NEC/..., d = Hex, b = বিট
void hIrSet() {
  if (!guard()) return;
  long n = argL("slot"), b = argL("b", 0);
  String p = server.arg("p"), d = server.arg("d");
  d.trim(); if (d.startsWith("0x") || d.startsWith("0X")) d = d.substring(2);
  bool ok = n >= 1 && n <= IR_SLOTS && d.length() >= 1 && d.length() <= 16;
  uint64_t v = 0;
  for (unsigned i = 0; ok && i < d.length(); i++) {
    char c = tolower(d[i]);
    if (!isxdigit((unsigned char)c)) ok = false; else v = (v << 4) | (uint64_t)(c <= '9' ? c - '0' : c - 'a' + 10);
  }
  int16_t proto = IR_ANY;
  if (ok && p != "ANY") { proto = (int16_t)strToDecodeType(p.c_str()); ok = proto > 0 && b >= 1 && b <= 64; }
  if (!ok) { sendErr(400, "bad"); return; }
  uint16_t bits = proto == IR_ANY ? 0 : (uint16_t)b;
  if (proto != IR_ANY) v = irNorm(proto, v, bits);
  for (uint8_t i = 0; i < IR_SLOTS; i++)
    if (i != n - 1 && cfg.ir[i].valid && cfg.ir[i].value == v) { sendErr(409, "dup"); return; }
  IrSlot &s = cfg.ir[n - 1]; s.valid = 1; s.proto = proto; s.value = v; s.bits = bits;
  cfgSaveNow(); sendOk();
}

/* ===================== API: অতিরিক্ত ডিভাইস সেটিং ===================== */
static bool txConflict(long tx, long n, long led, long be) {
  if (tx == 255) return false;
  for (long i = 0; i < n && i < LIGHT_COUNT; i++) if (RELAY_PINS[i] == tx) return true;
  if (be == 2 && (tx == 0 || tx == 3)) return true;
  return false;
}
void hExtraGet() {
  String s; s.reserve(1500);
  s = F("{\"ok\":1,\"apss\":\""); s += jsonEsc(cfg.apSsid); s += F("\",\"ch\":"); s += cfg.apChannel;
  s += F(",\"led\":"); s += cfg.ledPin; s += F(",\"lh\":"); s += cfg.ledActiveHigh; s += F(",\"ls\":"); s += cfg.ledSolid;
  s += F(",\"be\":"); s += ex.btnMode; s += F(",\"ie\":"); s += cfg.irEnabled;
  s += F(",\"dm\":["); for (uint8_t i = 0; i < 4; i++) { if (i) s += ','; s += ex.dbMap[i]; } s += F("]");
  s += F(",\"ev\":"); s += ex.ledEvents; s += F(",\"pcf\":"); s += pcfAddr;
  s += F(",\"n\":"); s += lightN; s += F(",\"rh\":"); s += ex.relayHigh; s += F(",\"bt\":"); s += ex.btnType; s += F(",\"cm\":"); s += ex.cmdOn;
  s += F(",\"bo\":"); s += ex.blynkOn; s += F(",\"hm\":"); s += ex.homeMaster; s += F(",\"sm\":"); s += ex.sessMin;
  s += F(",\"sg\":"); s += ex.stagger10; s += F(",\"rb\":"); s += ex.rebootHour; s += F(",\"tx\":"); s += ex.irTxPin;
  s += F(",\"lr\":["); s += ex.ladRpd; for (uint8_t i = 0; i < 7; i++) { s += ','; s += ex.ladRk[i]; }
  s += F("],\"le\":["); for (uint8_t i = 0; i < 7; i++) { if (i) s += ','; s += ladOn[i] ? ladExp[i] : 0; }
  s += F("],\"li\":"); s += ladIdle;
  s += F(",\"ao\":[");
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) { if (i) s += ','; s += cfg.autoOffMin[i]; }
  s += F("],\"ps\":[");
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) { if (i) s += ','; s += ex.pulseSec[i]; }
  s += F("],\"nm\":[");
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) { if (i) s += ','; s += '"'; s += jsonEsc(cfg.name[i]); s += '"'; }
  s += F("]}");
  sendJson(s);
}
void hExtraSet() {
  if (!guard()) return;
  String ss = server.arg("apss");
  long ch = argL("ch"), led = argL("led"), lh = argL("lh"), ls = argL("ls"), be = argL("be"), ie = argL("ie"), n = argL("n"), rh = argL("rh"),
       bt = argL("bt"), tx = argL("tx"), cm = argL("cm"), bo = argL("bo"), hm = argL("hm"), sm = argL("sm"), sg = argL("sg"), rb = argL("rb");
  bool txok = tx == 255 || tx == 16 || tx == 5 || tx == 4 || tx == 0 || tx == 14 || tx == 12 || tx == 13 || tx == 1 || tx == 3;
  if (ss.length() < 1 || ss.length() > 32 || ch < 1 || ch > 13 || (led != 16 && led != 255) || lh < 0 || lh > 1 || ls < 0 || ls > 1 ||
      be < 0 || be > 4 || ie < 0 || ie > 1 || n < 1 || n > LIGHT_COUNT || rh < 0 || rh > 1 || bt < 0 || bt > 2 || !txok || cm < 0 || cm > 1 ||
      bo < 0 || bo > 1 || hm < 0 || hm > 1 || sm < 5 || sm > 240 || sg < 0 || sg > 50 || !(rb == 255 || (rb >= 0 && rb <= 23))) { sendErr(400, "bad"); return; }
  if (txConflict(tx, n, led, be)) { sendErr(400, "txpin"); return; }
  long rpd = argL("lr0", 10000); if (rpd < 100 || rpd > 2000000L) { sendErr(400, "bad"); return; }
  long rk[7];
  for (uint8_t i = 0; i < 7; i++) { rk[i] = argL((String("lk") + i).c_str(), 0); if (rk[i] < 0 || rk[i] > 5000000L) { sendErr(400, "bad"); return; } }
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) {
    long a = argL((String("a") + i).c_str(), 0), ps = argL((String("ps") + i).c_str(), 0);
    if (a < 0 || a > 1440 || ps < 0 || ps > 3600 || server.arg(String("n") + i).length() > 33) { sendErr(400, "long"); return; }
  }
  bool apChanged = ss != cfg.apSsid || ch != cfg.apChannel;
  strlcpy(cfg.apSsid, ss.c_str(), sizeof(cfg.apSsid)); cfg.apChannel = ch;
  ledRelease(); cfg.ledPin = led; cfg.ledActiveHigh = lh; cfg.ledSolid = ls; cfg.irEnabled = ie; ledInit();
  ex.ledEvents = argL("ev", 1) != 0;
  for (uint8_t i = 0; i < 4; i++) { long m = argL((String("d") + i).c_str(), ex.dbMap[i]); if (m >= 0 && m <= 6) ex.dbMap[i] = m; }
  if (ex.relayHigh != rh) { ex.relayHigh = rh; relayRefresh(); }
  ex.btnType = bt; ex.cmdOn = cm; ex.blynkOn = bo; ex.homeMaster = hm; ex.sessMin = sm; ex.stagger10 = sg; ex.rebootHour = rb;
  if (ex.irTxPin != tx) { ex.irTxPin = tx; irTxApply(); }
  if (ex.btnMode != be) { ex.btnMode = be; pcfApply(); }
  ex.ladRpd = rpd; for (uint8_t i = 0; i < 7; i++) ex.ladRk[i] = rk[i]; ladderCompute();
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) {
    uint16_t a = argL((String("a") + i).c_str(), 0);
    if (a != cfg.autoOffMin[i]) autoOffAt[i] = (lightOn[i] && a) ? ((millis() + (uint32_t)a * 60000UL) | 1UL) : 0;
    cfg.autoOffMin[i] = a;
    ex.pulseSec[i] = argL((String("ps") + i).c_str(), 0);
    strlcpy(cfg.name[i], server.arg(String("n") + i).c_str(), sizeof(cfg.name[i]));
  }
  if (ex.lightN != n) { ex.lightN = n; applyLightCount(n); }
  homeVer++; extSave(); cfgSaveNow(); sendOk();
  if (apChanged) apRestartAt = (millis() + 800) | 1UL;
}
void hWifiRetry() { if (!guard()) return; sendOk(); staConnectNow(); }

void hBtnGet() {
  String s; s.reserve(300);
  s = F("{\"ok\":1,\"adc\":"); s += adcNow; s += F(",\"idle\":"); s += cfg.btnIdleMax; s += F(",\"lo\":[");
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) { if (i) s += ','; s += cfg.btnLo[i]; }
  s += F("],\"hi\":[");
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) { if (i) s += ','; s += cfg.btnHi[i]; }
  s += F("],\"cs\":"); s += calSlot; s += F(",\"cr\":"); s += calRes; s += '}';
  sendJson(s);
}
void hBtnCal() { if (!guard()) return; long n = argL("slot"); if (n < 1 || n > 7) { sendErr(400, "bad"); return; } calBegin(n - 1); sendOk(); }
void hBtnReset() { if (!guard()) return; btnDefaults(); cfgSaveNow(); sendOk(); }

void hAutoGet() {
  String s; s.reserve(500);
  s = F("{\"ok\":1,\"r\":[");
  for (uint8_t i = 0; i < MAX_RULES; i++) {
    Rule &r = cfg.rules[i]; if (i) s += ',';
    s += F("{\"e\":"); s += r.en; s += F(",\"m\":"); s += r.mask; s += F(",\"h\":"); s += r.hour; s += F(",\"n\":"); s += r.minute;
    s += F(",\"d\":"); s += r.days; s += F(",\"a\":"); s += r.action; s += '}';
  }
  s += F("]}");
  sendJson(s);
}
void hAutoTimer() {                                      // m=0 হলে বাতিল, নইলে মিনিট (১–১৪৪০)
  long i = argL("i"), m = argL("m"), a = argL("a", 0);
  if (i < 1 || i > lightN || m < 0 || m > 1440 || a < 0 || a > 1) { sendErr(400, "bad"); return; }
  i--; tmrActive[i] = m > 0; tmrAct[i] = a; tmrEnd[i] = millis() + (uint32_t)m * 60000UL;
  hState();
}
void hAutoAllOff() {
  long m = argL("m");
  if (m < 0 || m > 1440) { sendErr(400, "bad"); return; }
  allOffActive = m > 0; allOffEnd = millis() + (uint32_t)m * 60000UL;
  hState();
}
void hAutoRule() {
  if (!guard()) return;
  long r = argL("r"), e = argL("e", 0), m = argL("m", 0), h = argL("h", 0), n = argL("n", 0), d = argL("d", 0), a = argL("a", 0);
  if (r < 1 || r > MAX_RULES || e < 0 || e > 1 || m < 0 || m > 63 || h < 0 || h > 23 || n < 0 || n > 59 || d < 0 || d > 127 || a < 0 || a > 1) { sendErr(400, "bad"); return; }
  Rule &ru = cfg.rules[r - 1]; ru.en = e; ru.mask = m; ru.hour = h; ru.minute = n; ru.days = d; ru.action = a;
  cfgSaveNow(); sendOk();
}

/* ===================== রিস্টার্টের ইতিহাস ও নিরাপদ মোড ===================== */
void extSave() {
  File f = LittleFS.open("/ext.bin", "w");
  if (!f) return;
  f.write((uint8_t *)&ex, sizeof(ex)); f.close();
}
void extDefaults() {
  memset(&ex, 0, sizeof(ex));
  ex.magic = EXT_MAGIC; ex.blynkBase = 0; ex.blynkMaster = 7; ex.sinricOn = 1; ex.ver = 3; ex.btnMode = 4; ex.ledEvents = 1;
  for (uint8_t i = 0; i < 4; i++) ex.dbMap[i] = i;
  ex.lightN = LIGHT_COUNT; ex.relayHigh = RELAY_ACTIVE_HIGH; ex.btnType = 0; ex.cmdOn = 1; ex.blynkOn = 1; ex.homeMaster = 1;
  ex.sessMin = 30; ex.stagger10 = 8; ex.rebootHour = 255; ex.irTxPin = 255;
  ex.ladRpd = 10000; const uint32_t rk[7] = {1000, 2200, 4700, 10000, 22000, 47000, 100000};
  for (uint8_t i = 0; i < 7; i++) ex.ladRk[i] = rk[i];
  memset(ex.hist, 255, sizeof(ex.hist));
}
void extBoot() {
  bool ok = false;
  File f = LittleFS.open("/ext.bin", "r");
  if (f) { ok = f.read((uint8_t *)&ex, sizeof(ex)) >= 20 && ex.magic == EXT_MAGIC; f.close(); }
  if (!ok) extDefaults();
  else if (ex.ver < 3) {                              // পুরোনো সংস্করণ থেকে: নতুন ঘরগুলো ডিফল্টে
    Ext d; Ext keep = ex; extDefaults(); d = ex; ex = keep;
    if (ex.ver < 1) { ex.lastCh = 0; ex.ledEvents = 1; }
    if (ex.ver < 2) for (uint8_t i = 0; i < 4; i++) ex.dbMap[i] = i;
    ex.lightN = d.lightN; ex.relayHigh = d.relayHigh; ex.btnType = 0; ex.cmdOn = 1; ex.blynkOn = 1; ex.homeMaster = 1; ex.sessMin = 30;
    ex.stagger10 = 8; ex.rebootHour = 255; ex.irTxPin = 255; ex.rcProfile = 0; memset(ex.pulseSec, 0, sizeof(ex.pulseSec));
    ex.ladRpd = d.ladRpd; memcpy(ex.ladRk, d.ladRk, sizeof(ex.ladRk)); ex.btnMode = 4; ex.ver = 3;
  }
  if (ex.lightN < 1 || ex.lightN > LIGHT_COUNT) ex.lightN = LIGHT_COUNT;
  if (ex.sessMin < 5 || ex.sessMin > 240) ex.sessMin = 30;
  if (ex.ladRpd < 100 || ex.ladRpd > 2000000UL) ex.ladRpd = 10000;
  uint8_t why = ESP.getResetInfoPtr()->reason;       // 0 পাওয়ার, 1-3 ক্র্যাশ, 4 সফটওয়্যার, 6 RST পিন
  memmove(ex.hist + 1, ex.hist, sizeof(ex.hist) - 1); ex.hist[0] = why; ex.boots++;
  if (why >= 1 && why <= 3) { if (ex.crashStreak < 255) ex.crashStreak++; } else ex.crashStreak = 0;
  safeMode = ex.crashStreak >= 3;                    // পরপর ৩ বার ক্র্যাশ → Sinric বন্ধ রেখে চালু
  extSave();
  diagBoot(ex.boots);
  Serial.printf("[SYS] boot %u, %s\n", (unsigned)ex.boots, ESP.getResetInfo().c_str());
}
// HTTP Shortcuts অ্যাপের জন্য: /cmd?l=1..6|all&s=on|off|toggle   |  /cmd (অবস্থা)  |  /cmd?find=1
void hCmd() {
  if (!ex.cmdOn) { server.send(403, "text/plain", "disabled"); return; }
  if (server.hasArg("tv")) {                             // /cmd?tv=<বাটন নং>&p=<প্রোফাইল: 0 Samsung, 1 LG, 2 Sony, 3-5 কাস্টম>
    long b = server.arg("tv").toInt(), pr = argL("p", 0);
    bool ok = b >= 0 && b < RC_NB && pr >= 0 && pr < 3 + RC_CUSTOM && (b == 44 ? rcService(pr) : rcSend(pr, b));
    server.send(ok ? 200 : 400, "text/plain", ok ? "OK" : "FAIL"); return;
  }
  String l = server.arg("l"), a = server.arg("s");
  if (server.hasArg("find")) ledEvent(30, 80, 80);
  if (l.length()) {
    bool on = a == "on", off = a == "off", tg = a == "toggle";
    long n = l.toInt();
    if (!(on || off || tg) || (l != "all" && (n < 1 || n > lightN))) { server.send(400, "text/plain", "use /cmd?l=1..6|all&s=on|off|toggle"); return; }
    if (l == "all") { if (tg) masterToggle(SRC_WEB); else setAll(on, SRC_WEB); }
    else setLight(n - 1, tg ? !lightOn[n - 1] : on, SRC_WEB);
  }
  String r;
  for (uint8_t i = 0; i < lightN; i++) { r += "L"; r += String((int)(i + 1)); r += lightOn[i] ? "=ON " : "=OFF "; }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", r);
}
void hDiagGet() {
  String s; s.reserve(1400);
  s = F("{\"ok\":1,\"bb\":"); s += ex.blynkBase; s += F(",\"bm\":"); s += ex.blynkMaster;
  s += F(",\"so\":"); s += ex.sinricOn; s += F(",\"safe\":"); s += safeMode ? 1 : 0; s += F(",\"boots\":"); s += ex.boots;
  s += F(",\"h\":[");
  for (uint8_t i = 0; i < 6; i++) { if (i) s += ','; s += ex.hist[i]; }
  s += F("],\"info\":\""); s += jsonEsc(ESP.getResetInfo().c_str()); s += F("\",\"apfix\":"); s += apFix; s += F(",\"log\":[");
  if (fsOK) { File f = LittleFS.open("/rst.log", "r"); if (f) { bool first = true; while (f.available()) { String l = f.readStringUntil('\n'); l.trim(); if (!l.length()) continue; if (!first) s += ','; first = false; s += '"'; s += jsonEsc(l.c_str()); s += '"'; } f.close(); } }
  s += F("]}");
  sendJson(s);
}
void hDiagSet() {
  if (!guard()) return;
  long bb = argL("bb"), bm = argL("bm"), so = argL("so");
  if (bb < 0 || bb > 26 || bm < 0 || bm > 31 || (bm >= bb && bm < bb + LIGHT_COUNT) || so < 0 || so > 1) { sendErr(400, "pin"); return; }
  ex.blynkBase = bb; ex.blynkMaster = bm; ex.sinricOn = so; safeMode = false; ex.crashStreak = 0;
  for (uint8_t i = 0; i < 7; i++) blynkSent[i] = -1;
  extSave(); sendOk();
}

/* ===================== API: হোম, টিভি রিমোট, আপডেট ===================== */
void hHome() {                                           // লগইন ছাড়াই: শুধু লাইটের সংখ্যা ও নাম
  String s; s.reserve(300);
  s = F("{\"ok\":1,\"n\":"); s += lightN; s += F(",\"hm\":"); s += ex.homeMaster; s += F(",\"v\":"); s += homeVer; s += F(",\"nm\":[");
  for (uint8_t i = 0; i < lightN; i++) { if (i) s += ','; s += '"'; s += jsonEsc(cfg.name[i]); s += '"'; }
  s += F("]}");
  sendJson(s);
}
void hPing() { sendOk(); }
void hRcSend() {
  long p = argL("p", 0), b = argL("b", -1);
  if (b < 0 || b >= RC_NB || p < 0 || p >= 3 + RC_CUSTOM) { sendErr(400, "bad"); return; }
  if (!irTx) { sendErr(400, "notx"); return; }
  bool ok = b == 44 ? rcService(p) : rcSend(p, b);
  if (ok) sendOk(); else sendErr(400, "nocode");
}
void hRcPowerAll() {
  if (!irTx) { sendErr(400, "notx"); return; }
  for (uint8_t p = 0; p < 3 + RC_CUSTOM; p++) { rcSend(p, 0); delay(180); }
  sendOk();
}
void hRcGet() {
  long p = argL("p", 3);
  if (p < 3 || p >= 3 + RC_CUSTOM) { sendErr(400, "bad"); return; }
  uint8_t k = p - 3; String s; s.reserve(1800);
  s = F("{\"ok\":1,\"c\":[");
  for (uint8_t b = 0; b < RC_NB; b++) {
    if (b) s += ',';
    if (rcProto[k][b] == 255 || !rcVal[k][b]) s += F("null");
    else { s += F("{\"p\":\""); s += typeToString((decode_type_t)rcProto[k][b]); s += F("\",\"d\":\""); s += uint64ToString(rcVal[k][b], 16); s += F("\",\"b\":"); s += rcBits[k][b]; s += '}'; }
  }
  s += F("]}");
  sendJson(s);
}
void hRcSet() {
  long p = argL("p", 3), b = argL("b", -1), bits = argL("bits", 0);
  if (p < 3 || p >= 3 + RC_CUSTOM || (!server.hasArg("all") && (b < 0 || b >= RC_NB))) { sendErr(400, "bad"); return; }
  uint8_t k = p - 3;
  if (server.hasArg("all")) { memset(rcProto[k], 255, sizeof(rcProto[k])); memset(rcBits[k], 0, sizeof(rcBits[k])); memset(rcVal[k], 0, sizeof(rcVal[k])); rcSave(); sendOk(); return; }
  if (server.hasArg("clr")) { rcProto[k][b] = 255; rcVal[k][b] = 0; rcBits[k][b] = 0; rcSave(); sendOk(); return; }
  String pr = server.arg("pr"), d = server.arg("d"); d.trim(); if (d.startsWith("0x") || d.startsWith("0X")) d = d.substring(2);
  bool ok = d.length() >= 1 && d.length() <= 16 && bits >= 1 && bits <= 64;
  uint64_t v = 0;
  for (unsigned i = 0; ok && i < d.length(); i++) { char c = tolower(d[i]); if (!isxdigit((unsigned char)c)) ok = false; else v = (v << 4) | (uint64_t)(c <= '9' ? c - '0' : c - 'a' + 10); }
  decode_type_t t = strToDecodeType(pr.c_str());
  if (!ok || (int)t <= 0 || (int)t > 254 || !v) { sendErr(400, "bad"); return; }
  rcProto[k][b] = (uint8_t)t; rcBits[k][b] = bits; rcVal[k][b] = v; rcSave(); sendOk();
}
bool updAuth = false, updOk = false;
void hUpdDone() {
  if (!updAuth) { sendErr(401, "auth"); return; }
  if (updOk) { sendOk(); restartPending = true; restartAt = millis() + 1500; }
  else sendErr(500, "upd");
}
void hUpdUp() {                                          // ফার্মওয়্যার (.bin) আপলোড — শুধু লগইন করা সেশনে
  HTTPUpload &u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    updAuth = authOk(); updOk = false;
    if (!updAuth) return;
    uint32_t mx = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
    if (!Update.begin(mx)) updAuth = updAuth;            // ব্যর্থ হলে পরের ধাপে end() ব্যর্থ হবে
  } else if (!updAuth) { return; }
  else if (u.status == UPLOAD_FILE_WRITE) { if (Update.write(u.buf, u.currentSize) != u.currentSize) Update.end(); }
  else if (u.status == UPLOAD_FILE_END) { updOk = Update.end(true); }
  else if (u.status == UPLOAD_FILE_ABORTED) { Update.end(); }
}

/* ===================== ১৭. ওয়েব সার্ভার রুট সেটআপ ===================== */
void setupServer() {
  server.collectHeaders("Cookie");                  // লগইন কুকি পড়ার জন্য
  server.on("/", HTTP_GET, []() { server.sendHeader("Cache-Control", "no-cache"); server.send_P(200, "text/html; charset=utf-8", PAGE_HTML); });
  server.on("/api/login", HTTP_POST, hLogin);       server.on("/api/logout", HTTP_POST, hLogout);
  server.on("/api/state", HTTP_GET, G(hState));        server.on("/api/live", HTTP_GET, hLive);
  server.on("/api/light", HTTP_POST, hLight);       server.on("/api/wifi/forget", HTTP_POST, G(hWifiForget));
  server.on("/api/master", HTTP_POST, hMaster);     server.on("/api/log", HTTP_GET, G(hLog));
  server.on("/api/config", HTTP_GET, G(hCfgGet));      server.on("/api/config", HTTP_POST, G(hCfgSet));
  server.on("/api/wifi/scan", HTTP_GET, G(hScan));     server.on("/api/wifi", HTTP_POST, G(hWifiSave));
  server.on("/api/password", HTTP_POST, G(hPassword)); server.on("/api/reboot", HTTP_POST, G(hReboot));
  server.on("/api/factory", HTTP_POST, G(hFactory));
  server.on("/api/ir", HTTP_GET, G(hIrGet));           server.on("/api/ir/learn", HTTP_POST, G(hIrLearn));
  server.on("/api/ir/cancel", HTTP_POST, G(hIrCancel)); server.on("/api/ir/clear", HTTP_POST, G(hIrClear));
  server.on("/api/ir/set", HTTP_POST, G(hIrSet));     server.on("/api/extra", HTTP_GET, G(hExtraGet));
  server.on("/api/extra", HTTP_POST, G(hExtraSet));    server.on("/api/wifi/retry", HTTP_POST, G(hWifiRetry));
  server.on("/cmd", HTTP_GET, hCmd);                server.on("/api/ir/scan", HTTP_POST, G(hIrScan));
  server.on("/api/home", HTTP_GET, hHome);         server.on("/api/ping", HTTP_GET, G(hPing));
  server.on("/api/rc/send", HTTP_POST, G(hRcSend));    server.on("/api/rc/powerall", HTTP_POST, G(hRcPowerAll));
  server.on("/api/rc", HTTP_GET, G(hRcGet));           server.on("/api/rc/set", HTTP_POST, G(hRcSet));
  server.on("/api/update", HTTP_POST, hUpdDone, hUpdUp);
  server.on("/api/diag", HTTP_GET, G(hDiagGet));      server.on("/api/diag", HTTP_POST, G(hDiagSet));
  server.on("/api/btn", HTTP_GET, G(hBtnGet));         server.on("/api/btn/cal", HTTP_POST, G(hBtnCal));
  server.on("/api/btn/reset", HTTP_POST, G(hBtnReset));
  server.on("/api/auto", HTTP_GET, G(hAutoGet));       server.on("/api/auto/timer", HTTP_POST, G(hAutoTimer));
  server.on("/api/auto/alloff", HTTP_POST, G(hAutoAllOff)); server.on("/api/auto/rule", HTTP_POST, G(hAutoRule));
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });   // কোনো ক্যাপটিভ-পোর্টাল রিডাইরেক্ট নেই
  server.begin();
}

/* ===================== ২৪. Setup ===================== */
void setup() {
  Serial.begin(SERIAL_BAUD); Serial.println();
  pinMode(FACTORY_BTN_PIN, INPUT_PULLUP);
  Serial.printf("\n=== %s v%s ===\n", PROJECT_NAME, FW_VERSION);
  fsOK = LittleFS.begin();
  extDefaults(); if (fsOK) extBoot();
  lightN = ex.lightN; relayInitSafe();               // রিলে নিরাপদ OFF অবস্থায় (সেটিং-এর হাই/লো অনুযায়ী)
  if (!fsOK) Serial.println("[FS] LittleFS mount FAILED - Tools > Flash Size-এ FS সহ অপশন (যেমন 4MB FS:2MB) বাছুন; সেটিং সংরক্ষণ হবে না");
  if (!cfgLoad()) { cfgDefaults(); cfgSaveNow(); Serial.println("[CFG] defaults loaded"); }
  if (cfg.ledPin == 3) cfg.ledPin = 16;              // RX এখন বাটন মডিউলের SCL
  pcfApply(); ladderCompute(); irTxApply(); rcLoad(); irXLoad();
  ledInit(); ledSet(true);                           // বুট চলাকালীন LED জ্বলে থাকে

  // বুটের পর অবস্থা: পাওয়ার-অন হলে "বিদ্যুৎ পুনরুদ্ধার" সেটিং, নইলে "রিস্টার্ট" সেটিং
  uint8_t before = cfg.lastState;
  uint8_t mode = (ESP.getResetInfoPtr()->reason == REASON_DEFAULT_RST) ? cfg.powerMode : cfg.startupMode;
  if (mode == SM_ON) setAll(true, SRC_BOOT);
  else if (mode == SM_LAST) { for (uint8_t i = 0; i < lightN; i++) if (before & (1 << i)) { setLight(i, true, SRC_BOOT); delay((uint32_t)ex.stagger10 * 10); } }
  cfg.lastState = stateMask(); cfgDirty = (cfg.lastState != before); cfgDirtyAt = millis();
  logAdd(2, EV_BOOT, 0, SRC_SYSTEM);

  irrecv.setUnknownThreshold(12);                    // ছোট নয়েজ সংকেত উপেক্ষা
  irrecv.enableIRIn();

  WiFi.persistent(false);                            // Wi-Fi তথ্য আমাদের LittleFS-এ, SDK ফ্ল্যাশে নয়
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.setOutputPower(WIFI_TX_DBM);                  // কম TX শক্তি = কম পাওয়ার-সার্জ (দুর্বল USB/ক্ষতিগ্রস্ত বোর্ডে রিস্টার্ট কমে)
  WiFi.setAutoReconnect(false);                      // পুনঃসংযোগ wifiLoop() নিজে সামলায়
  WiFi.hostname(MDNS_HOSTNAME);
  wifiSetup();                                       // বিচ্ছিন্নের কারণ ধরার ইভেন্ট হ্যান্ডলার
  apBegin();                                         // সবার আগে নিজস্ব Wi-Fi; এটি আর কখনো বন্ধ হয় না
  setupServer();
  if (cfg.wifiSsid[0]) wifiBeginNow();
  ledEvent(3, 150, 150);                             // ওয়েব সার্ভার চালু
  Serial.printf("[SYS] ready. lights=0x%02X heap=%u\n", stateMask(), ESP.getFreeHeap());
  Serial.println("[SYS] serial commands: learn 1-9 | ir | status");
}

/* ===================== ২৫. Loop (সম্পূর্ণ Non-Blocking) ===================== */
void loop() {
  ESP.wdtFeed();
  upSecs();                                  // আপটাইম ওভারফ্লো ট্র্যাকিং
  RUN(1, wifiLoop());                        // Wi-Fi/AP/mDNS/ইন্টারনেট পরীক্ষা
  RUN(2, server.handleClient());             // লোকাল ওয়েব সার্ভার — ক্লাউড ছাড়াই সবসময় চলে
  RUN(3, buttonLoop());                      // A0/বাটন
  RUN(4, irLoop());                          // IR রিমোট
  RUN(5, serialLoop());                      // Serial কমান্ড
  RUN(6, sinricLoop());                      // Sinric Pro (ইন্টারনেট থাকলে)
  RUN(7, blynkLoop());                       // Blynk (ইন্টারনেট থাকলে)
  RUN(8, ledLoop());                         // স্ট্যাটাস LED
  RUN(9, cloudFlush());                      // ক্লাউডে পরিবর্তিত অবস্থা পাঠানো
  RUN(10, automationLoop());                 // টাইমার ও শিডিউল
  RUN(11, housekeeping());                   // সেটিং সেভ, ফ্যাক্টরি বাটন, হিপ সুরক্ষা, রিস্টার্ট
  stageSet(0);
  delay(1);                                  // CPU কিছুক্ষণ বিশ্রাম পায় (কম কারেন্ট); Wi-Fi/IR/বাটনে কোনো প্রভাব নেই
}
