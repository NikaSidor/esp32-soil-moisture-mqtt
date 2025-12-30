# ESP32 - Система мониторинга влажности почвы с MQTT

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform: ESP32](https://img.shields.io/badge/Platform-ESP32-blue.svg)](https://www.espressif.com/en/products/socs/esp32)
[![MQTT](https://img.shields.io/badge/Protocol-MQTT-orange.svg)](https://mqtt.org/)

## 📋 Описание проекта

Этот проект реализует систему мониторинга влажности почвы на базе ESP32 с передачей данных по MQTT протоколу для интеграции с Home Assistant и n8n.

## ✨ Характеристики

- ✅ Поддержка 8 аналоговых датчиков влажности почвы YL-69 (FC-28)
- ✅ Автоматическое переподключение WiFi и MQTT при потере связи
- ✅ Усреднение показаний (5 измерений) для стабильности
- ✅ Калибровка каждого датчика (min/max значения)
- ✅ Фильтрация выбросов и проверка валидности данных
- ✅ Интеллектуальная публикация (только при изменении >5%)
- ✅ JSON формат данных для Home Assistant
- ✅ Индикация статуса подключения светодиодом
- ✅ Подробный вывод в Serial Monitor
- ✅ Режим калибровки датчиков

## 📦 Требуемые библиотеки

Установите следующие библиотеки через Arduino IDE (Скетч → Подключить библиотеку → Управление библиотеками):

1. **WiFi** (встроена в ESP32)
2. **PubSubClient** by Nick O'Leary (версия 2.8.0 или выше)
3. **ArduinoJson** by Benoit Blanchon (версия 6.x)

## 🔌 Схема подключения

### Датчики влажности почвы YL-69 (FC-28)

| Датчик  | GPIO Pin ESP32 | Описание                |
|---------|----------------|-------------------------|
| Sensor 1| GPIO32         | Аналоговый вход         |
| Sensor 2| GPIO33         | Аналоговый вход         |
| Sensor 3| GPIO34         | Аналоговый вход (только вход) |
| Sensor 4| GPIO35         | Аналоговый вход (только вход) |
| Sensor 5| GPIO36 (VP)    | Аналоговый вход (только вход) |
| Sensor 6| GPIO39 (VN)    | Аналоговый вход (только вход) |
| Sensor 7| GPIO25         | Аналоговый вход         |
| Sensor 8| GPIO26         | Аналоговый вход         |

### Подключение каждого датчика

- **VCC** → 3.3V ESP32
- **GND** → GND ESP32
- **A0** → соответствующий GPIO пин (см. таблицу выше)

⚠️ **ВАЖНО**: Пины GPIO34-39 могут работать только на вход (input only)

Подробная схема подключения: [`docs/wiring_diagram.txt`](docs/wiring_diagram.txt)

## 🚀 Быстрый старт

### 1. Настройка WiFi

Откройте файл `esp32_soil_moisture_mqtt.ino` и измените следующие строки:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_SSID";           // Имя вашей WiFi сети
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";   // Пароль WiFi
```

### 2. Настройка MQTT

MQTT брокер уже настроен на `192.168.1.173:1883` с анонимным доступом. 

Если нужна авторизация, раскомментируйте и заполните:

```cpp
const char* MQTT_USER = "username";              // Логин
const char* MQTT_PASSWORD = "password";          // Пароль
```

### 3. Калибровка датчиков

**Это критически важный шаг для точных измерений!**

Подробная инструкция: [`docs/calibration_data_template.txt`](docs/calibration_data_template.txt)

#### Процесс калибровки:

1. Раскомментируйте строку в функции `setup()`:
   ```cpp
   calibrationMode(); // Эта функция работает в бесконечном цикле
   ```

2. Загрузите скетч в ESP32

3. Откройте Serial Monitor (115200 baud)

4. **Сухая почва**: Поместите все датчики в сухую почву и запишите **МАКСИМАЛЬНЫЕ** RAW значения для каждого датчика (обычно 3500-4095)

5. **Влажная почва**: Поместите датчики в очень влажную почву и запишите **МИНИМАЛЬНЫЕ** RAW значения (обычно 1200-1800)

6. Обновите значения калибровки в массиве `sensors[]`:
   ```cpp
   SoilSensor sensors[NUM_SENSORS] = {
     {32, 0, 0, -100, 3850, 1450, "Sensor_1", true},  // calibMin, calibMax
     {33, 0, 0, -100, 3920, 1520, "Sensor_2", true},
     // ... и т.д.
   };
   ```

7. Закомментируйте обратно `calibrationMode();` и загрузите скетч снова

### 4. Загрузка в ESP32

1. Подключите ESP32 к компьютеру
2. Выберите правильную плату: **Инструменты → Плата → ESP32 Dev Module**
3. Выберите COM порт
4. Нажмите "Загрузить"

### 5. Мониторинг

Откройте Serial Monitor (115200 baud) для просмотра:
- Статус подключения WiFi и MQTT
- Показания всех датчиков в реальном времени
- Информацию о публикации в MQTT

## 📡 Формат MQTT сообщений

### Топики

Данные публикуются в следующие топики:

```
homeassistant/sensor/esp32_soil_moisture_1/state
homeassistant/sensor/esp32_soil_moisture_2/state
...
homeassistant/sensor/esp32_soil_moisture_8/state
```

### Payload (JSON)

```json
{
  "moisture": 45.3,
  "raw": 2847,
  "sensor_id": 1,
  "name": "Sensor_1",
  "timestamp": 125430,
  "unit": "%"
}
```

## 🏠 Интеграция с Home Assistant

Готовая конфигурация для Home Assistant находится в файле [`home_assistant/config.yaml`](home_assistant/config.yaml)

### Автоматическая конфигурация (рекомендуется)

Добавьте в ваш `configuration.yaml`:

```yaml
mqtt:
  sensor:
    - name: "Soil Moisture 1"
      state_topic: "homeassistant/sensor/esp32_soil_moisture_1/state"
      value_template: "{{ value_json.moisture }}"
      unit_of_measurement: "%"
      device_class: moisture
      icon: mdi:water-percent
      json_attributes_topic: "homeassistant/sensor/esp32_soil_moisture_1/state"
    
    # Повторите для всех 8 датчиков
```

## ⚙️ Настройка параметров

### Изменение количества датчиков

```cpp
const int NUM_SENSORS = 6; // Например, для 6 датчиков
```

### Изменение интервала опроса

```cpp
const unsigned long SENSOR_INTERVAL = 5000; // 5 секунд
```

### Изменение порога публикации

```cpp
const float PUBLISH_THRESHOLD = 10.0; // Публиковать при изменении >10%
```

### Изменение количества усреднений

```cpp
const int SENSOR_READINGS = 10; // 10 измерений для усреднения
```

## 💡 Индикация статуса

| Светодиод     | Статус                                    |
|---------------|-------------------------------------------|
| Постоянно ON  | WiFi и MQTT подключены, все работает     |
| Мигает        | Проблемы с подключением WiFi или MQTT    |
| OFF           | Ошибка инициализации                     |

## 🔧 Устранение неполадок

Полное руководство по устранению неполадок: [`docs/troubleshooting_guide.txt`](docs/troubleshooting_guide.txt)

### Частые проблемы:

- **Датчики показывают 0% или 100%** - Требуется калибровка
- **Не подключается к WiFi** - Проверьте SSID/пароль, используйте 2.4 GHz
- **Не подключается к MQTT** - Проверьте IP брокера и что он запущен
- **Нестабильные показания** - Увеличьте количество усреднений

## 📁 Структура проекта

```
esp32-soil-moisture-mqtt/
├── esp32_soil_moisture_mqtt.ino    # Основной код Arduino
├── README.md                        # Этот файл
├── LICENSE                          # Лицензия MIT
├── .gitignore                       # Git ignore файл
├── docs/                            # Документация
│   ├── wiring_diagram.txt          # Схема подключения
│   ├── calibration_data_template.txt  # Шаблон калибровки
│   └── troubleshooting_guide.txt   # Устранение неполадок
├── home_assistant/                  # Конфигурация Home Assistant
│   └── config.yaml                 # MQTT сенсоры и автоматизации
└── platformio/                      # PlatformIO конфигурация
    └── platformio.ini              # Альтернатива Arduino IDE
```

## 🛠 Технические характеристики

- **Микроконтроллер**: ESP32
- **Напряжение питания**: 3.3V
- **АЦП разрядность**: 12 бит (0-4095)
- **Количество каналов**: 8
- **Частота опроса**: Настраиваемая (по умолчанию 2 сек)
- **Протокол**: MQTT 3.1.1
- **WiFi**: 802.11 b/g/n (2.4 GHz)

## 📝 Лицензия

Этот проект распространяется под лицензией MIT. См. файл [LICENSE](LICENSE) для подробностей.

## 👥 Автор

Проект создан для системы умного дома с интеграцией Home Assistant.

**Дата**: 2025

## 🤝 Вклад в проект

Вклад в проект приветствуется! Пожалуйста:

1. Форкните репозиторий
2. Создайте ветку для вашей функции (`git checkout -b feature/AmazingFeature`)
3. Закоммитьте изменения (`git commit -m 'Add some AmazingFeature'`)
4. Запушьте в ветку (`git push origin feature/AmazingFeature`)
5. Откройте Pull Request

## 📧 Поддержка

Для вопросов и предложений создайте issue в репозитории проекта.

## 🔗 Полезные ссылки

- [ESP32 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [MQTT Protocol](https://mqtt.org/)
- [Home Assistant](https://www.home-assistant.io/)
- [PubSubClient Library](https://github.com/knolleary/pubsubclient)
- [ArduinoJson Library](https://arduinojson.org/)

---

⭐ Если проект был полезен, поставьте звезду на GitLab!

