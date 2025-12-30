# 🚀 Инструкция по загрузке проекта в GitLab

Эта инструкция поможет вам загрузить проект ESP32 Soil Moisture Monitor в GitLab.

## 📋 Предварительные требования

1. **Git установлен** на вашем компьютере
   - Скачать: https://git-scm.com/downloads
   - Проверить установку: `git --version`

2. **Аккаунт на GitLab**
   - Зарегистрируйтесь на https://gitlab.com (если еще нет аккаунта)
   - Или используйте свой собственный GitLab сервер

3. **SSH ключ настроен** (рекомендуется) или используйте HTTPS
   - Инструкция: https://docs.gitlab.com/ee/user/ssh.html

## 🎯 Способ 1: Создание нового репозитория через веб-интерфейс GitLab

### Шаг 1: Создайте новый проект на GitLab

1. Войдите в GitLab: https://gitlab.com
2. Нажмите **"New project"** (Новый проект)
3. Выберите **"Create blank project"** (Создать пустой проект)
4. Заполните информацию:
   - **Project name**: `esp32-soil-moisture-mqtt`
   - **Project slug**: `esp32-soil-moisture-mqtt` (автоматически)
   - **Visibility Level**: Выберите `Private` (приватный) или `Public` (публичный)
   - **Initialize repository with a README**: ❌ **НЕ СТАВЬТЕ ГАЛОЧКУ** (у нас уже есть README)
5. Нажмите **"Create project"**

### Шаг 2: Инициализируйте Git в локальной директории

Откройте терминал (PowerShell, CMD или Git Bash) и выполните:

```bash
# Перейдите в директорию проекта
cd e:\cursor\esp32-soil-moisture-mqtt

# Инициализируйте Git репозиторий
git init

# Добавьте все файлы в staging
git add .

# Создайте первый коммит
git commit -m "Initial commit: ESP32 Soil Moisture Monitor with MQTT"
```

### Шаг 3: Подключите удаленный репозиторий GitLab

Замените `YOUR_USERNAME` на ваше имя пользователя GitLab:

#### Вариант A: Через SSH (рекомендуется)

```bash
git remote add origin git@gitlab.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git
git branch -M main
git push -u origin main
```

#### Вариант B: Через HTTPS

```bash
git remote add origin https://gitlab.com/YOUR_USERNAME/esp32-soil-moisture-mqtt.git
git branch -M main
git push -u origin main
```

При использовании HTTPS вам потребуется ввести логин и пароль (или Personal Access Token).

### Шаг 4: Проверьте загрузку

1. Обновите страницу вашего проекта на GitLab
2. Вы должны увидеть все файлы проекта
3. README.md должен отображаться на главной странице

## 🎯 Способ 2: Использование GitLab CLI (glab)

Если у вас установлен GitLab CLI:

```bash
# Перейдите в директорию проекта
cd e:\cursor\esp32-soil-moisture-mqtt

# Инициализируйте Git
git init
git add .
git commit -m "Initial commit: ESP32 Soil Moisture Monitor with MQTT"

# Создайте репозиторий на GitLab и запушьте
glab repo create esp32-soil-moisture-mqtt --public
git push -u origin main
```

## 🔧 Настройка Git (если еще не настроено)

Перед первым коммитом настройте ваше имя и email:

```bash
git config --global user.name "Ваше Имя"
git config --global user.email "your.email@example.com"
```

## 🔐 Настройка SSH ключа для GitLab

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

### Добавление SSH ключа в GitLab

1. Войдите в GitLab
2. Перейдите в **Settings → SSH Keys** (Настройки → SSH ключи)
3. Вставьте скопированный публичный ключ в поле **"Key"**
4. Добавьте описание (например, "My PC")
5. Нажмите **"Add key"**

### Проверка SSH подключения

```bash
ssh -T git@gitlab.com
```

Должно появиться сообщение: `Welcome to GitLab, @YOUR_USERNAME!`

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

# Отправить на GitLab
git push
```

### Создание веток

```bash
# Создать новую ветку
git checkout -b feature/new-sensor

# Переключиться на ветку
git checkout main

# Отправить ветку на GitLab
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

# Отправить тег на GitLab
git push origin v1.0.0

# Или отправить все теги
git push --tags
```

## 🔄 Клонирование репозитория на другом компьютере

```bash
# SSH
git clone git@gitlab.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git

# HTTPS
git clone https://gitlab.com/YOUR_USERNAME/esp32-soil-moisture-mqtt.git

# Перейти в директорию
cd esp32-soil-moisture-mqtt
```

## 📊 Настройка GitLab CI/CD (опционально)

Создайте файл `.gitlab-ci.yml` в корне проекта для автоматической проверки кода:

```yaml
image: python:3.9

stages:
  - validate

validate_arduino:
  stage: validate
  script:
    - echo "Validating Arduino sketch..."
    - pip install platformio
    - pio check --project-dir .
  only:
    - main
    - merge_requests
```

## 🛡️ Настройка защиты веток

1. Перейдите в **Settings → Repository → Protected branches**
2. Выберите ветку `main`
3. Настройте:
   - **Allowed to merge**: Maintainers
   - **Allowed to push**: No one (используйте Merge Requests)

## 📱 Настройка GitLab Pages (для документации)

Создайте `.gitlab-ci.yml`:

```yaml
pages:
  stage: deploy
  script:
    - mkdir public
    - cp README.md public/index.md
    - cp -r docs public/
  artifacts:
    paths:
      - public
  only:
    - main
```

## 🔗 Полезные ссылки

- [GitLab Documentation](https://docs.gitlab.com/)
- [Git Cheat Sheet](https://education.github.com/git-cheat-sheet-education.pdf)
- [GitLab Flow](https://docs.gitlab.com/ee/topics/gitlab_flow.html)
- [Markdown Guide](https://www.markdownguide.org/)

## ❓ Частые проблемы и решения

### Проблема: "Permission denied (publickey)"

**Решение**: SSH ключ не настроен или не добавлен в GitLab
- Следуйте инструкции по настройке SSH ключа выше

### Проблема: "fatal: remote origin already exists"

**Решение**: Удалите существующий remote и добавьте заново
```bash
git remote remove origin
git remote add origin git@gitlab.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git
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

## 🎉 Готово!

Ваш проект теперь на GitLab! 

Поделитесь ссылкой с другими:
```
https://gitlab.com/YOUR_USERNAME/esp32-soil-moisture-mqtt
```

---

**Примечание**: Не забудьте заменить `YOUR_USERNAME` на ваше реальное имя пользователя GitLab во всех командах!

## 📧 Поддержка

Если возникли проблемы:
1. Проверьте документацию GitLab
2. Создайте issue в проекте
3. Обратитесь в поддержку GitLab

**Удачи с вашим проектом! 🚀**

