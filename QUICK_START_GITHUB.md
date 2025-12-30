# ⚡ Быстрый старт: Загрузка в GitHub

## 🎯 Краткая инструкция (5 минут)

### 1️⃣ Создайте репозиторий на GitHub

1. Откройте https://github.com
2. Нажмите **"+"** → **"New repository"**
3. Введите название: `esp32-soil-moisture-mqtt`
4. Выберите видимость: **Private** или **Public**
5. ❌ **НЕ СТАВЬТЕ** галочки:
   - ❌ Add a README file
   - ❌ Add .gitignore
   - ❌ Choose a license
6. Нажмите **"Create repository"**

### 2️⃣ Скопируйте URL репозитория

На странице репозитория скопируйте URL (выберите SSH или HTTPS):

**SSH** (рекомендуется):
```
git@github.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git
```

**HTTPS**:
```
https://github.com/YOUR_USERNAME/esp32-soil-moisture-mqtt.git
```

### 3️⃣ Выполните команды

Откройте терминал и выполните:

```bash
# Перейдите в директорию проекта
cd e:\cursor\esp32-soil-moisture-mqtt

# Переименуйте ветку в main (если нужно)
git branch -M main

# Добавьте удаленный репозиторий (замените YOUR_USERNAME!)
git remote add origin git@github.com:YOUR_USERNAME/esp32-soil-moisture-mqtt.git

# Отправьте код на GitHub
git push -u origin main
```

### 4️⃣ Готово! 🎉

Обновите страницу репозитория на GitHub - все файлы загружены!

---

## 🔐 Если используете SSH (первый раз)

### Быстрая настройка SSH ключа:

```bash
# 1. Генерация ключа
ssh-keygen -t ed25519 -C "your.email@example.com"

# 2. Копирование ключа (Windows PowerShell)
Get-Content ~\.ssh\id_ed25519.pub | clip

# 3. Добавьте ключ в GitHub:
# https://github.com/settings/keys
```

---

## 📝 Если используете HTTPS

При первом push вас попросят ввести:
- **Username**: ваш логин GitHub
- **Password**: используйте **Personal Access Token** (не пароль!)

### Создание Personal Access Token:

1. GitHub → Settings → Developer settings → Personal access tokens → Tokens (classic)
2. Generate new token (classic)
3. Name: `My PC`
4. Scopes: ✅ `repo`
5. Нажмите **"Generate token"**
6. Скопируйте токен и используйте вместо пароля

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

### "Support for password authentication was removed"
→ Используйте Personal Access Token (см. выше)

---

## 📚 Подробная инструкция

Смотрите полную инструкцию в файле [`GITHUB_SETUP.md`](GITHUB_SETUP.md)

---

**Ваш проект готов к работе на GitHub! 🚀**

