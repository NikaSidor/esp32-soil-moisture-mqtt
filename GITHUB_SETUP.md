# 🚀 Инструкция по загрузке проекта в GitHub

Эта инструкция поможет вам загрузить проект ESP32 Soil Moisture Monitor в GitHub.

## 📋 Предварительные требования

1. **Git установлен** на вашем компьютере
   - Скачать: https://git-scm.com/downloads
   - Проверить установку: `git --version`

2. **Аккаунт на GitHub**
   - Зарегистрируйтесь на https://github.com (если еще нет аккаунта)

3. **SSH ключ настроен** (рекомендуется) или используйте HTTPS
   - Инструкция: https://docs.github.com/en/authentication/connecting-to-github-with-ssh

## 🎯 Способ 1: Создание нового репозитория через веб-интерфейс GitHub

### Шаг 1: Создайте новый репозиторий на GitHub

1. Войдите в GitHub: https://github.com
2. Нажмите **"+"** в правом верхнем углу → **"New repository"**
3. Заполните информацию:
   - **Repository name**: `esp32-soil-moisture-mqtt`
   - **Description**: `ESP32 Soil Moisture Monitor with MQTT for Home Assistant`
   - **Visibility**: Выберите `Private` (приватный) или `Public` (публичный)
   - ❌ **НЕ СТАВЬТЕ ГАЛОЧКИ**:
     - ❌ Add a README file (у нас уже есть)
     - ❌ Add .gitignore (у нас уже есть)
     - ❌ Choose a license (у нас уже есть)
4. Нажмите **"Create repository"**

### Шаг 2: Подключите удаленный репозиторий GitHub

Замените `YOUR_USERNAME` на ваше имя пользователя GitHub:

#### Вариант A: Через SSH (рекомендуется)

```bash
cd e:\cursor\esp32-soil-moisture-mqtt
git remote add origin git@github.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git
git branch -M main
git push -u origin main
```

#### Вариант B: Через HTTPS

```bash
cd e:\cursor\esp32-soil-moisture-mqtt
git remote add origin https://github.com/YOUR_USERNAME/esp32-soil-moisture-mqtt.git
git branch -M main
git push -u origin main
```

При использовании HTTPS вам потребуется ввести логин и пароль (или Personal Access Token).

### Шаг 3: Проверьте загрузку

1. Обновите страницу вашего репозитория на GitHub
2. Вы должны увидеть все файлы проекта
3. README.md должен отображаться на главной странице

## 🎯 Способ 2: Использование GitHub CLI (gh)

Если у вас установлен GitHub CLI:

```bash
# Перейдите в директорию проекта
cd e:\cursor\esp32-soil-moisture-mqtt

# Создайте репозиторий на GitHub и запушьте
gh repo create esp32-soil-moisture-mqtt --public --source=. --remote=origin --push
```

## 🔧 Настройка Git (если еще не настроено)

Перед первым коммитом настройте ваше имя и email:

```bash
git config --global user.name "Ваше Имя"
git config --global user.email "your.email@example.com"
```

## 🔐 Настройка SSH ключа для GitHub

### Генерация SSH ключа (если еще нет)

```bash
# Генерация нового SSH ключа
ssh-keygen -t ed25519 -C "your.email@example.com"

# Нажмите Enter для сохранения в стандартное место
# Введите пароль (или оставьте пустым)

# Скопируйте публичный ключ в буфер обмена
# Windows (PowerShell):
Get-Content ~\.ssh\id_ed25519.pub | clip

# Windows (Git Bash):
cat ~/.ssh/id_ed25519.pub | clip

# Linux/Mac:
cat ~/.ssh/id_ed25519.pub | pbcopy
```

### Добавление SSH ключа в GitHub

1. Войдите в GitHub
2. Перейдите в **Settings → SSH and GPG keys** (Настройки → SSH и GPG ключи)
3. Нажмите **"New SSH key"**
4. Вставьте скопированный публичный ключ в поле **"Key"**
5. Добавьте заголовок (например, "My PC")
6. Нажмите **"Add SSH key"**

### Проверка SSH подключения

```bash
ssh -T git@github.com
```

Должно появиться сообщение: `Hi YOUR_USERNAME! You've successfully authenticated...`

## 📝 Дальнейшая работа с репозиторием

### Добавление изменений

```bash
# Проверить статус
git status

# Добавить измененные файлы
git add .

# Или добавить конкретный файл
git add esp32_soil_moisture_mqtt.ino

# Создать коммит
git commit -m "Описание изменений"

# Отправить на GitHub
git push
```

### Создание веток

```bash
# Создать новую ветку
git checkout -b feature/new-sensor

# Переключиться на ветку
git checkout main

# Отправить ветку на GitHub
git push -u origin feature/new-sensor
```

### Просмотр истории

```bash
# Просмотр истории коммитов
git log

# Краткий вид
git log --oneline

# С графом
git log --graph --oneline --all
```

## 🏷️ Создание релизов (тегов)

```bash
# Создать тег для версии
git tag -a v1.0.0 -m "Первый релиз: базовая функциональность"

# Отправить тег на GitHub
git push origin v1.0.0

# Или отправить все теги
git push --tags
```

## 🔄 Клонирование репозитория на другом компьютере

```bash
# SSH
git clone git@github.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git

# HTTPS
git clone https://github.com/YOUR_USERNAME/esp32-soil-moisture-mqtt.git

# Перейти в директорию
cd esp32-soil-moisture-mqtt
```

## 📊 Настройка GitHub Actions (CI/CD)

Создайте файл `.github/workflows/ci.yml` для автоматической проверки:

```yaml
name: CI

on:
  push:
    branches: [ main ]
  pull_request:
    branches: [ main ]

jobs:
  validate:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
      - name: Setup PlatformIO
        uses: platformio/setup-platformio@v1
      - name: Validate code
        run: pio check --project-dir .
```

## 🛡️ Настройка защиты веток

1. Перейдите в **Settings → Branches**
2. Нажмите **"Add rule"**
3. Введите `main` в поле **"Branch name pattern"**
4. Включите:
   - ✅ Require pull request reviews before merging
   - ✅ Require status checks to pass before merging
5. Нажмите **"Create"**

## 📱 Настройка GitHub Pages (для документации)

1. Перейдите в **Settings → Pages**
2. В разделе **"Source"** выберите:
   - Branch: `main`
   - Folder: `/docs` или `/ (root)`
3. Нажмите **"Save"**

Ваша документация будет доступна по адресу:
```
https://YOUR_USERNAME.github.io/esp32-soil-moisture-mqtt/
```

## 🔗 Полезные ссылки

- [GitHub Documentation](https://docs.github.com/)
- [Git Cheat Sheet](https://education.github.com/git-cheat-sheet-education.pdf)
- [GitHub Flow](https://guides.github.com/introduction/flow/)
- [Markdown Guide](https://www.markdownguide.org/)

## ❓ Частые проблемы и решения

### Проблема: "Permission denied (publickey)"

**Решение**: SSH ключ не настроен или не добавлен в GitHub
- Следуйте инструкции по настройке SSH ключа выше

### Проблема: "fatal: remote origin already exists"

**Решение**: Удалите существующий remote и добавьте заново
```bash
git remote remove origin
git remote add origin git@github.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git
```

### Проблема: "Updates were rejected because the remote contains work"

**Решение**: Сначала получите изменения с сервера
```bash
git pull origin main --rebase
git push origin main
```

### Проблема: Большие файлы не загружаются

**Решение**: Используйте Git LFS для больших файлов
```bash
git lfs install
git lfs track "*.bin"
git add .gitattributes
git commit -m "Add Git LFS"
```

### Проблема: "Support for password authentication was removed"

**Решение**: Используйте Personal Access Token вместо пароля
1. GitHub → Settings → Developer settings → Personal access tokens → Tokens (classic)
2. Generate new token (classic)
3. Выберите scopes: `repo`
4. Скопируйте токен и используйте вместо пароля

## 🎉 Готово!

Ваш проект теперь на GitHub! 

Поделитесь ссылкой с другими:
```
https://github.com/YOUR_USERNAME/esp32-soil-moisture-mqtt
```

---

**Примечание**: Не забудьте заменить `YOUR_USERNAME` на ваше реальное имя пользователя GitHub во всех командах!

## 📧 Поддержка

Если возникли проблемы:
1. Проверьте документацию GitHub
2. Создайте issue в проекте
3. Обратитесь в поддержку GitHub

**Удачи с вашим проектом! 🚀**

