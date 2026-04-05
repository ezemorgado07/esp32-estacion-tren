#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>   // NewLiquidCrystal (F. Malpartida)
#include <ESP32Servo.h>
#include <WiFi.h>
#include <WebServer.h>
#include <driver/ledc.h> 

// ======================= Frontends =======================
#include "pagina_usuarios.h"
#include "pagina_administradores.h"
#include "pagina_documentacion.h"

// ======================= WiFi (STA - Tu casa) =======================
const char* WIFI_SSID = "Ledesma";
const char* WIFI_PASS = "astor321";

// ======================= PINES =======================
const int PIN_SDA   = 21;
const int PIN_SCL   = 22;
const int PIN_IR1   = 34;   // entrada-solo
const int PIN_IR2   = 35;   // entrada-solo
const int PIN_LDR   = 36;   // ADC1_CH0
const int PIN_BUZZ  = 26;   // buzzer
const int PIN_FAROL = 23;   // LED farol
const int PIN_SERVO1= 25;   // Barrera 1
const int PIN_SERVO2= 32;   // Barrera 2

// ======================= Constantes de lógica =======================
const bool SENSOR_ACTIVO_ES_LOW = true;
const int   LDR_UMBRAL       = 2000;
const int   SERVO_ANGLE_UP   = 90;
const int   SERVO_ANGLE_DOWN = 0;
const int   IR_DEBOUNCE_MS   = 60;
const int   AUTO_IGNORE_MS   = 5000;

// === Inversión de servos
const bool SERVO_INVERT_1 = true;
const bool SERVO_INVERT_2 = true;

// ===== BUZZER (LEDC) =====  <<< MÁS FUERTE >>>
const int BUZZER_LEDC_CH   = 15;
const int BUZZER_LEDC_FREQ = 4200; // valor inicial alto
const int BUZZER_LEDC_RES  = 12;   // 0..4095

// Si tu buzzer es ACTIVO (zumbador con oscilador interno), poné true para que suene MUY fuerte.
const bool BUZZER_ES_ACTIVO = false; 

// Frecuencias “potentes” por modo (warble alrededor de resonancia)
const int BZ_FREQ_TREN_A   = 4200;  // más agudo
const int BZ_FREQ_TREN_B   = 3600;  // alterna para warble (percepción +)
const int BZ_FREQ_NOCHE_A  = 3200;
const int BZ_FREQ_NOCHE_B  = 2800;

const int BZ_DUTY_12BITS   = 2048;  // 50%

// Admin PIN
const char ADMIN_PIN[] = "9458";

// ======================= Objetos globales =======================
WebServer server(80);
LiquidCrystal_I2C lcd(0x27, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE);
Servo servo1, servo2;

// ======================= Estados =======================
volatile bool ir1State = false;
volatile bool ir2State = false;
uint32_t ir1LastChange = 0;
uint32_t ir2LastChange = 0;

uint32_t b1ReleaseAt = 0;
uint32_t b2ReleaseAt = 0;

bool autoBarrier = true;
bool autoBuzzer  = true;
bool autoFarol   = true;

bool buzzerForce = false;
bool farolForce  = false;

int  ldrRaw = 0;
bool ldrDark = false;

uint32_t ignoreAutoBarrierUntil = 0;

bool alertActive = false;
String alertMsg  = "";
uint32_t alertUntilMs = 0; // 7 s

String lastIR1 = "--";
String lastIR2 = "--";

// ========== Helpers ==========
String hhmmssNowSoft(){
  uint32_t s = millis()/1000;
  uint32_t h = (s/3600)%24, m = (s/60)%60, ss = s%60;
  char buf[16];
  snprintf(buf, sizeof(buf), "%02u:%02u:%02u", h,m,ss);
  return String(buf);
}

// ======================= Buzzer: patrones =======================
enum BuzzerMode { BZ_OFF=0, BZ_TREN=1, BZ_NOCHE=2, BZ_FORZADO=3 };
BuzzerMode buzzerMode = BZ_OFF;

uint32_t bzStepStart=0;
int       bzStep=0;
uint32_t  nocheUntil=0;

// ---------- CAMBIOS DEL BUZZER (más fuerte) ----------
int _bz_current_freq = -1;
inline void buzzerSetFreq(int f){
  if (BUZZER_ES_ACTIVO) return;            // activo usa HIGH/LOW fijo
  if (f != _bz_current_freq){
    ledcWriteTone(BUZZER_LEDC_CH, f);
    _bz_current_freq = f;
  }
}
inline void buzzerOff(){
  if (BUZZER_ES_ACTIVO){
    digitalWrite(PIN_BUZZ, LOW);
  } else {
    ledcWrite(BUZZER_LEDC_CH, 0);
  }
}
inline void buzzerOn(){
  if (BUZZER_ES_ACTIVO){
    digitalWrite(PIN_BUZZ, HIGH);          // activo a Vcc: MUY fuerte
  } else {
    ledcWrite(BUZZER_LEDC_CH, BZ_DUTY_12BITS); // 50%
  }
}

void buzzerUpdate(){
  if (!autoBuzzer && buzzerForce){
    if (buzzerMode != BZ_FORZADO){ buzzerMode = BZ_FORZADO; bzStep=0; bzStepStart=millis(); }
    if (!BUZZER_ES_ACTIVO) buzzerSetFreq(BZ_FREQ_TREN_A);
    buzzerOn();
    return;
  }
  if (!autoBuzzer && !buzzerForce){ buzzerMode = BZ_OFF; buzzerOff(); return; }

  uint32_t now = millis();
  bool tren = ir1State || ir2State || (now < b1ReleaseAt) || (now < b2ReleaseAt);
  bool nocheActiva = (now < nocheUntil);

  BuzzerMode target = BZ_OFF;
  if (tren) target = BZ_TREN;
  else if (nocheActiva) target = BZ_NOCHE;

  if (target != buzzerMode){ buzzerMode = target; bzStep=0; bzStepStart=now; }

  switch (buzzerMode){
    case BZ_OFF:
      buzzerOff();
      break;

    case BZ_TREN:{
      // Warble fuerte y continuo: alterna 4.2 kHz / 3.6 kHz
      if (!BUZZER_ES_ACTIVO){
        int f = ( (millis()/180) % 2 ) ? BZ_FREQ_TREN_A : BZ_FREQ_TREN_B;
        buzzerSetFreq(f);
      }
      buzzerOn(); // continuo (más percepción de volumen)
    } break;

    case BZ_NOCHE:{
      // Beeps más largos y warble 3.2/2.8 kHz (también fuerte)
      if (!BUZZER_ES_ACTIVO){
        int f = ( (millis()/220) % 2 ) ? BZ_FREQ_NOCHE_A : BZ_FREQ_NOCHE_B;
        buzzerSetFreq(f);
      }
      const int onMs  = 260;  // más tiempo encendido => más audible
      const int offMs = 220;
      bool on = ((bzStep % 2) == 0);
      if (on) buzzerOn(); else buzzerOff();
      uint32_t dur = on ? onMs : offMs;
      if (now - bzStepStart >= dur){ bzStep++; bzStepStart = now; }
      if (now >= nocheUntil){ buzzerMode = BZ_OFF; buzzerOff(); }
    } break;

    case BZ_FORZADO:
      // Ya seteado arriba (freq + duty)
      break;
  }
}
// ---------- FIN CAMBIOS DEL BUZZER ----------

// ======================= Barreras (servos) =======================
int servoMappedAngle(int id, int angle){
  int out = angle;
  if ((id==1 && SERVO_INVERT_1) || (id==2 && SERVO_INVERT_2)){
    out = 180 - angle;
  }
  if (out < 0) out = 0;
  if (out > 180) out = 180;
  return out;
}

void barrierSet(int id, bool down){
  Servo* s = (id==1)? &servo1 : &servo2;
  int angle = down? SERVO_ANGLE_DOWN : SERVO_ANGLE_UP;
  s->write( servoMappedAngle(id, angle) );
}

void barrierAutoRefresh(){
  if (!autoBarrier) return;
  uint32_t now = millis();

  bool b1down;
  if (ir1State) b1down = true;
  else          b1down = (now < b1ReleaseAt);
  barrierSet(1, b1down);

  bool b2down;
  if (ir2State) b2down = true;
  else          b2down = (now < b2ReleaseAt);
  barrierSet(2, b2down);
}

// ======================= LDR -> “noche” =======================
void ldrUpdate(){
  ldrRaw = analogRead(PIN_LDR);
  bool darkNow = (ldrRaw < LDR_UMBRAL);
  if (darkNow && !ldrDark){
    nocheUntil = millis() + 4000;
  }
  ldrDark = darkNow;

  if (autoFarol){
    digitalWrite(PIN_FAROL, ldrDark ? HIGH : LOW);
  } else {
    digitalWrite(PIN_FAROL, farolForce ? HIGH : LOW);
  }
}

// ======================= IR polling =======================
void irPoll(){
  uint32_t now = millis();

  int raw1 = digitalRead(PIN_IR1);
  int raw2 = digitalRead(PIN_IR2);
  bool det1 = SENSOR_ACTIVO_ES_LOW ? (raw1==LOW) : (raw1==HIGH);
  bool det2 = SENSOR_ACTIVO_ES_LOW ? (raw2==LOW) : (raw2==HIGH);

  if (det1 != ir1State && (now - ir1LastChange) > IR_DEBOUNCE_MS){
    if (ir1State && !det1){
      b1ReleaseAt = now + 3000;
    }
    ir1State = det1; ir1LastChange = now;
    if (ir1State) lastIR1 = hhmmssNowSoft();
  }
  if (det2 != ir2State && (now - ir2LastChange) > IR_DEBOUNCE_MS){
    if (ir2State && !det2){
      b2ReleaseAt = now + 3000;
    }
    ir2State = det2; ir2LastChange = now;
    if (ir2State) lastIR2 = hhmmssNowSoft();
  }
}

// ======================= LCD helpers =======================
void lcdLine(int row, const String& s){
  lcd.setCursor(0,row);
  String t = s;
  int need = 16 - (int)t.length();
  if (need > 0){
    for (int i = 0; i < need; i++) t += ' ';
  }
  lcd.print(t.substring(0,16));
}

void lcdRefresh(){
  if (millis() < alertUntilMs){
    lcdLine(0, "!!! ALERTA !!!   ");
    lcdLine(1, alertMsg);
    return;
  }
  lcdLine(0, "TREN EN MARCHA");
  String b1 = ir1State? "SI " : "NO ";
  String b2 = ir2State? "SI " : "NO ";
  lcdLine(1, "B1:"+b1+" B2:"+b2);
}

// ======================= Web helpers =======================
String ipToString(const IPAddress& ip){
  return String(ip[0])+"."+String(ip[1])+"."+String(ip[2])+"."+String(ip[3]);
}

void handleRoot(){ server.send_P(200, "text/html", PAGINA_USUARIOS); }
void handleAdmin(){ server.send_P(200, "text/html", PAGINA_ADMINISTRADORES); }
void handleDoc(){ server.send_P(200, "text/html", PAGINA_DOC); }

const char MANIFEST[] PROGMEM = R"JSON({
  "name":"Estación",
  "short_name":"Estación",
  "start_url":"/",
  "display":"standalone",
  "background_color":"#0b1220",
  "theme_color":"#0b1220",
  "icons":[{"src":"/icon-192.png","sizes":"192x192","type":"image/png"}]
})JSON";

const uint8_t ICON_PNG[] PROGMEM = { 
  0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A,0x00,0x00,0x00,0x0D,0x49,0x48,0x44,0x52,
  0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x01,0x08,0x06,0x00,0x00,0x00,0x1F,0x15,0xC4,
  0x89,0x00,0x00,0x00,0x0A,0x49,0x44,0x41,0x54,0x78,0xDA,0x63,0xF8,0xCF,0xC0,0x00,
  0x00,0x04,0x00,0x01,0xE2,0x26,0x05,0x9B,0x00,0x00,0x00,0x00,0x49,0x45,0x4E,0x44,
  0xAE,0x42,0x60,0x82
};

const char SW_JS[] PROGMEM = R"JS(self.addEventListener('install',e=>self.skipWaiting());
self.addEventListener('activate',e=>self.clients.claim());)JS";

void handleManifest(){ server.send_P(200, "application/manifest+json", MANIFEST); }
void handleSW(){ server.send_P(200, "application/javascript", SW_JS); }
void handleIcon(){
  server.send_P(200, "image/png",
                reinterpret_cast<const char*>(ICON_PNG),
                sizeof(ICON_PNG));
}

void handleCheckPin(){
  String pin = server.arg("pin");
  if (pin == ADMIN_PIN) server.send(200, "text/plain", "ok");
  else server.send(403, "text/plain", "fail");
}

void handleStatus(){
  String ip   = ipToString(WiFi.localIP());
  int ang1    = servo1.read();
  int ang2    = servo2.read();
  bool buz    = (buzzerMode != BZ_OFF);
  bool far    = (digitalRead(PIN_FAROL)==HIGH);
  int  ldr    = ldrRaw;
  int  ldrpct = (int)((ldrRaw * 100.0f)/4095.0f + 0.5f);
  bool alert_on = alertActive && (millis() < alertUntilMs);

  auto jesc = [](String s){
    s.replace("\\","\\\\");
    s.replace("\"","\\\"");
    return s;
  };

  String out = "{";
  out += "\"ip\":\"" + jesc(ip) + "\"";
  out += ",\"rtc\":\"--\"";
  out += ",\"ang1\":" + String(ang1);
  out += ",\"ang2\":" + String(ang2);
  out += ",\"buzzer\":" + String(buz ? "true":"false");
  out += ",\"farol\":"  + String(far ? "true":"false");
  out += ",\"ldr\":"    + String(ldr);
  out += ",\"ldr_pct\":"+ String(ldrpct);
  out += ",\"alert_active\":" + String(alert_on ? "true":"false");
  out += ",\"alert_msg\":\"" + jesc(alert_on ? alertMsg : "") + "\"";
  out += ",\"last_ir1\":\"" + jesc(lastIR1) + "\"";
  out += ",\"last_ir2\":\"" + jesc(lastIR2) + "\"";
  out += "}";
  server.send(200, "application/json", out);
}

void handleBarrier(){
  int id = server.hasArg("id") ? server.arg("id").toInt() : 0;
  String act = server.arg("action");
  if (id!=1 && id!=2){ server.send(400, "text/plain", "bad id"); return; }
  if (act!="down" && act!="up"){ server.send(400, "text/plain", "bad action"); return; }

  bool down = (act=="down");
  barrierSet(id, down);
  autoBarrier = false;
  ignoreAutoBarrierUntil = millis() + AUTO_IGNORE_MS;
  server.send(200, "text/plain", "ok");
}

void handleBuzzer(){
  int mode = server.hasArg("mode") ? server.arg("mode").toInt() : -2;
  if (mode==-1){ autoBuzzer=true;  buzzerForce=false; }
  else if (mode==0){ autoBuzzer=false; buzzerForce=false; buzzerMode=BZ_OFF; buzzerOff(); }
  else if (mode==1){ autoBuzzer=false; buzzerForce=true; }
  else { server.send(400, "text/plain", "bad mode"); return; }
  server.send(200, "text/plain", "ok");
}

void handleFarol(){
  int mode = server.hasArg("mode") ? server.arg("mode").toInt() : -2;
  if (mode==-1){ autoFarol=true;  farolForce=false; }
  else if (mode==0){ autoFarol=false; farolForce=false; }
  else if (mode==1){ autoFarol=false; farolForce=true; }
  else { server.send(400, "text/plain", "bad mode"); return; }
  server.send(200, "text/plain", "ok");
}

void handleDisplay(){
  String msg = server.arg("msg");
  msg.trim();
  if (msg.length()==0){ server.send(400, "text/plain", "msg empty"); return; }
  alertMsg = msg.substring(0,16);
  alertActive = true;
  alertUntilMs = millis() + 7000;
  server.send(200, "text/plain", "ok");
}
void handleDisplayClear(){
  alertMsg=""; alertActive=false; alertUntilMs=0;
  server.send(200, "text/plain", "ok");
}

void setup(){
  Serial.begin(115200);
  delay(100);
  Serial.println("\n[BOOT] Iniciando...");

  pinMode(PIN_IR1, INPUT);
  pinMode(PIN_IR2, INPUT);
  pinMode(PIN_FAROL, OUTPUT); digitalWrite(PIN_FAROL, LOW);
  if (BUZZER_ES_ACTIVO) pinMode(PIN_BUZZ, OUTPUT);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  servo1.setPeriodHertz(50);
  servo2.setPeriodHertz(50);
  servo1.attach(PIN_SERVO1, 500, 2400);
  servo2.attach(PIN_SERVO2, 500, 2400);
  barrierSet(1, false);
  barrierSet(2, false);

  // BUZZER
  ledcSetup(BUZZER_LEDC_CH, BUZZER_LEDC_FREQ, BUZZER_LEDC_RES);
  ledcAttachPin(PIN_BUZZ, BUZZER_LEDC_CH);
  ledcWriteTone(BUZZER_LEDC_CH, BUZZER_LEDC_FREQ);
  ledcWrite(BUZZER_LEDC_CH, 0);

  // LCD
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.setBacklightPin(3, POSITIVE);
  lcd.begin(16, 2);
  lcd.setBacklight(HIGH);
  lcdLine(0, "Estacion Tren");
  lcdLine(1, "Inicializando..");
  delay(800);
  lcd.clear();

  // ===== WiFi STA =====
  Serial.printf("[WiFi] Conectando a SSID: %s\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("[WiFi] Conectado. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("[WiFi] No se pudo conectar (timeout 15 s). Verifica SSID/clave y 2.4 GHz.");
  }

  // Web
  server.on("/", handleRoot);
  server.on("/adm", handleAdmin);
  server.on("/doc", handleDoc);

  server.on("/manifest.webmanifest", handleManifest);
  server.on("/sw.js", handleSW);
  server.on("/icon-192.png", handleIcon);

  server.on("/api/checkpin", handleCheckPin);
  server.on("/api/status", handleStatus);
  server.on("/api/barrier", handleBarrier);
  server.on("/api/buzzer", handleBuzzer);
  server.on("/api/farol", handleFarol);
  server.on("/api/display", handleDisplay);
  server.on("/api/display/clear", HTTP_POST, handleDisplayClear);

  server.begin();
  Serial.println("[HTTP] Server iniciado.");
}

void loop(){
  server.handleClient();

  irPoll();
  ldrUpdate();
  buzzerUpdate();

  if (!autoBarrier && millis() > ignoreAutoBarrierUntil){ autoBarrier = true; }

  barrierAutoRefresh();
  lcdRefresh();
}
