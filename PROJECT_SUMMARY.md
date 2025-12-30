# 📦 ESP32 Soil Moisture Monitor - Сводка проекта

## 📁 Структура проекта

```
esp32-soil-moisture-mqtt/
│
├── 📄 esp32_soil_moisture_mqtt.ino    # Основной код Arduino для ESP32
│
├── 📖 README.md                        # Главная документация проекта
├── ⚡ QUICK_START_GITLAB.md           # Быстрая инструкция по загрузке в GitLab
├── 📚 GITLAB_SETUP.md                 # Подробная инструкция по работе с GitLab
├── 📋 PROJECT_SUMMARY.md              # Этот файл - сводка проекта
├── 📜 LICENSE                         # Лицензия MIT
├── 🚫 .gitignore                      # Git ignore файл
│
├── 📂 docs/                           # Документация
│   ├── wiring_diagram.txt            # Схема подключения датчиков
│   ├── calibration_data_template.txt # Шаблон для калибровки
│   └── troubleshooting_guide.txt     # Руководство по устранению неполадок
│
├── 📂 home_assistant/                 # Интеграция с Home Assistant
│   └── config.yaml                   # Конфигурация MQTT сенсоров
│
└── 📂 platformio/                     # Альтернатива Arduino IDE
    └── platformio.ini                # Конфигурация PlatformIO
```

## 🎯 Основные возможности

### Аппаратная часть
- ✅ ESP32 микроконтроллер
- ✅ 8 аналоговых датчиков влажности почвы YL-69 (FC-28)
- ✅ Подключение через GPIO: 32, 33, 34, 35, 36, 39, 25, 26
- ✅ Индикация статуса встроенным светодиодом (GPIO2)

### Программная часть
- ✅ WiFi подключение с автоматическим переподключением
- ✅ MQTT клиент для передачи данных
- ✅ Усреднение показаний (5 измерений)
- ✅ Индивидуальная калибровка каждого датчика
- ✅ Фильтрация выбросов и проверка валидности
- ✅ Интеллектуальная публикация (только при изменении >5%)
- ✅ JSON формат данных
- ✅ Режим калибровки датчиков
- ✅ Подробный вывод в Serial Monitor

### Интеграция
- ✅ Home Assistant (готовая конфигурация)
- ✅ n8n (через MQTT)
- ✅ Любые системы с поддержкой MQTT

## 📊 Технические характеристики

| Параметр | Значение |
|----------|----------|
| Микроконтроллер | ESP32 |
| Напряжение питания | 3.3V / 5V |
| АЦП разрядность | 12 бит (0-4095) |
| Количество датчиков | 8 (настраивается) |
| Частота опроса | 2 секунды (настраивается) |
| Протокол связи | MQTT 3.1.1 |
| WiFi | 802.11 b/g/n (2.4 GHz) |
| Потребление | ~250-400 mA |

## 🔧 Необходимые библиотеки

1. **WiFi** - встроена в ESP32
2. **PubSubClient** v2.8.0+ by Nick O'Leary
3. **ArduinoJson** v6.x by Benoit Blanchon

## 📝 Быстрый старт

### 1. Настройка кода

```cpp
// В файле esp32_soil_moisture_mqtt.ino измените:
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* MQTT_BROKER = "192.168.1.173";
```

### 2. Калибровка датчиков

1. Раскомментируйте `calibrationMode();` в `setup()`
2. Загрузите код в ESP32
3. Запишите значения для сухой и влажной почвы
4. Обновите массив `sensors[]`

### 3. Загрузка в ESP32

1. Arduino IDE → Инструменты → Плата → ESP32 Dev Module
2. Выберите COM порт
3. Нажмите "Загрузить"

### 4. Интеграция с Home Assistant

Скопируйте конфигурацию из `home_assistant/config.yaml` в ваш `configuration.yaml`

## 📡 MQTT Топики

### Публикация данных

```
homeassistant/sensor/esp32_soil_moisture_1/state
homeassistant/sensor/esp32_soil_moisture_2/state
...
homeassistant/sensor/esp32_soil_moisture_8/state
```

### Статус подключения

```
homeassistant/sensor/esp32_soil_moisture/status
```

### Формат сообщения (JSON)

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

## 🚀 Загрузка в GitLab

### Быстрый способ (5 минут)

Смотрите файл [`QUICK_START_GITLAB.md`](QUICK_START_GITLAB.md)

### Подробная инструкция

Смотрите файл [`GITLAB_SETUP.md`](GITLAB_SETUP.md)

### Команды для загрузки

```bash
cd e:\cursor\esp32-soil-moisture-mqtt
git branch -M main
git remote add origin git@gitlab.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git
git push -u origin main
```

## 🎓 Документация

| Файл | Описание |
|------|----------|
| `README.md` | Главная документация проекта |
| `docs/wiring_diagram.txt` | Схема подключения датчиков к ESP32 |
| `docs/calibration_data_template.txt` | Шаблон для записи калибровочных данных |
| `docs/troubleshooting_guide.txt` | Решение распространенных проблем |
| `home_assistant/config.yaml` | Конфигурация для Home Assistant |
| `platformio/platformio.ini` | Конфигурация для PlatformIO |
| `GITLAB_SETUP.md` | Инструкция по загрузке в GitLab |
| `QUICK_START_GITLAB.md` | Быстрая инструкция для GitLab |

## 🔍 Устранение неполадок

### Частые проблемы

| Проблема | Решение |
|----------|---------|
| Датчики показывают 0% или 100% | Требуется калибровка |
| Не подключается к WiFi | Проверьте SSID/пароль, используйте 2.4 GHz |
| Не подключается к MQTT | Проверьте IP брокера и что он запущен |
| Нестабильные показания | Увеличьте SENSOR_READINGS до 10 |
| GPIO25/26 не работают | ADC2 не работает с WiFi, используйте ADC1 |

Полное руководство: [`docs/troubleshooting_guide.txt`](docs/troubleshooting_guide.txt)

## 🎨 Настройка параметров

### Количество датчиков

```cpp
const int NUM_SENSORS = 6;  // Измените на нужное количество
```

### Интервал опроса

```cpp
const unsigned long SENSOR_INTERVAL = 5000;  // 5 секунд
```

### Порог публикации

```cpp
const float PUBLISH_THRESHOLD = 10.0;  // Публиковать при изменении >10%
```

### Количество усреднений

```cpp
const int SENSOR_READINGS = 10;  // 10 измерений
```

## 💡 Индикация статуса

| Светодиод | Статус |
|-----------|--------|
| 🟢 Постоянно горит | WiFi и MQTT подключены, все работает |
| 🔴 Мигает | Проблемы с подключением |
| ⚫ Не горит | Ошибка инициализации |

## 📦 Зависимости

### Arduino IDE

```
Инструменты → Управление библиотеками:
- PubSubClient (2.8.0+)
- ArduinoJson (6.x)
```

### PlatformIO

```ini
lib_deps = 
    knolleary/PubSubClient @ ^2.8.0
    bblanchon/ArduinoJson @ ^6.21.3
```

## 🌟 Возможности расширения

### Планируемые функции

- [ ] OTA обновления (Over-The-Air)
- [ ] Веб-интерфейс для настройки
- [ ] Deep Sleep режим для экономии энергии
- [ ] Поддержка емкостных датчиков
- [ ] Автоматическая калибровка
- [ ] Графики на веб-странице
- [ ] Поддержка нескольких MQTT брокеров
- [ ] Telegram уведомления

## 📄 Лицензия

Проект распространяется под лицензией **MIT**. См. файл [LICENSE](LICENSE)

## 👥 Автор

Проект создан для системы умного дома с интеграцией Home Assistant.

**Год**: 2025

## 🤝 Вклад в проект

Вклад приветствуется! Пожалуйста:

1. Форкните репозиторий на GitLab
2. Создайте ветку (`git checkout -b feature/AmazingFeature`)
3. Закоммитьте изменения (`git commit -m 'Add AmazingFeature'`)
4. Запушьте ветку (`git push origin feature/AmazingFeature`)
5. Откройте Merge Request

## 📧 Поддержка

- 🐛 **Баги**: Создайте issue в GitLab
- 💡 **Идеи**: Создайте issue с тегом "enhancement"
- 📖 **Документация**: Создайте Merge Request

## 🔗 Полезные ссылки

- [ESP32 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [MQTT Protocol](https://mqtt.org/)
- [Home Assistant](https://www.home-assistant.io/)
- [PubSubClient Library](https://github.com/knolleary/pubsubclient)
- [ArduinoJson Library](https://arduinojson.org/)
- [GitLab Documentation](https://docs.gitlab.com/)

## 📊 Статистика проекта

- **Строк кода**: ~460
- **Файлов**: 11
- **Документация**: 4 файла
- **Языки**: C++ (Arduino), YAML, Markdown
- **Размер**: ~100 KB

## 🎉 Благодарности

Спасибо сообществу:
- ESP32 Community
- Home Assistant Community
- Arduino Community
- GitLab

---

**⭐ Если проект был полезен, поставьте звезду на GitLab!**

**🚀 Удачи с вашим умным садом!**

