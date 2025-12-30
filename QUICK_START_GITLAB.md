# ⚡ Быстрый старт: Загрузка в GitLab

## 🎯 Краткая инструкция (5 минут)

### 1️⃣ Создайте проект на GitLab

1. Откройте https://gitlab.com
2. Нажмите **"New project"** → **"Create blank project"**
3. Введите название: `esp32-soil-moisture-mqtt`
4. Выберите видимость: **Private** или **Public**
5. ❌ **НЕ СТАВЬТЕ** галочку "Initialize repository with a README"
6. Нажмите **"Create project"**

### 2️⃣ Скопируйте URL репозитория

На странице проекта скопируйте URL (выберите SSH или HTTPS):

**SSH** (рекомендуется):
```
git@gitlab.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git
```

**HTTPS**:
```
https://gitlab.com/YOUR_USERNAME/esp32-soil-moisture-mqtt.git
```

### 3️⃣ Выполните команды

Откройте терминал и выполните:

```bash
# Перейдите в директорию проекта
cd e:\cursor\esp32-soil-moisture-mqtt

# Переименуйте ветку в main (если нужно)
git branch -M main

# Добавьте удаленный репозиторий (замените YOUR_USERNAME!)
git remote add origin git@gitlab.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git

# Отправьте код на GitLab
git push -u origin main
```

### 4️⃣ Готово! 🎉

Обновите страницу проекта на GitLab - все файлы загружены!

---

## 🔐 Если используете SSH (первый раз)

### Быстрая настройка SSH ключа:

```bash
# 1. Генерация ключа
ssh-keygen -t ed25519 -C "your.email@example.com"

# 2. Копирование ключа (Windows PowerShell)
Get-Content ~\.ssh\id_ed25519.pub | clip

# 3. Добавьте ключ в GitLab:
# https://gitlab.com/-/profile/keys
```

---

## 📝 Если используете HTTPS

При первом push вас попросят ввести:
- **Username**: ваш логин GitLab
- **Password**: используйте **Personal Access Token** (не пароль!)

### Создание Personal Access Token:

1. GitLab → Settings → Access Tokens
2. Name: `My PC`
3. Scopes: ✅ `write_repository`
4. Нажмите **"Create personal access token"**
5. Скопируйте токен и используйте вместо пароля

---

## 🆘 Проблемы?

### "Permission denied (publickey)"
→ Настройте SSH ключ (см. выше)

### "remote origin already exists"
```bash
git remote remove origin
git remote add origin ВАША_ССЫЛКА
```

### "Updates were rejected"
```bash
git pull origin main --rebase
git push origin main
```

---

## 📚 Подробная инструкция

Смотрите полную инструкцию в файле [`GITLAB_SETUP.md`](GITLAB_SETUP.md)

---

**Ваш проект готов к работе на GitLab! 🚀**

