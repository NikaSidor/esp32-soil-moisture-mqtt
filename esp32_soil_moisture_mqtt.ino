/*
 * ESP32 - Система мониторинга влажности почвы с MQTT
 * 
 * Описание: Опрос 8 датчиков влажности почвы YL-69 (FC-28) и 
 *           передача данных по MQTT для интеграции с Home Assistant
 * 
 * Автор: Создано для проекта умного дома
 * Дата: 2025
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// ============================================================================
// НАСТРОЙКИ WiFi
// ============================================================================
const char* WIFI_SSID = "YOUR_WIFI_SSID";           // Имя WiFi сети
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";   // Пароль WiFi

// ============================================================================
// НАСТРОЙКИ MQTT
// ============================================================================
const char* MQTT_BROKER = "192.168.1.173";          // IP адрес MQTT брокера
const int MQTT_PORT = 1883;                         // Порт MQTT брокера
const char* MQTT_CLIENT_ID = "ESP32_SoilMoisture";  // ID клиента
// const char* MQTT_USER = "username";              // Логин (закомментировано - анонимный доступ)
// const char* MQTT_PASSWORD = "password";          // Пароль (закомментировано)

// ============================================================================
// НАСТРОЙКИ ДАТЧИКОВ
// ============================================================================
const int NUM_SENSORS = 8;                          // Количество датчиков
const int SENSOR_READINGS = 5;                      // Количество измерений для усреднения
const unsigned long SENSOR_INTERVAL = 2000;         // Интервал опроса (мс)
const float PUBLISH_THRESHOLD = 5.0;                // Порог изменения для публикации (%)

// ============================================================================
// НАСТРОЙКИ ИНДИКАЦИИ
// ============================================================================
const int LED_PIN = 2;                              // Встроенный светодиод ESP32
const int LED_BLINK_INTERVAL = 500;                 // Интервал мигания при подключении

// ============================================================================
// СТРУКТУРА ДАННЫХ ДАТЧИКА
// ============================================================================
struct SoilSensor {
  int pin;                    // GPIO пин для подключения
  int rawValue;               // Текущее raw значение ADC
  float moisturePercent;      // Влажность в процентах
  float lastPublished;        // Последнее опубликованное значение
  int calibMin;               // Минимальное значение (сухая почва)
  int calibMax;               // Максимальное значение (влажная почва)
  String name;                // Название датчика
  bool valid;                 // Флаг валидности показаний
};

// ============================================================================
// МАССИВ ДАТЧИКОВ
// ============================================================================
SoilSensor sensors[NUM_SENSORS] = {
  {32, 0, 0, -100, 4095, 1500, "Sensor_1", true},   // GPIO32
  {33, 0, 0, -100, 4095, 1500, "Sensor_2", true},   // GPIO33
  {34, 0, 0, -100, 4095, 1500, "Sensor_3", true},   // GPIO34
  {35, 0, 0, -100, 4095, 1500, "Sensor_4", true},   // GPIO35
  {36, 0, 0, -100, 4095, 1500, "Sensor_5", true},   // GPIO36 (VP)
  {39, 0, 0, -100, 4095, 1500, "Sensor_6", true},   // GPIO39 (VN)
  {25, 0, 0, -100, 4095, 1500, "Sensor_7", true},   // GPIO25
  {26, 0, 0, -100, 4095, 1500, "Sensor_8", true}    // GPIO26
};

// ============================================================================
// ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// ============================================================================
WiFiClient espClient;
PubSubClient mqttClient(espClient);
unsigned long lastSensorRead = 0;
unsigned long lastReconnectAttempt = 0;
unsigned long lastLedToggle = 0;
bool ledState = false;

// ============================================================================
// ФУНКЦИЯ: Инициализация Serial порта
// ============================================================================
void setupSerial() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n\n===========================================");
  Serial.println("ESP32 - Система мониторинга влажности почвы");
  Serial.println("===========================================\n");
}

// ============================================================================
// ФУНКЦИЯ: Инициализация GPIO пинов
// ============================================================================
void setupPins() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Настройка аналоговых пинов
  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(sensors[i].pin, INPUT);
    analogSetPinAttenuation(sensors[i].pin, ADC_11db); // 0-3.3V диапазон
  }
  
  Serial.println("✓ GPIO пины настроены");
}

// ============================================================================
// ФУНКЦИЯ: Подключение к WiFi
// ============================================================================
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }
  
  Serial.println("\n--- Подключение к WiFi ---");
  Serial.print("SSID: ");
  Serial.println(WIFI_SSID);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // Мигание светодиодом
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi подключен!");
    Serial.print("IP адрес: ");
    Serial.println(WiFi.localIP());
    Serial.print("Сила сигнала: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    digitalWrite(LED_PIN, HIGH);
  } else {
    Serial.println("\n✗ Не удалось подключиться к WiFi");
    digitalWrite(LED_PIN, LOW);
  }
}

// ============================================================================
// ФУНКЦИЯ: Подключение к MQTT брокеру
// ============================================================================
bool connectMQTT() {
  if (mqttClient.connected()) {
    return true;
  }
  
  Serial.println("\n--- Подключение к MQTT брокеру ---");
  Serial.print("Брокер: ");
  Serial.print(MQTT_BROKER);
  Serial.print(":");
  Serial.println(MQTT_PORT);
  
  // Попытка подключения (анонимный доступ)
  if (mqttClient.connect(MQTT_CLIENT_ID)) {
    Serial.println("✓ MQTT подключен!");
    
    // Публикация статуса подключения
    String statusTopic = "homeassistant/sensor/esp32_soil_moisture/status";
    mqttClient.publish(statusTopic.c_str(), "online", true);
    
    digitalWrite(LED_PIN, HIGH);
    return true;
  } else {
    Serial.print("✗ Ошибка подключения MQTT, код: ");
    Serial.println(mqttClient.state());
    digitalWrite(LED_PIN, LOW);
    return false;
  }
}

// ============================================================================
// ФУНКЦИЯ: Чтение raw значения с датчика с усреднением
// ============================================================================
int readSensorRaw(int pin) {
  long sum = 0;
  int validReadings = 0;
  
  for (int i = 0; i < SENSOR_READINGS; i++) {
    int value = analogRead(pin);
    
    // Проверка на валидность (исключение явно некорректных значений)
    if (value >= 0 && value <= 4095) {
      sum += value;
      validReadings++;
    }
    
    delay(10); // Небольшая задержка между измерениями
  }
  
  if (validReadings > 0) {
    return sum / validReadings;
  } else {
    return -1; // Ошибка чтения
  }
}

// ============================================================================
// ФУНКЦИЯ: Преобразование raw значения в проценты влажности
// ============================================================================
float convertToPercent(int rawValue, int calibMin, int calibMax) {
  // Инверсия: меньшее значение ADC = больше влажности
  // calibMin (сухая почва) = 4095, calibMax (влажная почва) = 1500
  
  if (rawValue <= calibMax) {
    return 100.0; // Максимальная влажность
  }
  if (rawValue >= calibMin) {
    return 0.0; // Минимальная влажность
  }
  
  // Линейная интерполяция
  float percent = 100.0 - ((float)(rawValue - calibMax) / (calibMin - calibMax) * 100.0);
  
  // Ограничение диапазона 0-100%
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;
  
  return percent;
}

// ============================================================================
// ФУНКЦИЯ: Чтение всех датчиков
// ============================================================================
void readAllSensors() {
  Serial.println("\n========== Чтение датчиков ==========");
  
  for (int i = 0; i < NUM_SENSORS; i++) {
    // Чтение raw значения с усреднением
    int rawValue = readSensorRaw(sensors[i].pin);
    
    if (rawValue >= 0) {
      sensors[i].rawValue = rawValue;
      sensors[i].moisturePercent = convertToPercent(
        rawValue, 
        sensors[i].calibMin, 
        sensors[i].calibMax
      );
      sensors[i].valid = true;
      
      // Проверка на выбросы (разумные пределы)
      if (sensors[i].moisturePercent < 0 || sensors[i].moisturePercent > 100) {
        sensors[i].valid = false;
      }
    } else {
      sensors[i].valid = false;
    }
    
    // Вывод в Serial Monitor
    Serial.print(sensors[i].name);
    Serial.print(" (GPIO");
    Serial.print(sensors[i].pin);
    Serial.print("): ");
    
    if (sensors[i].valid) {
      Serial.print(sensors[i].moisturePercent, 1);
      Serial.print("% (RAW: ");
      Serial.print(sensors[i].rawValue);
      Serial.println(")");
    } else {
      Serial.println("ОШИБКА ЧТЕНИЯ");
    }
  }
  
  Serial.println("=====================================");
}

// ============================================================================
// ФУНКЦИЯ: Публикация данных в MQTT
// ============================================================================
void publishSensorData() {
  if (!mqttClient.connected()) {
    return;
  }
  
  for (int i = 0; i < NUM_SENSORS; i++) {
    // Проверка валидности показаний
    if (!sensors[i].valid) {
      continue;
    }
    
    // Проверка порога изменения (избегаем лишних публикаций)
    float change = abs(sensors[i].moisturePercent - sensors[i].lastPublished);
    if (change < PUBLISH_THRESHOLD && sensors[i].lastPublished != -100) {
      continue; // Изменение слишком маленькое
    }
    
    // Формирование топика для Home Assistant
    String topic = "homeassistant/sensor/esp32_soil_moisture_" + String(i + 1) + "/state";
    
    // Создание JSON payload
    StaticJsonDocument<256> doc;
    doc["moisture"] = round(sensors[i].moisturePercent * 10) / 10.0; // Округление до 0.1%
    doc["raw"] = sensors[i].rawValue;
    doc["sensor_id"] = i + 1;
    doc["name"] = sensors[i].name;
    doc["timestamp"] = millis();
    doc["unit"] = "%";
    
    String jsonPayload;
    serializeJson(doc, jsonPayload);
    
    // Публикация данных
    if (mqttClient.publish(topic.c_str(), jsonPayload.c_str())) {
      Serial.print("✓ MQTT опубликовано: ");
      Serial.print(topic);
      Serial.print(" -> ");
      Serial.println(jsonPayload);
      
      sensors[i].lastPublished = sensors[i].moisturePercent;
    } else {
      Serial.print("✗ Ошибка публикации: ");
      Serial.println(topic);
    }
  }
}

// ============================================================================
// ФУНКЦИЯ: Режим калибровки (вывод raw значений)
// ============================================================================
void calibrationMode() {
  Serial.println("\n");
  Serial.println("╔════════════════════════════════════════════╗");
  Serial.println("║    РЕЖИМ КАЛИБРОВКИ ДАТЧИКОВ              ║");
  Serial.println("╚════════════════════════════════════════════╝");
  Serial.println("\nИнструкция:");
  Serial.println("1. Поместите датчики в СУХУЮ почву");
  Serial.println("2. Запишите максимальные RAW значения (calibMin)");
  Serial.println("3. Поместите датчики в ВЛАЖНУЮ почву");
  Serial.println("4. Запишите минимальные RAW значения (calibMax)");
  Serial.println("5. Обновите значения в коде в массиве sensors[]");
  Serial.println("\nЧтение raw значений каждые 2 секунды...\n");
  
  while (true) {
    Serial.println("--- RAW значения ---");
    for (int i = 0; i < NUM_SENSORS; i++) {
      int rawValue = readSensorRaw(sensors[i].pin);
      Serial.print(sensors[i].name);
      Serial.print(" (GPIO");
      Serial.print(sensors[i].pin);
      Serial.print("): ");
      Serial.println(rawValue);
    }
    Serial.println();
    delay(2000);
  }
}

// ============================================================================
// ФУНКЦИЯ: Индикация статуса светодиодом
// ============================================================================
void updateStatusLed() {
  // Постоянное свечение - все OK
  if (WiFi.status() == WL_CONNECTED && mqttClient.connected()) {
    digitalWrite(LED_PIN, HIGH);
    return;
  }
  
  // Мигание - проблемы с подключением
  unsigned long currentMillis = millis();
  if (currentMillis - lastLedToggle >= LED_BLINK_INTERVAL) {
    lastLedToggle = currentMillis;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}

// ============================================================================
// ФУНКЦИЯ: Обработка переподключений
// ============================================================================
void handleReconnections() {
  unsigned long currentMillis = millis();
  
  // Проверка WiFi
  if (WiFi.status() != WL_CONNECTED) {
    if (currentMillis - lastReconnectAttempt >= 10000) { // Раз в 10 секунд
      lastReconnectAttempt = currentMillis;
      Serial.println("\n⚠ WiFi отключен, попытка переподключения...");
      connectWiFi();
    }
    return;
  }
  
  // Проверка MQTT
  if (!mqttClient.connected()) {
    if (currentMillis - lastReconnectAttempt >= 5000) { // Раз в 5 секунд
      lastReconnectAttempt = currentMillis;
      Serial.println("\n⚠ MQTT отключен, попытка переподключения...");
      connectMQTT();
    }
  }
}

// ============================================================================
// SETUP - Начальная настройка
// ============================================================================
void setup() {
  // Инициализация Serial порта
  setupSerial();
  
  // РЕЖИМ КАЛИБРОВКИ - раскомментируйте для калибровки датчиков
  // calibrationMode(); // Эта функция работает в бесконечном цикле
  
  // Настройка GPIO
  setupPins();
  
  // Подключение к WiFi
  connectWiFi();
  
  // Настройка MQTT клиента
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setKeepAlive(60);
  mqttClient.setSocketTimeout(30);
  
  // Подключение к MQTT брокеру
  connectMQTT();
  
  Serial.println("\n✓ Система готова к работе!\n");
  
  // Первое чтение датчиков
  readAllSensors();
  publishSensorData();
}

// ============================================================================
// LOOP - Основной цикл программы
// ============================================================================
void loop() {
  unsigned long currentMillis = millis();
  
  // Обработка MQTT клиента
  if (mqttClient.connected()) {
    mqttClient.loop();
  }
  
  // Обработка переподключений
  handleReconnections();
  
  // Индикация статуса
  updateStatusLed();
  
  // Чтение датчиков с заданным интервалом
  if (currentMillis - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = currentMillis;
    
    // Чтение всех датчиков
    readAllSensors();
    
    // Публикация данных в MQTT
    publishSensorData();
  }
  
  // Небольшая задержка для стабильности
  delay(10);
}

