# 🎯 НАЧНИТЕ ОТСЮДА!

## 👋 Добро пожаловать в проект ESP32 Soil Moisture Monitor!

Этот файл поможет вам быстро начать работу с проектом.

---

## 📚 Что это за проект?

**ESP32 Soil Moisture Monitor** - это система мониторинга влажности почвы на базе ESP32 с передачей данных по MQTT для интеграции с Home Assistant.

### Основные возможности:
- 🌱 Мониторинг влажности почвы (до 8 датчиков)
- 📡 Передача данных по MQTT
- 🏠 Интеграция с Home Assistant
- 📊 JSON формат данных
- 🔄 Автоматическое переподключение WiFi/MQTT
- 📈 Усреднение показаний для стабильности

---

## 🚀 Быстрый старт (выберите свой путь)

### Путь 1: Я хочу просто запустить проект ⚡

1. **Прочитайте**: [`README.md`](README.md) - главная документация
2. **Настройте WiFi и MQTT** в файле `esp32_soil_moisture_mqtt.ino`
3. **Выполните калибровку** датчиков (см. раздел в README)
4. **Загрузите код** в ESP32 через Arduino IDE
5. **Настройте Home Assistant** используя `home_assistant/config.yaml`

### Путь 2: Я хочу загрузить проект в GitLab 📦

1. **Быстрая инструкция**: [`QUICK_START_GITLAB.md`](QUICK_START_GITLAB.md) - 5 минут
2. **Подробная инструкция**: [`GITLAB_SETUP.md`](GITLAB_SETUP.md) - все детали

### Путь 3: Я хочу изучить проект подробно 📖

1. **Сводка проекта**: [`PROJECT_SUMMARY.md`](PROJECT_SUMMARY.md) - обзор всего проекта
2. **Схема подключения**: [`docs/wiring_diagram.txt`](docs/wiring_diagram.txt)
3. **Калибровка**: [`docs/calibration_data_template.txt`](docs/calibration_data_template.txt)
4. **Устранение проблем**: [`docs/troubleshooting_guide.txt`](docs/troubleshooting_guide.txt)

---

## 📂 Структура файлов проекта

```
📦 esp32-soil-moisture-mqtt/
│
├── 🎯 START_HERE.md                    ← ВЫ ЗДЕСЬ!
├── 📖 README.md                        ← Главная документация
├── 📋 PROJECT_SUMMARY.md               ← Сводка проекта
│
├── ⚡ QUICK_START_GITLAB.md           ← Быстрая загрузка в GitLab (5 мин)
├── 📚 GITLAB_SETUP.md                 ← Подробная инструкция GitLab
│
├── 📄 esp32_soil_moisture_mqtt.ino    ← КОД ДЛЯ ESP32
│
├── 📂 docs/                           ← Документация
│   ├── wiring_diagram.txt            ← Схема подключения
│   ├── calibration_data_template.txt ← Шаблон калибровки
│   └── troubleshooting_guide.txt     ← Решение проблем
│
├── 📂 home_assistant/                 ← Интеграция Home Assistant
│   └── config.yaml                   ← Конфигурация MQTT
│
├── 📂 platformio/                     ← Альтернатива Arduino IDE
│   └── platformio.ini                ← Конфигурация PlatformIO
│
├── 📜 LICENSE                         ← Лицензия MIT
└── 🚫 .gitignore                      ← Git ignore
```

---

## ✅ Чек-лист: Что нужно для запуска

### Аппаратная часть:
- [ ] ESP32 (любая версия)
- [ ] 1-8 датчиков влажности почвы YL-69 (FC-28)
- [ ] Провода для подключения (Dupont или припаянные)
- [ ] USB кабель для программирования
- [ ] Блок питания 5V/2A (для постоянной работы)

### Программная часть:
- [ ] Arduino IDE установлена
- [ ] ESP32 плата добавлена в Arduino IDE
- [ ] Библиотеки установлены (PubSubClient, ArduinoJson)
- [ ] MQTT брокер запущен (Mosquitto на Raspberry Pi или другой)
- [ ] Home Assistant настроен (опционально)

### Настройки:
- [ ] WiFi SSID и пароль
- [ ] IP адрес MQTT брокера
- [ ] Калибровочные данные для датчиков

---

## 🎓 Рекомендуемый порядок действий

### День 1: Подготовка и подключение
1. ✅ Прочитайте `README.md`
2. ✅ Изучите схему подключения в `docs/wiring_diagram.txt`
3. ✅ Подключите датчики к ESP32
4. ✅ Установите необходимые библиотеки

### День 2: Калибровка и настройка
1. ✅ Выполните калибровку датчиков
2. ✅ Настройте WiFi и MQTT в коде
3. ✅ Загрузите код в ESP32
4. ✅ Проверьте работу через Serial Monitor

### День 3: Интеграция
1. ✅ Настройте Home Assistant (если используете)
2. ✅ Проверьте получение данных
3. ✅ Настройте автоматизации
4. ✅ Загрузите проект в GitLab (опционально)

---

## 🆘 Нужна помощь?

### Проблемы с кодом?
→ Смотрите [`docs/troubleshooting_guide.txt`](docs/troubleshooting_guide.txt)

### Проблемы с подключением?
→ Смотрите [`docs/wiring_diagram.txt`](docs/wiring_diagram.txt)

### Проблемы с GitLab?
→ Смотрите [`GITLAB_SETUP.md`](GITLAB_SETUP.md)

### Не нашли ответ?
→ Создайте issue в GitLab репозитории

---

## 📊 Быстрые ссылки

| Что нужно | Куда идти |
|-----------|-----------|
| 🚀 Запустить проект | [`README.md`](README.md) |
| 📦 Загрузить в GitLab | [`QUICK_START_GITLAB.md`](QUICK_START_GITLAB.md) |
| 🔌 Схема подключения | [`docs/wiring_diagram.txt`](docs/wiring_diagram.txt) |
| 🎚️ Калибровка | [`docs/calibration_data_template.txt`](docs/calibration_data_template.txt) |
| 🏠 Home Assistant | [`home_assistant/config.yaml`](home_assistant/config.yaml) |
| 🔧 Проблемы | [`docs/troubleshooting_guide.txt`](docs/troubleshooting_guide.txt) |
| 📋 Обзор проекта | [`PROJECT_SUMMARY.md`](PROJECT_SUMMARY.md) |

---

## 💡 Полезные советы

### Для новичков:
- 📖 Начните с чтения `README.md` полностью
- 🎥 Посмотрите видео про ESP32 и MQTT на YouTube
- 🧪 Сначала протестируйте с 1-2 датчиками
- 📝 Записывайте калибровочные данные на бумаге

### Для опытных:
- ⚡ Используйте PlatformIO вместо Arduino IDE
- 🔄 Настройте CI/CD в GitLab
- 🌐 Добавьте OTA обновления
- 📊 Создайте веб-интерфейс

---

## 🎉 Готовы начать?

### Выберите свой следующий шаг:

1. **Хочу запустить проект** → Откройте [`README.md`](README.md)
2. **Хочу загрузить в GitLab** → Откройте [`QUICK_START_GITLAB.md`](QUICK_START_GITLAB.md)
3. **Хочу изучить подробно** → Откройте [`PROJECT_SUMMARY.md`](PROJECT_SUMMARY.md)

---

## 📞 Контакты и поддержка

- 🐛 **Баги**: Создайте issue в GitLab
- 💡 **Идеи**: Создайте issue с тегом "enhancement"
- 📖 **Документация**: Создайте Merge Request
- ⭐ **Нравится проект?**: Поставьте звезду на GitLab!

---

## 🌟 Следующие шаги после запуска

После того как проект заработает:

1. ✨ Настройте автоматизации в Home Assistant
2. 📊 Создайте красивые графики
3. 📱 Настройте уведомления на телефон
4. 🔄 Добавьте автоматический полив (опционально)
5. 🌐 Поделитесь проектом с друзьями

---

**🚀 Удачи с вашим проектом умного дома!**

**💚 Пусть ваши растения всегда будут здоровыми!**

---

*Создано с ❤️ для сообщества умного дома*

